"""Reference for the native probe (MidiEditor AI, MidiCreator 3.0 question).

midi-composer's own generation loop (app_onnx.py) without Gradio: the ONNX models on
ONNX Runtime's CPU provider, the same masks and top-p/top-k sampling. Exchange with the
C++ probe goes through plain text files (no JSON parser needed there):

  prep  --midi F --events N --work DIR   tokenizer.txt + prompt.txt (the first N events of F)
  gen   --work DIR --events G [--greedy | --temp T --top-p P --top-k K --seed S] --batch B --out F
  midi  --work DIR --tokens F --out F.mid  prompt + generated tokens back to MIDI (batch 0)
  diff  A B                               compare two token files

Token file: "<rows> <width> <batch>" then rows*batch lines of ints (batch-major).
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import argparse
import json
import os
import sys
import time

import numpy as np
import onnxruntime as rt

HERE = os.path.dirname(os.path.abspath(__file__))
# the midi-composer Space's code (MIDI.py, midi_tokenizer.py): MIDI_COMPOSER_DIR, else a folder
# 'midi-composer' two levels up
COMPOSER = os.environ.get('MIDI_COMPOSER_DIR') or os.path.abspath(os.path.join(HERE, '..', '..', 'midi-composer'))
sys.path.insert(0, COMPOSER)
import MIDI  # noqa: E402
from midi_tokenizer import MIDITokenizer  # noqa: E402

# the tv2o-medium model (its config.json names the tokenizer): MIDI_COMPOSER_MODEL_DIR, else the
# Hugging Face cache two levels up
MODEL_DIR = os.environ.get('MIDI_COMPOSER_MODEL_DIR') or os.path.abspath(os.path.join(
    HERE, '..', '..', 'hf_cache', 'hub', 'models--skytnt--midi-model-tv2o-medium', 'snapshots',
    '0f8f265d4330f4e46527ac2313200254c5757f5f'))


def load_tokenizer():
    cfg = json.load(open(os.path.join(MODEL_DIR, 'config.json')))
    tok = MIDITokenizer(cfg['tokenizer']['version'])
    tok.set_optimise_midi(cfg['tokenizer']['optimise_midi'])
    return tok


def write_tokens(path, rows_per_batch):
    batch = len(rows_per_batch)
    rows = len(rows_per_batch[0]) if batch else 0
    width = len(rows_per_batch[0][0]) if rows else 0
    with open(path, 'w') as f:
        f.write('%d %d %d\n' % (rows, width, batch))
        for b in range(batch):
            for r in rows_per_batch[b]:
                f.write(' '.join(str(int(v)) for v in r) + '\n')


def read_tokens(path):
    with open(path) as f:
        rows, width, batch = map(int, f.readline().split())
        data = [list(map(int, f.readline().split())) for _ in range(rows * batch)]
    return [data[b * rows:(b + 1) * rows] for b in range(batch)]


def cmd_prep(a):
    os.makedirs(a.work, exist_ok=True)
    tok = load_tokenizer()
    with open(os.path.join(a.work, 'tokenizer.txt'), 'w') as f:
        f.write('vocab_size %d\npad_id %d\nbos_id %d\neos_id %d\nmax_token_seq %d\n' % (
            tok.vocab_size, tok.pad_id, tok.bos_id, tok.eos_id, tok.max_token_seq))
        for e, params in tok.events.items():
            f.write('event %s %d %s\n' % (e, tok.event_ids[e], ' '.join(params)))
        for p, ids in tok.parameter_ids.items():
            f.write('param %s %d %d\n' % (p, ids[0], len(ids)))
    seq = tok.tokenize(MIDI.midi2score(open(a.midi, 'rb').read()), cc_eps=4, tempo_eps=4)
    seq = [list(r) + [tok.pad_id] * (tok.max_token_seq - len(r)) for r in seq[:a.events]]
    write_tokens(os.path.join(a.work, 'prompt.txt'), [seq])
    print('prompt: %d events from %s' % (len(seq), a.midi))


def softmax(x, axis):
    x_max = np.amax(x, axis=axis, keepdims=True)
    e = np.exp(x - x_max)
    return e / np.sum(e, axis=axis, keepdims=True)


def sample_top_p_k(probs, p, k, rng):
    # app_onnx.py's sampler
    idx = np.argsort(-probs, axis=-1)
    srt = np.take_along_axis(probs, idx, -1)
    csum = np.cumsum(srt, axis=-1)
    srt[csum - srt > p] = 0.0
    keep = np.zeros(srt.shape[-1])
    keep[:k] = 1
    srt = srt * keep
    srt /= np.sum(srt, axis=-1, keepdims=True)
    shape = srt.shape
    flat = srt.reshape(-1, shape[-1])
    flat_idx = idx.reshape(-1, shape[-1])
    out = np.stack([rng.choice(ids, p=pv) for pv, ids in zip(flat, flat_idx)])
    return out.reshape(*shape[:-1])


def empty_past(session, batch):
    return {i.name: np.zeros((batch, i.shape[1], 0, i.shape[3]), np.float32)
            for i in session.get_inputs() if i.name.startswith('past_key_values')}


def cmd_gen(a):
    tok = load_tokenizer()
    prompt = read_tokens(os.path.join(a.work, 'prompt.txt'))[0]
    opts = rt.SessionOptions()
    if a.threads:
        opts.intra_op_num_threads = a.threads
    t0 = time.perf_counter()
    base = rt.InferenceSession(os.path.join(MODEL_DIR, 'onnx', 'model_base.onnx'), opts, providers=['CPUExecutionProvider'])
    token = rt.InferenceSession(os.path.join(MODEL_DIR, 'onnx', 'model_token.onnx'), opts, providers=['CPUExecutionProvider'])
    print('load %.2f s' % (time.perf_counter() - t0))
    base_out = [o.name for o in base.get_outputs()]
    token_out = [o.name for o in token.get_outputs()]
    emb = base.get_outputs()[0].shape[2]
    B = a.batch
    rng = np.random.RandomState(a.seed)
    x = np.repeat(np.asarray(prompt, np.int64)[None], B, axis=0)
    past = empty_past(base, B)
    past_len = 0
    generated = [[] for _ in range(B)]
    t_start = time.perf_counter()
    for step in range(a.events):
        feeds = {'x': x[:, past_len:]}
        feeds.update(past)
        named = dict(zip(base_out, base.run(None, feeds)))
        hidden = named['hidden'][:, -1:]
        past = {n.replace('present', 'past_key_values'): v for n, v in named.items() if n.startswith('present')}
        tpast = empty_past(token, B)
        seq = np.zeros((B, 0), np.int64)
        end = [False] * B
        names = [''] * B
        for i in range(tok.max_token_seq):
            mask = np.zeros((B, tok.vocab_size), np.int64)
            for b in range(B):
                if end[b]:
                    mask[b, tok.pad_id] = 1
                    continue
                if i == 0:
                    ids = list(tok.event_ids.values()) + [tok.eos_id]
                    if a.disable_cc:
                        ids.remove(tok.event_ids['control_change'])
                    mask[b, ids] = 1
                else:
                    params = tok.events[names[b]]
                    if i > len(params):
                        mask[b, tok.pad_id] = 1
                        continue
                    mask[b, tok.parameter_ids[params[i - 1]]] = 1
            if i == 0:
                tfeeds = {'hidden': hidden, 'x': seq}
            else:
                tfeeds = {'hidden': np.zeros((B, 0, emb), np.float32), 'x': seq[:, -1:]}
            tfeeds.update(tpast)
            tn = dict(zip(token_out, token.run(None, tfeeds)))
            tpast = {n.replace('present', 'past_key_values'): v for n, v in tn.items() if n.startswith('present')}
            scores = softmax(tn['y'] / a.temp, -1) * mask[:, None, :]
            if a.greedy:
                samples = np.argmax(scores, -1)
            else:
                samples = sample_top_p_k(scores, a.top_p, a.top_k, rng)
            if i == 0:
                seq = samples
                for b in range(B):
                    if end[b]:
                        continue
                    eid = int(samples[b].item())
                    if eid == tok.eos_id:
                        end[b] = True
                    else:
                        names[b] = tok.id_events[eid]
            else:
                seq = np.concatenate([seq, samples], axis=1)
                if all(len(tok.events[names[b]]) == i for b in range(B) if not end[b]):
                    break
        if seq.shape[1] < tok.max_token_seq:
            seq = np.pad(seq, ((0, 0), (0, tok.max_token_seq - seq.shape[1])), constant_values=tok.pad_id)
        for b in range(B):
            generated[b].append(seq[b].tolist())
        x = np.concatenate([x, seq[:, None, :]], axis=1)
        past_len = x.shape[1] - 1
        if all(end):
            break
    dt = time.perf_counter() - t_start
    n = len(generated[0])
    print('generated %d events x %d in %.2f s = %.1f ms/event (%.1f events/s per batch row)' % (
        n, B, dt, 1000.0 * dt / max(1, n), n / max(dt, 1e-9)))
    write_tokens(a.out, generated)


def cmd_midi(a):
    tok = load_tokenizer()
    prompt = read_tokens(os.path.join(a.work, 'prompt.txt'))[0]
    gen = read_tokens(a.tokens)[a.batch_index]
    score = tok.detokenize(prompt + gen)
    with open(a.out, 'wb') as f:
        f.write(MIDI.score2midi(score))
    notes = sum(1 for track in score[1:] for e in track if e[0] == 'note')
    print('midi: %d notes -> %s' % (notes, a.out))


def cmd_diff(a):
    x, y = read_tokens(a.a), read_tokens(a.b)
    for b in range(min(len(x), len(y))):
        same = 0
        for r1, r2 in zip(x[b], y[b]):
            if r1 != r2:
                break
            same += 1
        print('batch %d: %d of %d/%d events identical before the first difference' % (b, same, len(x[b]), len(y[b])))


def main():
    p = argparse.ArgumentParser()
    sub = p.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('prep')
    s.add_argument('--midi', required=True)
    s.add_argument('--events', type=int, default=128)
    s.add_argument('--work', required=True)
    s = sub.add_parser('gen')
    s.add_argument('--work', required=True)
    s.add_argument('--events', type=int, default=64)
    s.add_argument('--greedy', action='store_true')
    s.add_argument('--temp', type=float, default=1.0)
    s.add_argument('--top-p', dest='top_p', type=float, default=0.95)
    s.add_argument('--top-k', dest='top_k', type=int, default=20)
    s.add_argument('--seed', type=int, default=1)
    s.add_argument('--batch', type=int, default=1)
    s.add_argument('--threads', type=int, default=0)
    s.add_argument('--disable-cc', dest='disable_cc', type=int, default=1)
    s.add_argument('--out', required=True)
    s = sub.add_parser('midi')
    s.add_argument('--work', required=True)
    s.add_argument('--tokens', required=True)
    s.add_argument('--batch-index', dest='batch_index', type=int, default=0)
    s.add_argument('--out', required=True)
    s = sub.add_parser('diff')
    s.add_argument('a')
    s.add_argument('b')
    a = p.parse_args()
    {'prep': cmd_prep, 'gen': cmd_gen, 'midi': cmd_midi, 'diff': cmd_diff}[a.cmd](a)


if __name__ == '__main__':
    main()

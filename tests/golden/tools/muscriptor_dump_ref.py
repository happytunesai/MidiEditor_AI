"""MuScriptor reference dump for the MidiEditor AI native transcriber: runs the original
PyTorch model on an excerpt and writes what the ONNX export and the C++ port are checked
against. Run with the MuScriptor venv:

  ..\\..\\muscriptor\\.venv\\Scripts\\python.exe muscriptor_dump_ref.py SIZE AUDIO OUT_DIR
      [--start S] [--seconds N] [--instruments a,b] [--device cpu|cuda]

Writes OUT_DIR/ref_<size>[_inst].npz:
  wav          [T] float32, 16 kHz mono - the excerpt exactly as the model got it
  prefix_<i>   [P, dim] float32 - chunk i's conditioning prefix in the model's order
               (mel frames, dataset row, instrument rows)
  logits_<i>   [1393] float32 - the first step's logits of chunk i (after the prompt)
  prompt_<i>   int64 - the forced tie prologue of chunk i (empty for chunk 0)
  tokens_<i>   int64 - everything the chunk produced after BOS: prompt, then the
               generated tokens, with the end token when it came
and ref_<size>[_inst].json: the settings, the forbidden tokens and the note events.
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import argparse
import dataclasses
import json
import os

import numpy as np
import torch

from muscriptor.transcription_model import TranscriptionModel


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('size', choices=('small', 'medium', 'large'))
    ap.add_argument('audio')
    ap.add_argument('out')
    ap.add_argument('--start', type=float, default=0.0)
    ap.add_argument('--seconds', type=float, default=20.0)
    ap.add_argument('--instruments', default='')
    ap.add_argument('--device', default='cpu')
    ap.add_argument('--tag', default='')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    torch.manual_seed(0)

    tm = TranscriptionModel.load_model(a.size, device=a.device)
    lm = tm._model
    wav = tm._load_wav(a.audio, None)  # [1, T] at 16 kHz
    s0 = int(a.start * 16000)
    wav = wav[:, s0:s0 + int(a.seconds * 16000)].contiguous()

    chunks = []      # per generate() call
    prefixes = []
    first_logits = []

    def cond_hook(_module, _inputs, output):
        parts = [cond.float().cpu() for cond, _mask in output.values()]
        prefixes.append(torch.cat(list(reversed(parts)), dim=1)[0].numpy())

    lm.condition_provider.register_forward_hook(cond_hook)

    orig_logits = lm._compute_logits
    state = {'want_logits': False}

    def compute_logits(*args, **kw):
        out = orig_logits(*args, **kw)
        if state['want_logits']:
            first_logits.append(out[0, :1393].float().cpu().numpy().copy())
            state['want_logits'] = False
        return out

    lm._compute_logits = compute_logits

    orig_generate = lm.generate
    forbidden = {}

    def generate(prompt=None, conditions=None, **kw):
        rec = {'prompt': prompt[0].tolist() if prompt is not None else [], 'tokens': []}
        chunks.append(rec)
        ft = kw.get('forbidden_tokens')
        forbidden['ids'] = [] if ft is None else [int(x) for x in ft.tolist()]
        state['want_logits'] = True
        for step in orig_generate(prompt=prompt, conditions=conditions, **kw):
            rec['tokens'].append(int(step[0]))
            yield step

    lm.generate = generate

    instruments = [x.strip() for x in a.instruments.split(',') if x.strip()] or None
    events = []
    for ev in tm.transcribe((wav, 16000), instruments=instruments):
        d = dataclasses.asdict(ev) if dataclasses.is_dataclass(ev) else dict(vars(ev))
        d['kind'] = type(ev).__name__
        events.append(d)

    name = 'ref_%s%s' % (a.size, a.tag)
    arrays = {'wav': wav[0].cpu().numpy().astype(np.float32)}
    for i, rec in enumerate(chunks):
        arrays['prefix_%d' % i] = prefixes[i].astype(np.float32)
        arrays['logits_%d' % i] = first_logits[i]
        arrays['prompt_%d' % i] = np.array(rec['prompt'], np.int64)
        arrays['tokens_%d' % i] = np.array(rec['tokens'], np.int64)
    np.savez(os.path.join(a.out, name + '.npz'), **arrays)
    with open(os.path.join(a.out, name + '.json'), 'w', newline='\n') as f:
        json.dump({'size': a.size, 'audio': os.path.basename(a.audio), 'start': a.start, 'seconds': a.seconds,
                   'device': a.device, 'instruments': instruments or [], 'forbidden': forbidden.get('ids', []),
                   'card': lm.card, 'chunks': len(chunks), 'events': events}, f, indent=1)
    notes = sum(1 for e in events if e['kind'] == 'NoteStartEvent')
    print('%s: %d chunks, prefix %s, tokens %s, %d notes' % (
        name, len(chunks), [p.shape[0] for p in prefixes], [len(c['tokens']) for c in chunks], notes))


if __name__ == '__main__':
    main()

"""Golden files for the editor's C++ port of MuScriptor's token side and audio resampler,
made with the original Python code. Run with the MuScriptor venv:

  ..\\..\\muscriptor\\.venv\\Scripts\\python.exe make_muscriptor_golden.py OUT_DIR [REF.npz ...]

OUT_DIR = MidiEditor_AI/tests/golden/muscriptor. Writes
  tokens.json   - the vocabulary, the instrument table, forbidden-token lists, tie
                  prologues, and token streams with what the original decoder makes of
                  them (note actions, the open notes and the forced prompt per chunk, the
                  cleaned notes): the reference dumps given plus hand-made and random
                  streams that hit every decode rule
  resample.json - signals at several sample rates and their 16 kHz versions
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import json
import os
import random
import sys

import numpy as np
import torch

from muscriptor.events import ChunkBoundary, OpenNoteTracker, _DrumHit, _EndNote, _StartNote
from muscriptor.tokenizer.mt3 import MT3_FULL_PLUS_GROUP_NAMES, MT3Tokenizer
from muscriptor.tokenizer.notes import DRUM_PROGRAM, Note, trim_overlapping_notes, validate_notes
from muscriptor.utils.resample import resample_frac

tok = MT3Tokenizer(instrument_vocabulary='MT3_FULL_PLUS', max_shift_steps=1001)
vocab = tok._vocab
index = tok._token_index
EOS = tok.eos_id


def decode(chunks):
    """chunks: [(seek, next or None, tokens)] -> what the original makes of them."""
    tracker = OpenNoteTracker(vocab, tok.frame_rate)
    actions, open_before, prompts = [], [], []
    notes, open_notes = [], {}

    def take(acts):
        for a in acts:
            if isinstance(a, _StartNote):
                actions.append(['start', a.program, a.pitch, a.time])
                open_notes[(a.program, a.pitch)] = Note(False, a.program, a.time, a.time, a.pitch)
            elif isinstance(a, _EndNote):
                actions.append(['end', a.program, a.pitch, a.time])
                n = open_notes.pop((a.program, a.pitch))
                n.offset = a.time
                # events_to_midi_bytes: the instrument NAME decides, and program 128 is
                # named "drums" - so is program 96 there (the drum group's number, 36, is
                # also that program's own group), which the editor deliberately does not
                # follow: 96 stays a pitched instrument
                n.is_drum = a.program == DRUM_PROGRAM
                notes.append(n)
            elif isinstance(a, _DrumHit):
                actions.append(['drum', DRUM_PROGRAM, a.pitch, a.time])
                notes.append(Note(True, DRUM_PROGRAM, a.time, a.time + 0.01, a.pitch))

    for i, (seek, nxt, tokens) in enumerate(chunks):
        take(tracker.feed(ChunkBoundary(seek, nxt)))
        keys = tracker.open_keys()
        open_before.append([list(k) for k in keys])
        prompts.append(tok.tie_section_token_ids(keys) if i > 0 else [])
        for t in tokens:
            take(tracker.feed(t))
    take(tracker.finish())
    # the clean-up of events_to_midi_bytes; the NoteEnd events arrive in this order
    cleaned = trim_overlapping_notes(validate_notes(list(notes), fix=True), sort=True)
    return {'actions': actions, 'open_before': open_before, 'prompts': prompts,
            'notes': [[int(n.is_drum), n.program, n.pitch, n.onset, n.offset] for n in cleaned]}


def stream(name, chunks):
    d = decode(chunks)
    d['name'] = name
    d['chunks'] = [{'seek': s, 'next': n, 'tokens': list(t)} for s, n, t in chunks]
    return d


def from_ref(path):
    ref = np.load(path)
    n = sum(1 for k in ref.files if k.startswith('tokens_'))
    chunks = []
    for i in range(n):
        tokens = [int(t) for t in ref['tokens_%d' % i].tolist() if t != EOS]
        chunks.append((i * 5.0, (i + 1) * 5.0 if i + 1 < n else None, tokens))
    d = stream(os.path.basename(path)[:-4], chunks)
    for i in range(n):   # the prompt the model was really given
        assert d['prompts'][i] == ref['prompt_%d' % i].tolist(), (path, i)
    return d


def T(kind, value=0):
    return index[(kind, value)]


def handmade():
    out = []
    # notes held over a boundary, a retrigger, a note-off for a note that is not open,
    # a pitch before any program, drums with and without a velocity token
    c0 = [T('tie'), T('pitch', 50), T('shift', 10), T('program', 0), T('pitch', 51), T('velocity', 1),
          T('pitch', 60), T('pitch', 64), T('shift', 50), T('pitch', 60), T('velocity', 0), T('pitch', 72),
          T('drum', 36), T('shift', 120), T('program', 24), T('velocity', 1), T('pitch', 40), T('drum', 38),
          T('shift', 0), T('pitch', 41), T('shift', 499), T('pitch', 42), T('shift', 500), T('pitch', 43),
          T('shift', 640), T('pitch', 44), T('drum', 40)]
    c1 = [T('program', 0), T('pitch', 60), T('program', 24), T('pitch', 40), T('pitch', 41), T('tie'),
          T('shift', 100), T('velocity', 0), T('pitch', 40), T('shift', 200), T('program', 0), T('pitch', 60)]
    c2 = [T('shift', 20), T('program', 0), T('velocity', 1), T('pitch', 61)]   # malformed: a shift before tie
    c3 = [T('program', 24), T('pitch', 41)]                                       # never closes its prologue
    c4 = [T('tie'), T('shift', 30), T('program', 40), T('velocity', 1), T('pitch', 70), T('shift', 700),
          T('pitch', 71), T('drum', 42)]                                          # last chunk: no window
    out.append(stream('handmade_rules', [(0.0, 5.0, c0), (5.0, 10.0, c1), (10.0, 15.0, c2), (15.0, 20.0, c3),
                                         (20.0, None, c4)]))
    out.append(stream('ends_in_prologue', [(0.0, 5.0, [T('tie'), T('program', 0), T('velocity', 1), T('pitch', 60)]),
                                           (5.0, None, [T('program', 0), T('pitch', 60)])]))
    out.append(stream('empty', [(0.0, None, [])]))
    out.append(stream('same_time_restart', [(0.0, None, [T('tie'), T('shift', 5), T('program', 0), T('velocity', 1),
                                                         T('pitch', 60), T('pitch', 60), T('velocity', 0),
                                                         T('pitch', 60), T('velocity', 1), T('pitch', 60),
                                                         T('program', 129), T('pitch', 10), T('program', 96),
                                                         T('pitch', 11)])]))
    return out


def randoms():
    out = []
    rng = random.Random(20261115)
    alphabet = ([T('tie')] * 3 + [T('shift', v) for v in (0, 1, 5, 20, 50, 120, 250, 499, 500, 501, 800, 1000)]
                + [T('program', p) for p in (0, 24, 33, 40, 128)] + [T('velocity', 0), T('velocity', 1)] * 3
                + [T('pitch', p) for p in (60, 61, 62, 64, 67)] * 3 + [T('drum', p) for p in (36, 38, 42)]
                + [0, 2])   # PAD, UNK
    for s in range(6):
        n = rng.randint(3, 9)
        chunks = []
        for i in range(n):
            length = rng.randint(0, 60)
            tokens = [rng.choice(alphabet) for _ in range(length)]
            if rng.random() < 0.7:   # most chunks open the way the model does
                tokens = [T('tie')] + tokens
            chunks.append((i * 5.0, (i + 1) * 5.0 if i + 1 < n else None, tokens))
        out.append(stream('random_%d' % s, chunks))
    return out


def tables():
    group_map = tok.group_program_map
    instruments = []
    for name, gid in MT3_FULL_PLUS_GROUP_NAMES.items():
        program = DRUM_PROGRAM if name == 'drums' else group_map[gid][0]
        programs = [] if name == 'drums' else group_map[gid]
        instruments.append({'name': name, 'group': gid, 'program': program, 'programs': programs})
    probes = [[i, vocab[i].type, vocab[i].value] for i in range(len(vocab))
              if i < 6 or i % 37 == 0 or vocab[i].type != vocab[i - 1].type or vocab[i].type != vocab[min(i + 1, len(vocab) - 1)].type]
    lists = [['acoustic_piano'], ['drums'], ['acoustic_guitar', 'electric_bass', 'drums', 'voice'],
             ['violin', 'cello', 'flutes', 'timpani', 'string_ensemble'], list(MT3_FULL_PLUS_GROUP_NAMES)]
    rng = random.Random(7)
    ties = []
    for _ in range(12):
        keys = [(rng.choice((0, 24, 33, 40, 48, 128)), rng.randint(30, 90)) for _ in range(rng.randint(0, 9))]
        keys = sorted(set(keys))
        rng.shuffle(keys)
        ties.append({'keys': [list(k) for k in keys], 'tokens': tok.tie_section_token_ids(keys)})
    return {'vocab_size': len(vocab), 'eos': EOS, 'frame_rate': tok.frame_rate, 'instruments': instruments,
            'vocab': probes,
            'forbidden': [{'names': names, 'tokens': tok.forbidden_token_ids(names),
                           'groups': [MT3_FULL_PLUS_GROUP_NAMES[n] for n in names]} for names in lists],
            'tie_sections': ties}


def resample_cases():
    rng = np.random.default_rng(42)
    cases = []
    for rate, n in ((48000, 2400), (44100, 2205), (22050, 1100), (32000, 1601), (8000, 400), (96000, 4803), (11025, 600)):
        t = np.arange(n) / rate
        x = (0.5 * np.sin(2 * np.pi * 440 * t) + 0.3 * np.sin(2 * np.pi * 3100 * t + 0.4)
             + 0.1 * rng.standard_normal(n)).astype(np.float32)
        y = resample_frac(torch.from_numpy(x)[None], rate, 16000)[0].numpy()
        cases.append({'rate': rate, 'input': [float(v) for v in x], 'output': [float(v) for v in y]})
    return cases


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    data = tables()
    data['streams'] = [from_ref(p) for p in sys.argv[2:]] + handmade() + randoms()
    with open(os.path.join(out, 'tokens.json'), 'w', newline='\n') as f:
        json.dump(data, f, separators=(',', ':'))
    with open(os.path.join(out, 'resample.json'), 'w', newline='\n') as f:
        json.dump({'cases': resample_cases()}, f, separators=(',', ':'))
    for s in data['streams']:
        print('%-22s %2d chunks, %5d tokens, %5d actions, %5d notes' % (
            s['name'], len(s['chunks']), sum(len(c['tokens']) for c in s['chunks']), len(s['actions']), len(s['notes'])))
    print('tokens.json %.0f KB, resample.json %.0f KB' % (os.path.getsize(os.path.join(out, 'tokens.json')) / 1024,
                                                          os.path.getsize(os.path.join(out, 'resample.json')) / 1024))


if __name__ == '__main__':
    main()

"""Golden file for the editor's C++ port of tempo and bars (MuScriptor's utils/beats.py and
utils/midi.py, and beat-this' chunking and peak picking), made with the original Python
code. Run with the MuScriptor venv:

  ..\\..\\muscriptor\\.venv\\Scripts\\python.exe make_beat_golden.py OUT_DIR EXCERPT.f32 SONG.wav SONG_NOTES.mid

OUT_DIR = MidiEditor_AI/tests/golden/muscriptor; EXCERPT.f32 = 16 kHz mono raw float32
(muscriptor_dump_ref.py, its notes are the golden token stream of the same name);
SONG.wav = a whole recording, SONG_NOTES.mid = its transcription written WITHOUT tempo
detection (seconds at 120 BPM, 480 ticks per quarter). Writes beats.json:

  split    - beat-this' chunk layout for several piece lengths
  peaks    - frame logits of the excerpt and the beats / downbeats picked from them
  grids    - beat and downbeat times (real, and with planted faults) and the grid
             detect_grid() makes of them
  delays   - onsets against a grid: the measured delay and subdivision
  midi     - notes + grid + options -> what notes_to_midi() writes: the resolved grid, the
             tempo changes, the bar offset and every note's ticks
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import io
import json
import os
import sys

import mido
import numpy as np
import torch

from beat_this.inference import Audio2Frames, split_piece
from beat_this.model.postprocessor import Postprocessor
from muscriptor.tokenizer.notes import DRUM_PROGRAM, Note
from muscriptor.utils import beats as B
from muscriptor.utils import midi as M
from muscriptor.utils.audio import load_audio


def fl(a):
    return [float(x) for x in np.asarray(a, dtype=float)]


def grid_dict(g):
    if g is None:
        return None
    return {'bpm': g.bpm, 'beats_per_bar': g.beats_per_bar, 'first_downbeat': g.first_downbeat,
            'beats': None if g.beats is None else fl(g.beats), 'onset_delay': g.onset_delay,
            'beat_subdivision': g.beat_subdivision, 'steady': bool(g.steady)}


def detect(beats, downbeats):
    """detect_grid() after the tracker: the same lines, on given beats."""
    beats = B.regularized_beats(np.asarray(beats, dtype=float))
    downbeats = np.asarray(downbeats, dtype=float)
    if len(beats) < B.MIN_BEATS:
        return {'error': True, 'regularized': fl(beats)}
    bpm, residual = B.fit_tempo(beats)
    steady = residual <= B.MAX_TEMPO_RESIDUAL * 60.0 / bpm
    grid = B.BeatGrid(bpm=bpm, beats_per_bar=B.infer_beats_per_bar(beats, downbeats),
                      first_downbeat=float(downbeats[0]) if len(downbeats) else float(beats[0]),
                      beats=beats, steady=bool(steady))
    return {'error': False, 'regularized': fl(beats), 'residual': residual, 'grid': grid_dict(grid)}, grid


def grid_case(name, beats, downbeats):
    out = detect(beats, downbeats)
    d = out[0] if isinstance(out, tuple) else out
    d.update({'name': name, 'beats': fl(beats), 'downbeats': fl(downbeats)})
    return d, (out[1] if isinstance(out, tuple) else None)


def midi_case(name, notes, grid, options, opt_json):
    midi = M.notes_to_midi(list(notes), beat_grid=grid, options=options)
    resolved = M.resolve_grid(grid, options, [n.onset for n in notes])
    tempo, meter, marker = [], None, None
    tick = 0
    for msg in midi.tracks[0]:
        tick += msg.time
        if msg.type == 'set_tempo':
            tempo.append([tick, msg.tempo])
        elif msg.type == 'time_signature':
            meter = msg.numerator
        elif msg.type == 'marker' and msg.text.startswith(B.BAR_OFFSET_MARKER):
            marker = float(msg.text[len(B.BAR_OFFSET_MARKER):])
    written = []
    for track in midi.tracks[1:]:
        program, tick, open_ = 0, 0, {}
        for msg in track:
            tick += msg.time
            if msg.type == 'program_change':
                program = msg.program
            elif msg.type == 'note_on' and msg.velocity > 0:
                open_.setdefault(msg.note, []).append((tick, msg.channel))
            elif msg.type in ('note_off', 'note_on'):
                on, channel = open_[msg.note].pop(0)
                drum = channel == 9
                written.append([int(drum), DRUM_PROGRAM if drum else program, msg.note, on, tick])
    written.sort()
    return {'name': name, 'grid': grid_dict(grid), 'options': opt_json, 'resolved': grid_dict(resolved),
            'tempo_changes': tempo, 'beats_per_bar': meter, 'bar_offset': marker,
            'notes': [[int(n.is_drum), n.program, n.pitch, n.onset, n.offset] for n in notes], 'written': written}


def main():
    out, excerpt_path, song_path, song_mid = sys.argv[1:5]
    data = {}

    # ---- beat-this: chunk layout ---------------------------------------------------
    data['split'] = []
    for n in (40, 1487, 1488, 1489, 1500, 2976, 3001, 7000):
        chunks, starts = split_piece(torch.zeros(n, 2), 1500, border_size=6, avoid_short_end=True)
        data['split'].append({'frames': n, 'starts': [int(s) for s in starts], 'lengths': [len(c) for c in chunks]})

    # ---- beat-this: peak picking on the excerpt's real logits ----------------------
    wav16 = np.fromfile(excerpt_path, dtype='<f4')
    frames = Audio2Frames(checkpoint_path='final0', device='cpu')
    with torch.no_grad():
        beat_logits, down_logits = frames(wav16, 16000)
    post = Postprocessor(type='minimal')
    ex_beats, ex_down = post(beat_logits, down_logits)
    data['peaks'] = [{'name': 'excerpt', 'beat': [round(float(x), 4) for x in beat_logits],
                      'downbeat': [round(float(x), 4) for x in down_logits], 'beats': fl(ex_beats),
                      'downbeats': fl(ex_down)}]
    # the rounded logits must give the same peaks (the C++ test reads the rounded ones)
    rb, rd = post(torch.tensor(data['peaks'][0]['beat']), torch.tensor(data['peaks'][0]['downbeat']))
    assert fl(rb) == fl(ex_beats) and fl(rd) == fl(ex_down)
    rng = np.random.default_rng(3)
    plateau = np.full(200, -3.0)
    plateau[[10, 11, 12, 40, 41, 43, 44, 45, 46, 90, 199]] = [2, 2, 2, 1, 1, 0.5, 3, 3, 3, 0.0, 4]
    noisy = rng.normal(-1.0, 2.0, 400)
    for nm, arr in (('plateaus', plateau), ('noise', noisy)):
        b_, d_ = post(torch.tensor(arr, dtype=torch.float32), torch.tensor(arr[::-1].copy(), dtype=torch.float32))
        data['peaks'].append({'name': nm, 'beat': [float(np.float32(x)) for x in arr],
                              'downbeat': [float(np.float32(x)) for x in arr[::-1]], 'beats': fl(b_), 'downbeats': fl(d_)})

    # ---- grids ---------------------------------------------------------------------
    song16 = load_audio(song_path, target_sr=16000)[0].numpy()
    with torch.no_grad():
        sb, sd = post(*frames(song16, 16000))
    grids = {}
    cases = []

    def add(name, beats, downbeats):
        d, g = grid_case(name, beats, downbeats)
        cases.append(d)
        grids[name] = g

    add('excerpt', ex_beats, ex_down)
    add('song', sb, sd)
    steady = 0.4 + 0.5 * np.arange(64) + rng.normal(0, 0.004, 64)
    add('steady_120', steady, steady[2::4])
    add('missing_and_extra', np.delete(np.insert(steady, 20, steady[19] + 0.1), [30, 31, 45]), steady[2::4])
    acc = np.cumsum(np.concatenate([[1.0], np.linspace(0.6, 0.35, 79)]))
    add('accelerando', acc, acc[::3])
    add('waltz', 0.2 + 0.4 * np.arange(60), (0.2 + 0.4 * np.arange(60))[1::3])
    add('meter_unclear', 0.5 * np.arange(40), (0.5 * np.arange(40))[[0, 4, 7, 11, 16, 19, 24, 28, 33]])
    add('no_downbeats', 0.5 * np.arange(20) + 1.0, [])
    add('too_few', [0.0, 0.5, 1.0, 1.5, 2.0], [0.0, 2.0])
    add('two_beats', [1.0, 1.5], [1.0])
    data['grids'] = cases

    # ---- notes ---------------------------------------------------------------------
    with io.open(os.path.join(out, 'tokens.json'), encoding='utf-8') as f:
        streams = {s['name']: s for s in json.load(f)['streams']}
    name = os.path.splitext(os.path.basename(excerpt_path))[0]
    ex_notes = [Note(is_drum=bool(n[0]), program=n[1], pitch=n[2], onset=n[3], offset=n[4]) for n in streams[name]['notes']]
    song_notes = []
    mid = mido.MidiFile(song_mid)
    for track in mid.tracks[1:]:
        program, tick, open_ = 0, 0, {}
        for msg in track:
            tick += msg.time
            if msg.type == 'program_change':
                program = msg.program
            elif msg.type == 'note_on' and msg.velocity > 0:
                open_.setdefault(msg.note, []).append(tick)
            elif msg.type in ('note_off', 'note_on') and open_.get(msg.note):
                on = open_[msg.note].pop(0)
                drum = msg.channel == 9
                song_notes.append(Note(is_drum=drum, program=DRUM_PROGRAM if drum else program, pitch=msg.note,
                                       onset=on / 960.0, offset=tick / 960.0))
    song_notes.sort(key=lambda n: (n.onset, n.is_drum, n.program, n.pitch, n.offset))
    song_notes = song_notes[::4]

    # ---- onset delays --------------------------------------------------------------
    data['delays'] = []

    def delay(nm, grid, onsets):
        g = grid.with_onset_delay(onsets)
        data['delays'].append({'name': nm, 'grid': grid_dict(grid), 'onsets': fl(onsets), 'onset_delay': g.onset_delay,
                               'beat_subdivision': g.beat_subdivision})

    delay('excerpt', grids['excerpt'], [n.onset for n in ex_notes])
    delay('song', grids['song'], [n.onset for n in song_notes])
    g120 = grids['steady_120']
    on = np.interp(np.arange(0, 60, 0.25) + rng.integers(0, 2, 240) * 0.25, np.arange(64), g120.beats)
    delay('late_18ms', g120, on + 0.018 + rng.normal(0, 0.003, len(on)))
    delay('early_12ms_triplets', g120, np.interp(np.arange(0, 60, 1 / 3), np.arange(64), g120.beats) - 0.012)
    delay('too_far_off', g120, on + 0.055)
    delay('scattered', g120, rng.uniform(1.0, 30.0, 200))
    delay('few', g120, on[:20])
    delay('no_beats', B.BeatGrid(bpm=100, beats_per_bar=4, first_downbeat=0.0), on)
    # 200 BPM: a sixteenth grid is too fine to tell late from early (37.5 ms to either side), so
    # onsets that sit on sixteenths only are not corrected at all
    fast = 0.3 * np.arange(120)
    delay('fast_sixteenths', B.BeatGrid(bpm=200.0, beats_per_bar=4, first_downbeat=0.0, beats=fast),
          np.interp(np.arange(0, 100, 0.25), np.arange(120), fast) + 0.01)

    # ---- what notes_to_midi writes -------------------------------------------------
    O = M.ExportOptions
    thin = ex_notes[::3]   # enough notes to pin the timing; the two full sets keep the file's size in check
    data['midi'] = [
        midi_case('excerpt_default', ex_notes, grids['excerpt'], O(), {}),
        midi_case('excerpt_tempo_map', thin, grids['excerpt'], O(tempo_map=True), {'tempo_map': True}),
        midi_case('excerpt_fixed', thin, grids['excerpt'], O(tempo_map=False), {'tempo_map': False}),
        midi_case('excerpt_bpm_90', thin, grids['excerpt'], O(bpm=90.0), {'bpm': 90.0}),
        midi_case('excerpt_double', thin, grids['excerpt'], O(beat_scale=2.0), {'beat_scale': 2.0}),
        midi_case('excerpt_half_map', thin, grids['excerpt'], O(beat_scale=0.5, tempo_map=True),
                  {'beat_scale': 0.5, 'tempo_map': True}),
        midi_case('excerpt_quantized', ex_notes, grids['excerpt'], O(quantize=True), {'quantize': True}),
        midi_case('excerpt_quantized_4_half', thin, grids['excerpt'], O(quantize=True, subdivision=4, strength=0.5),
                  {'quantize': True, 'subdivision': 4, 'strength': 0.5}),
        midi_case('excerpt_meter_3_downbeat', thin, grids['excerpt'], O(beats_per_bar=3, first_downbeat=1.3),
                  {'beats_per_bar': 3, 'first_downbeat': 1.3}),
        midi_case('excerpt_no_grid', thin, None, O(), {}),
        midi_case('excerpt_no_grid_bpm', thin, None, O(bpm=140.0, quantize=True), {'bpm': 140.0, 'quantize': True}),
        midi_case('song_default', song_notes, grids['song'], O(), {}),
        midi_case('song_fixed', song_notes, grids['song'], O(tempo_map=False), {'tempo_map': False}),
        midi_case('waltz_few_notes', ex_notes[:30], grids['waltz'], O(), {}),
        midi_case('no_meter', ex_notes[:60], grids['no_downbeats'], O(tempo_map=True), {'tempo_map': True}),
        midi_case('accelerando', thin, grids['accelerando'], O(), {}),
        midi_case('empty', [], grids['steady_120'], O(), {}),
    ]

    path = os.path.join(out, 'beats.json')
    with open(path, 'w', newline='\n') as f:
        json.dump(data, f, separators=(',', ':'))
    for g in data['grids']:
        gg = g.get('grid')
        print('%-18s %s' % (g['name'], 'too few beats' if g['error'] else '%.2f BPM, %s, %s, first downbeat %.2f s, %d beats'
              % (gg['bpm'], 'steady' if gg['steady'] else 'not steady', gg['beats_per_bar'], gg['first_downbeat'], len(gg['beats']))))
    for d in data['delays']:
        print('delay %-20s %s ms, subdivision %s' % (d['name'], None if d['onset_delay'] is None else round(1000 * d['onset_delay'], 2),
                                                     d['beat_subdivision']))
    for m in data['midi']:
        print('midi  %-26s %4d notes, %3d tempo changes, meter %s, bar offset %s, subdivision %s'
              % (m['name'], len(m['written']), len(m['tempo_changes']), m['beats_per_bar'], m['bar_offset'],
                 m['resolved']['beat_subdivision']))
    print('beats.json %.0f KB' % (os.path.getsize(path) / 1024))


if __name__ == '__main__':
    main()

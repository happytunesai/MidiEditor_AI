"""Golden files for the C++ port of the Orpheus tokenizer (MidiEditor AI tests).
Run with the Orpheus venv (TMIDIX):

  ..\\..\\venv\\Scripts\\python.exe make_orpheus_golden.py OUT_DIR MIDI...

For every MIDI file (expected next to the outputs already, as NAME.mid):
  NAME.orpheus.tokens.txt  the Space's load_midi() tokens (one row)
  NAME.orpheus.notes.txt   save_midi() of those tokens: the notes after duplicate removal
                           and the duration fix, with save_midi's channels
Plus orpheus_quirks.mid (written here: no tempo event, sustain, running status, two tempo
changes between two events, unterminated and duplicate notes, ...) and
orpheus_sanitize.txt (random token rows and sanitize_tokens() of each).
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import os
import random
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
# the Orpheus Space's code (TMIDIX.py): ORPHEUS_DIR, else a folder 'orpheus' two levels up
sys.path.insert(0, os.environ.get('ORPHEUS_DIR') or os.path.abspath(os.path.join(HERE, '..', '..', 'orpheus')))
import TMIDIX  # noqa: E402


# ---- app.py, verbatim in what they compute ---------------------------------------------
def load_midi(path):
    raw_score = TMIDIX.midi2single_track_ms_score(path)
    escore_notes = TMIDIX.advanced_score_processor(raw_score, return_enhanced_score_notes=True, apply_sustain=True)
    if escore_notes and escore_notes[0]:
        escore_notes = TMIDIX.augment_enhanced_score_notes(escore_notes[0], sort_drums_last=True)
        escore_notes = TMIDIX.remove_duplicate_pitches_from_escore_notes(escore_notes)
        escore_notes = TMIDIX.fix_escore_notes_durations(escore_notes, min_notes_gap=0)
        dscore = TMIDIX.delta_score_notes(escore_notes)
        dcscore = TMIDIX.chordify_score([d[1:] for d in dscore])
        melody_chords = [18816]
        for c in dcscore:
            melody_chords.append(c[0][0])
            for e in c:
                dur = max(1, min(255, e[1]))
                pat = max(0, min(128, e[5]))
                ptc = max(1, min(127, e[3]))
                vel = max(8, min(127, e[4]))
                velocity = round(vel / 15) - 1
                melody_chords.extend([(128 * pat) + ptc + 256, (8 * dur) + velocity + 16768])
        return melody_chords
    return [18816]


def save_midi_notes(tokens):
    time = 0
    dur = 1
    vel = 90
    pitch = 60
    channel = 0
    patch = 0
    patches = [-1] * 16
    channels = [0] * 16
    channels[9] = 1
    song_f = []
    for ss in tokens:
        if 0 <= ss < 256:
            time += ss * 16
        if 256 <= ss < 16768:
            patch = (ss - 256) // 128
            if patch < 128:
                if patch not in patches:
                    if 0 in channels:
                        cha = channels.index(0)
                        channels[cha] = 1
                    else:
                        cha = 15
                    patches[cha] = patch
                    channel = patches.index(patch)
                else:
                    channel = patches.index(patch)
            if patch == 128:
                channel = 9
            pitch = (ss - 256) % 128
        if 16768 <= ss < 18816:
            dur = ((ss - 16768) // 8) * 16
            vel = (((ss - 16768) % 8) + 1) * 15
            song_f.append(['note', time, dur, channel, pitch, vel, patch])
    if song_f:
        song_f = TMIDIX.remove_duplicate_pitches_from_escore_notes(song_f)
        song_f = TMIDIX.fix_escore_notes_durations(song_f, min_notes_gap=0)
    return song_f


def extract_pairs_and_prefix(lst):
    RANGE2 = (256, 16767)
    RANGE3 = (16768, 18815)
    RANGE4 = (18816, 18819)

    def in_range(x, r):
        return r[0] <= x <= r[1]
    prefix = []
    for x in lst:
        if in_range(x, RANGE2):
            break
        prefix.append(x)
    pairs = []
    pending = None
    for x in lst:
        if in_range(x, RANGE2):
            pending = x
        elif in_range(x, RANGE3):
            if pending is not None:
                pairs.append((pending, x))
                pending = None
        elif in_range(x, RANGE4):
            pairs.append((x, x))
    return prefix, pairs


def sanitize_tokens(tokens):
    chords = []
    cho = []
    for t in tokens:
        if t < 256:
            if cho:
                chords.append(cho)
            cho = [t]
        else:
            cho.append(t)
    if cho:
        chords.append(cho)
    san_tokens = []
    for cho in chords:
        pfx, ptcs_durs = extract_pairs_and_prefix(cho)
        san_tokens.extend(pfx)
        seen = []
        for ptc, dur in ptcs_durs:
            if 256 <= ptc < 16768:
                if ptc not in seen:
                    san_tokens.append(ptc)
                    san_tokens.append(dur)
                    seen.append(ptc)
            else:
                san_tokens.append(ptc)
    return san_tokens


# ---- a MIDI file that walks the odd paths ----------------------------------------------
def varlen(v):
    out = [v & 0x7F]
    v >>= 7
    while v:
        out.insert(0, (v & 0x7F) | 0x80)
        v >>= 7
    return bytes(out)


def track(events):
    data = b''.join(varlen(d) + bytes(b) for d, b in events)
    return b'MTrk' + struct.pack('>I', len(data)) + data


def quirks_midi():
    tpq = 96
    # track 0: no tempo at first (400 ms/quarter quirk), then two tempo changes between
    # two note events of track 1, a time signature, a text event, end of track with a delta
    t0 = [(0, [0xFF, 0x58, 4, 3, 2, 24, 8]),
          (0, [0xFF, 0x01, 3, 0x61, 0x62, 0x63]),
          (200, [0xFF, 0x51, 3, 0x07, 0xA1, 0x20]),   # 500000 at 200
          (10, [0xFF, 0x51, 3, 0x05, 0x16, 0x15]),    # 333333 at 210
          (150, [0xFF, 0x51, 3, 0x0F, 0x42, 0x40]),   # 1000000 at 360
          (300, [0xFF, 0x2F, 0])]                     # end of track with a delta
    # track 1: piano with running status, sustain, a note-on with velocity 0 as off,
    # overlapping same pitch (FIFO), a duplicate (same tick, channel, pitch), a patch
    # change mid-song, a CC that equals a note's (channel, pitch) at the same tick
    t1 = [(0, [0xC0, 0]),
          (0, [0x90, 60, 100]), (0, [64, 90]), (0, [67, 80]),       # running status
          (0, [0x90, 64, 70]),                                       # duplicate on
          (48, [0x80, 60, 0]), (0, [0x90, 64, 0]),                  # off + on-vel-0 off
          (0, [0xB0, 64, 127]),                                      # sustain on
          (12, [0x90, 72, 100]), (12, [0x80, 72, 0]),
          (24, [0x90, 72, 90]), (6, [0x90, 72, 85]),                # overlapping 72
          (30, [0x80, 72, 0]), (10, [0x80, 72, 0]),
          (8, [0xB0, 64, 0]),                                        # sustain off
          (4, [0x80, 67, 0]), (0, [0x80, 64, 0]),
          (40, [0xC0, 40]),                                          # violin from here
          (0, [0xB0, 5, 76]), (0, [0x95, 76, 100]),                 # CC 5=76 then ch5? (ch0 CC, ch5 note)
          (20, [0x90, 55, 100]), (60, [0x80, 55, 0]),
          (0, [0x85, 76, 0]),
          (10, [0xF0, 3, 0x7E, 0x7F, 0xF7]),                        # sysex
          (0, [0xB0, 64, 100]),                                      # sustain on until the end
          (5, [0x90, 48, 60]), (20, [0x80, 48, 0]),
          (0, [0x90, 50, 64]),                                       # never ends
          (40, [0xFF, 0x2F, 0])]
    # track 2: drums and a tom roll on one tick, an off before any on
    t2 = [(0, [0x89, 38, 0]),
          (100, [0x99, 36, 100]), (0, [38, 90]), (0, [42, 70]), (0, [36, 60]),
          (24, [0x89, 36, 0]), (0, [38, 0]), (0, [42, 0]), (0, [36, 0]),
          (300, [0x99, 49, 127]), (500, [0x89, 49, 0]),
          (0, [0xFF, 0x2F, 0])]
    head = b'MThd' + struct.pack('>IHHH', 6, 1, 3, tpq)
    return head + track(t0) + track(t1) + track(t2)


def write_rows(path, rows):
    with open(path, 'w', newline='\n') as f:
        f.write('%d\n' % len(rows))
        for r in rows:
            f.write(' '.join(str(int(v)) for v in r) + '\n')


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    quirks = os.path.join(out, 'orpheus_quirks.mid')
    with open(quirks, 'wb') as f:
        f.write(quirks_midi())
    paths = sys.argv[2:] + [quirks]
    for path in paths:
        name = os.path.splitext(os.path.basename(path))[0]
        dst = os.path.join(out, name + '.mid')
        if os.path.abspath(path) != os.path.abspath(dst):
            shutil.copyfile(path, dst)
        tokens = load_midi(dst)
        write_rows(os.path.join(out, name + '.orpheus.tokens.txt'), [tokens])
        notes = save_midi_notes(tokens)
        write_rows(os.path.join(out, name + '.orpheus.notes.txt'), [n[1:] for n in notes])
        print('%-40s %5d tokens %5d notes' % (name, len(tokens), len(notes)))

    rnd = random.Random(16)
    rows = []
    for _ in range(40):
        row = []
        for _ in range(rnd.randint(0, 60)):
            r = rnd.random()
            if r < 0.25:
                row.append(rnd.randint(0, 255))
            elif r < 0.6:
                row.append(rnd.choice([256 + 128 * rnd.randint(0, 3) + rnd.randint(40, 44),
                                       rnd.randint(256, 16767)]))
            elif r < 0.95:
                row.append(rnd.randint(16768, 18815))
            else:
                row.append(rnd.randint(18816, 18819))
        rows.append(row)
    with open(os.path.join(out, 'orpheus_sanitize.txt'), 'w', newline='\n') as f:
        f.write('%d\n' % len(rows))
        for row in rows:
            f.write(' '.join(map(str, row)) + '\n')
            f.write(' '.join(map(str, sanitize_tokens(row))) + '\n')
    print('sanitize: %d rows' % len(rows))


if __name__ == '__main__':
    main()

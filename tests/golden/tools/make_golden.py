"""Golden files for the C++ port of midi-composer's v2 tokenizer (MidiEditor AI tests).

For every MIDI file: the tokens exactly as the Space makes a continue prompt (cc_eps 4,
tempo_eps 4, remap_track_channel, add_default_instr, no remove_empty_channels), and the
detokenized score of those tokens. Plus one compose prompt.

  make_golden.py OUT_DIR MIDI...
"""
# Kept in the editor's repository (tests/golden/tools) so the golden files can be made
# again from a checkout. It runs against the Python original it checks the C++ port
# against - see the docstring for what it needs.

import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ref_generate as r  # noqa: E402

tok = r.load_tokenizer()


def write_rows(path, rows):
    with open(path, 'w', newline='\n') as f:
        f.write('%d %d\n' % (len(rows), tok.max_token_seq))
        for row in rows:
            f.write(' '.join(str(int(v)) for v in row) + '\n')


def write_score(path, score):
    with open(path, 'w', newline='\n') as f:
        f.write('ticks %d tracks %d\n' % (score[0], len(score) - 1))
        for i, track in enumerate(score[1:]):
            f.write('track %d %d\n' % (i, len(track)))
            for e in track:
                f.write(' '.join([e[0]] + [str(int(v)) for v in e[1:]]) + '\n')


out = sys.argv[1]
os.makedirs(out, exist_ok=True)
for path in sys.argv[2:]:
    name = os.path.splitext(os.path.basename(path))[0]
    data = open(path, 'rb').read()
    shutil.copyfile(path, os.path.join(out, name + '.mid'))
    rows = tok.tokenize(r.MIDI.midi2score(data), cc_eps=4, tempo_eps=4, remap_track_channel=True,
                        add_default_instr=True, remove_empty_channels=False)
    rows = [list(x) + [tok.pad_id] * (tok.max_token_seq - len(x)) for x in rows]
    write_rows(os.path.join(out, name + '.tokens.txt'), rows)
    write_score(os.path.join(out, name + '.score.txt'), tok.detokenize(rows))
    print('%-40s %5d events' % (name, len(rows)))

# compose: app_onnx.py tab 0 - meter 3/4, key Dm, 140 BPM, accordion, distortion guitar,
# bass (pick), drum kit Power
rows = [[tok.bos_id] + [tok.pad_id] * (tok.max_token_seq - 1)]
rows.append(tok.event2tokens(['time_signature', 0, 0, 0, 3 - 1, 2 - 1]))
key_index = ['C♭', 'A♭m', 'G♭', 'E♭m', 'D♭', 'B♭m', 'A♭', 'Fm', 'E♭', 'Cm', 'B♭', 'Gm', 'F', 'Dm',
             'C', 'Am', 'G', 'Em', 'D', 'Bm', 'A', 'F♯m', 'E', 'C♯m', 'B', 'G♯m', 'F♯', 'D♯m', 'C♯',
             'A♯m'].index('Dm')
rows.append(tok.event2tokens(['key_signature', 0, 0, 0, key_index // 2 - 7 + 7, key_index % 2]))
rows.append(tok.event2tokens(['set_tempo', 0, 0, 0, 140]))
patches = {}
i = 0
for program in (21, 30, 34):
    patches[i] = program
    i = (i + 1) if i != 8 else 10
patches[9] = 16
for n, (c, p) in enumerate(patches.items()):
    rows.append(tok.event2tokens(['patch_change', 0, 0, n + 1, c, p]))
write_rows(os.path.join(out, 'compose_prompt.tokens.txt'), rows)
print('compose_prompt', len(rows), 'events')

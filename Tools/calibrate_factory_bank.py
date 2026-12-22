#!/usr/bin/env python3
"""Loudness-matches the factory bank and reports presets that sound too alike.
usage: calibrate_factory_bank.py <RenderBank exe> <params.json> <presets.txt> <bank.json> <volumes.json>"""
import json, os, subprocess, sys, tempfile
exe, params, src, bank, vol = sys.argv[1:]; here = os.path.dirname(os.path.abspath(__file__)); TARGET = -20.0
vols = json.load(open(vol)) if os.path.exists(vol) else {}
flat = tempfile.mktemp()
def build(): subprocess.check_call([sys.executable, here + '/build_factory_bank.py', params, src, bank, vol if os.path.exists(vol) else '-', flat])
def render(f=()):
    lines = open(flat).readlines(); h = len(lines) // 2; ps = []
    for part in (lines[:h], lines[h:]):
        t = tempfile.mktemp(); open(t, 'w').writelines(part); ps.append(subprocess.Popen([exe, t, *f], stdout=subprocess.PIPE, text=True))
    return [l.rstrip('\n').split('\t') for p in ps for l in p.communicate()[0].splitlines()]
for it in range(3):
    build(); rows = render()
    for n, l, *_ in rows: vols[n] = round(max(-40, min(6, vols.get(n, -12) + TARGET - float(l))), 2)
    json.dump(vols, open(vol, 'w'), indent=0, sort_keys=True)
build(); rows = render(('f',))
L = [float(r[1]) for r in rows]; print('loudness %.1f..%.1f dB, max peak %.2f' % (min(L), max(L), max(float(r[2]) for r in rows)))
print('off target:', [(r[0], r[1]) for r in rows if abs(float(r[1]) - TARGET) > 1.5])
F = [[float(x) for x in r[4].split()] for r in rows]; d = []
for i in range(len(F)):
    for j in range(i): d.append(((sum((a - b) ** 2 for a, b in zip(F[i], F[j])) / len(F[i])) ** .5, rows[i][0], rows[j][0]))
d.sort(); print('closest pairs (mean dB distance):'); [print('  %.2f  %s / %s' % x) for x in d[:10]]

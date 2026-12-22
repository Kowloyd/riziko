#!/usr/bin/env python3
"""Translates FactoryPresets/factory_presets.txt into Resources/FactoryBank.json.

usage: build_factory_bank.py <params.json> <presets.txt> <out.json> [volumes.json] [flat.txt]
  params.json  : written by the ParamDump tool (single source of truth for IDs and ranges)
  volumes.json : loudness trims written by calibrate_factory_bank.py

Tokens (space separated):
  o=WAVEfoot[:lLEVEL][:tCENTS][:sSEMI][:pPAN][:wPW][:mPWM][:xMORPH][:rA|rB],...  waves saw sq tri pu mo, '-' = off
  nz=noise dt=detune gl=glide ps=pwm source tr=s|m ag=c | v.5 | a.7 (character profile + amount)
  fa=cutoff,res,env,key,drive,sat     fb=mode,cutoff,res,env,key,drive,sat,morph   rt=ser|par|spl bl=blend
  e1..e4=A,D,S,R[,amount]  v=mono|cpoly|share|cchord|poly|uni|duo|xchord|stack  u=voices,detune,spread  ch=intervals
  sx=sync|sx|xm,s|d,xmod,freqmod[,env|lfo]   mx=src>dst:type:amount   l1..l3,g=wave,rate[,fade,delay[,division]]
  m=source>dest:amount[:via]  mo=len|div,shape,loop[,s]  mp=lane:amount:p1..p8  lu=16 user wave points
  ar=pattern,octaves,division,gate[,swing] ax=X x . steps  ao=osc mask hex  ara=ratchets
  sq=division:steps (semitones; x rest, ~ slide, ! accent, *n ratchet)  smod=step modulation
  cho/drv/dly/rev=...   @param_id=value sets any parameter directly
"""
import json, re, sys

WAVE = dict(saw=0, sq=1, tri=2, pu=3, mo=4); FOOT = {'16': 0, '8': 1, '4': 2, '2': 3}
LW = dict(sine=0, tri=1, sq=2, up=3, down=4, rand=5, sh=6, smooth=7, user=8)
DIV = ["4 bars","2 bars","1/1","1/2.","1/2","1/4.","1/4","1/4T","1/8.","1/8","1/8T","1/16.","1/16","1/16T","1/32","1/32T"]
SRC = {k: i for i, k in enumerate("none l1 l2 l3 g e1 e2 e3 e4 vel at pat slide wheel bend exp key rnd nrnd cc seq".split())}
DST = {k: i for i, k in enumerate("none pitch o1p o2p o3p o4p slave fine lvl o1l o2l o3l o4l pw xmod fm ring sync cutA cutB cutAB resA resB drive blend pan width amp noise l1r l2r cho drv dly dfb rev".split())}
FB = dict(lp12=0, lp24=1, hp12=2, hp24=3, bp12=4, bp24=5, notch=6, svf=7)
MODE = dict(mono=(0,0), cpoly=(0,1), share=(0,2), cchord=(0,6), poly=(1,3), uni=(1,4), duo=(1,5), xchord=(1,6), stack=(1,7))
LANE = dict(pit='pitch', pwm='pwm', lev='level', cut='cutoff', res='res', xm='xmod', st='stereo')
fl = lambda s: float(s)

def parse(tokens):
    p, mods, mats = {}, 0, 0
    p.update({f"osc{i}_level": 0 for i in range(1, 5)}); p.update({f"osc{i}_on": 0 for i in range(1, 5)})
    def seq(prefix, names, vals):
        for n, v in zip(names, vals): p[f"{prefix}{n}"] = fl(v)
    for tok in tokens.split():
        if tok[0] == '@':
            k, v = tok[1:].split('='); p[k] = fl(v); continue
        k, v = tok.split('=', 1); a = v.split(',')
        if k == 'o':
            for i, o in enumerate(a, 1):
                if o == '-': continue
                f = o.split(':'); m = re.fullmatch(r'(saw|sq|tri|pu|mo)(16|8|4|2)', f[0]); assert m, o
                p[f"osc{i}_on"] = 1; p[f"osc{i}_level"] = .8; p[f"osc{i}_wave"] = WAVE[m[1]]; p[f"osc{i}_octave"] = FOOT[m[2]]
                for x in f[1:]:
                    key = dict(l='level', t='tune', s='semi', p='pan', w='pw', m='pwm', x='morph', r='route')[x[0]]
                    p[f"osc{i}_{key}"] = dict(A=1, B=2)[x[1:]] if x[0] == 'r' else fl(x[1:])
        elif k == 'nz': p['noise_level'] = fl(v)
        elif k == 'dt': p['detune'] = fl(v)
        elif k == 'gl': p['glide_time'] = fl(v)
        elif k == 'tr': p['voice_trigger'] = int(v == 'm')
        elif k == 'ps': p['pwm_source'] = dict(env=0, l1=1, l2=2, l3=3, g=4)[v]
        elif k == 'ag': p['char_profile'] = 'cva'.index(v[0]); p['char_amount'] = fl(v[1:] or 0)
        elif k == 'fa': seq('flta_', ('cutoff', 'res', 'env', 'key', 'drive', 'sat'), a)
        elif k == 'fb': p['fltb_mode'] = FB[a[0]]; seq('fltb_', ('cutoff', 'res', 'env', 'key', 'drive', 'sat', 'morph'), a[1:])
        elif k == 'rt': p['flt_routing'] = ['ser', 'par', 'spl'].index(v)
        elif k == 'bl': p['flt_blend'] = fl(v)
        elif re.fullmatch('e[1-4]', k): seq(f"env{k[1]}_", ('attack', 'decay', 'sustain', 'release', 'amount'), a)
        elif k == 'v': p['voice_engine'], p['voice_mode'] = MODE[v]
        elif k == 'u': seq('uni_', ('voices', 'detune', 'spread'), a)
        elif k == 'ch':
            p['chord_size'] = len(a) + 1
            for i, x in enumerate(a): p[f"chord_note{i+2}"] = fl(x)
        elif k == 'sx':
            p['sx_on'] = 1; p['sx_mode'] = ['sync', 'sx', 'xm'].index(a[0]); p['sx_link'] = 'sd'.index(a[1]); p['sx_xmod'] = fl(a[2]); p['sx_freqmod'] = fl(a[3])
            if len(a) > 4: p['sx_source'] = ['env', 'lfo'].index(a[4])
        elif k == 'mx':
            mats += 1; m = re.fullmatch(r'(\d)>(\d):(\w+):([\d.]+)', v)
            p[f"omx{mats}_src"], p[f"omx{mats}_dst"], p[f"omx{mats}_type"], p[f"omx{mats}_amount"] = int(m[1]), int(m[2]), dict(sync=1, ring=2, xmod=3, fm=4)[m[3]], fl(m[4])
        elif k in ('l1', 'l2', 'l3', 'g'):
            q = 'glfo_' if k == 'g' else f"lfo{k[1]}_"; p[q + 'wave'] = LW[a[0]]; p[q + 'rate'] = fl(a[1])
            if len(a) > 2: p[q + 'fade'] = fl(a[2])
            if len(a) > 3: p[q + 'delay'] = fl(a[3])
            if len(a) > 4: p[q + 'sync'] = 1; p[q + 'division'] = DIV.index(a[4])
        elif k == 'lu':
            for i, x in enumerate(a, 1): p[f"lfouser_{i}"] = fl(x)
        elif k == 'm':
            mods += 1; f = v.split(':'); s, d = f[0].split('>'); q = f"mod{mods+1}_"
            p[q + 'source'], p[q + 'dest'], p[q + 'amount'] = SRC[s], DST[d], fl(f[1])
            if len(f) > 2: p[q + 'via'] = SRC[f[2]]
        elif k == 'mw': p['mod1_amount'] = fl(v)
        elif k == 'mo':
            p['motion_on'] = 1; p['motion_shape'] = ['smooth', 'linear', 'step'].index(a[1]); p['motion_loop'] = int(a[2])
            if len(a) > 3: p['motion_sync'] = 1; p['motion_division'] = DIV.index(a[0])
            else: p['motion_length'] = fl(a[0])
        elif k == 'mp':
            l, amt, pts = v.split(':'); l = LANE[l]; p[f"motion_{l}_amount"] = fl(amt); pts = pts.split(','); assert len(pts) == 8, tok
            for i, x in enumerate(pts, 1): p[f"motion_{l}_{i}"] = fl(x)
        elif k == 'ar':
            p['arp_on'] = 1; p['arp_pattern'] = dict(up=0, down=1, ud=2, rnd=3, play=4, chord=5)[a[0]]
            p['arp_octaves'], p['arp_division'], p['arp_gate'] = int(a[1]), DIV.index(a[2]), fl(a[3])
            if len(a) > 4: p['arp_swing'] = fl(a[4])
        elif k == 'ax':
            p['arp_length'] = p.get('arp_length', len(v))
            for i, c in enumerate(v, 1): p[f"arps{i}_on"] = int(c != '.'); p[f"arps{i}_accent"] = int(c == 'X')
        elif k == 'ao':
            p['arp_oscseq'] = 1
            for i, c in enumerate(v, 1): p[f"arps{i}_oscs"] = int(c, 16)
        elif k == 'ara':
            for i, c in enumerate(v, 1): p[f"arps{i}_ratchet"] = int(c)
        elif k == 'sq':
            d, st = v.split(':'); st = st.split(','); p['seq_on'] = 1; p['seq_division'] = DIV.index(d); p['seq_length'] = len(st)
            for i, x in enumerate(st, 1):
                m = re.fullmatch(r'(x|-?\d+)([~!]*)(\*\d)?', x); assert m, x; q = f"seqs{i}_"
                if m[1] == 'x': p[q + 'on'] = 0; continue
                p[q + 'pitch'] = int(m[1]); p[q + 'slide'] = int('~' in m[2]); p[q + 'vel'] = 1 if '!' in m[2] else .72
                if m[3]: p[q + 'ratchet'] = int(m[3][1:])
        elif k == 'smod':
            for i, x in enumerate(a, 1): p[f"seqs{i}_mod"] = fl(x)
        elif k == 'cho': p['cho_on'] = 1; p['cho_mode'] = ['classic', 'ens', 'dim'].index(a[0]); seq('cho_', ('rate', 'depth', 'mix'), a[1:])
        elif k == 'drv': p['drv_on'] = 1; p['drv_mode'] = ['tube', 'trans', 'soft', 'hard'].index(a[0]); seq('drv_', ('amount', 'tone', 'mix'), a[1:])
        elif k == 'dly': p['dly_on'] = 1; p['dly_mode'] = ['analog', 'dig', 'tape', 'pp'].index(a[0]); p['dly_division'] = DIV.index(a[1]); seq('dly_', ('feedback', 'tone', 'mix'), a[2:])
        elif k == 'rev': p['rev_on'] = 1; p['rev_mode'] = ['room', 'plate', 'hall', 'shim'].index(a[0]); seq('rev_', ('size', 'damp', 'mix'), a[1:])
        else: raise ValueError('unknown token ' + tok)
    return p

def main():
    defs = {d['id']: d for d in json.load(open(sys.argv[1]))}
    vols = json.load(open(sys.argv[4])) if len(sys.argv) > 4 and sys.argv[4] != '-' else {}
    out, cat, fam = [], None, None
    for n, line in enumerate(open(sys.argv[2], encoding='utf-8'), 1):
        line = line.strip()
        if not line or line[0] == '#': continue
        if line[0] == '[': cat, fam = [x.strip() for x in line[1:-1].split('|')]; continue
        name, tags, tokens = [x.strip() for x in line.split('|')]
        try:
            p = parse(tokens); p['master_volume'] = vols.get(name, -12)
            for k, v in p.items():
                d = defs[k]; assert d['min'] - 1e-6 <= v <= d['max'] + 1e-6, f"{k}={v} outside {d['min']}..{d['max']}"
        except Exception as e: sys.exit(f"line {n} ({name}): {e!r}")
        p = {k: round(v, 5) for k, v in p.items() if abs(v - defs[k]['def']) > 1e-7}
        out.append(dict(name=name, category=cat, family=fam, tags=tags.split(','), params=p))
    assert len(out) == 300 and len({x['name'] for x in out}) == 300, len(out)
    json.dump(dict(format='mpx-bank', version=1, name='Factory', presets=out), open(sys.argv[3], 'w'), separators=(',', ':'))
    if len(sys.argv) > 5:
        with open(sys.argv[5], 'w') as f:
            for x in out: f.write(x['name'] + '\t' + x['category'] + '\t' + ';'.join(f"{k}={v}" for k, v in x['params'].items()) + '\n')
    print(len(out), 'presets,', sum(len(x['params']) for x in out), 'values')
main()

"""Turns the free fonts in this folder into engine/fonts.cpp, so the engine needs no font library."""
import struct, zlib, pathlib
D = pathlib.Path(__file__).parent
def tables(p):
    b = p.read_bytes(); n = struct.unpack('>H', b[12:14])[0]; o = {}
    for i in range(n):
        t, off, cl, ol, _ = struct.unpack('>4sIIII', b[44+20*i:64+20*i]); d = b[off:off+cl]; o[t.decode()] = zlib.decompress(d) if cl < ol else d
    return o
def bake(p):
    t = tables(p); em = struct.unpack('>H', t['head'][18:20])[0]; lf = struct.unpack('>h', t['head'][50:52])[0]; ng = struct.unpack('>H', t['maxp'][4:6])[0]; nh = struct.unpack('>H', t['hhea'][34:36])[0]
    loca = struct.unpack(f'>{ng+1}I', t['loca'][:4*(ng+1)]) if lf else [2*x for x in struct.unpack(f'>{ng+1}H', t['loca'][:2*(ng+1)])]
    cm = t['cmap']; m = {}
    for i in range(struct.unpack('>H', cm[2:4])[0]):
        o = struct.unpack('>I', cm[8+8*i:12+8*i])[0]
        if struct.unpack('>H', cm[o:o+2])[0] != 4: continue
        sc = struct.unpack('>H', cm[o+6:o+8])[0]//2; a = o+14; g = lambda k, q, f='H': struct.unpack(f'>{sc}{f}', cm[a+k:a+k+2*sc]); end = g(0, 0); st = g(2*sc+2, 0); dl = g(4*sc+2, 0, 'h'); ro = g(6*sc+2, 0); rb = a+6*sc+2
        for s in range(sc):
            for c in range(st[s], min(end[s], 255)+1):
                if ro[s] == 0: gi = (c+dl[s]) & 65535
                else: q = rb+2*s+ro[s]+2*(c-st[s]); gi = struct.unpack('>H', cm[q:q+2])[0]; gi = (gi+dl[s]) & 65535 if gi else 0
                if gi: m[c] = gi
    def glyph(gi):
        b = t['glyf'][loca[gi]:loca[gi+1]]
        if not b: return []
        nc = struct.unpack('>h', b[:2])[0]; p = 10
        if nc < 0:
            out = []
            while 1:
                fl, g2 = struct.unpack('>HH', b[p:p+4]); p += 4
                if fl & 1: dx, dy = struct.unpack('>hh', b[p:p+4]); p += 4
                else: dx, dy = struct.unpack('>bb', b[p:p+2]); p += 2
                sx = sy = 1
                if fl & 8: sx = sy = struct.unpack('>h', b[p:p+2])[0]/16384; p += 2
                elif fl & 64: sx, sy = [x/16384 for x in struct.unpack('>hh', b[p:p+4])]; p += 4
                out += [[(x*sx+dx, y*sy+dy, on) for x, y, on in c] for c in glyph(g2)]
                if not fl & 32: return out
        ends = struct.unpack(f'>{nc}H', b[p:p+2*nc]); p += 2*nc; p += 2+struct.unpack('>H', b[p:p+2])[0]; n = ends[-1]+1; F = []
        while len(F) < n:
            f = b[p]; p += 1; F.append(f)
            if f & 8: F += [f]*b[p]; p += 1
        def co(s, same):
            nonlocal p; v = 0; o = []
            for f in F:
                if f & s: v += b[p] if f & same else -b[p]; p += 1
                elif not f & same: v += struct.unpack('>h', b[p:p+2])[0]; p += 2
                o.append(v)
            return o
        X = co(2, 16); Y = co(4, 32); o = []; s = 0
        for e in ends: o.append([(X[i], Y[i], F[i] & 1) for i in range(s, e+1)]); s = e+1
        return o
    def flat(c):
        q = []
        for i, a in enumerate(c):
            b = c[(i+1) % len(c)]; q.append(a)
            if not a[2] and not b[2]: q.append(((a[0]+b[0])/2, (a[1]+b[1])/2, 1))
        k = next(i for i, a in enumerate(q) if a[2]); q = q[k:]+q[:k]; o = []; i = 0
        while i < len(q):
            a = q[i]; o.append(a[:2]); b = q[(i+1) % len(q)]
            if b[2]: i += 1; continue
            d = q[(i+2) % len(q)]
            for j in range(1, 6): u = j/6; o.append(tuple((1-u)**2*a[z]+2*u*(1-u)*b[z]+u*u*d[z] for z in (0, 1)))
            i += 2
        return o
    out = []
    for c in list(range(32, 127))+[0xb0, 0xb7, 0xe9]:
        if c not in m: continue
        gi = m[c]; adv = struct.unpack('>H', t['hmtx'][4*min(gi, nh-1):4*min(gi, nh-1)+2])[0]/em
        cs = ','.join('{'+','.join(f'{{{x/em:.4f}f,{y/em:.4f}f}}' for x, y in flat(k))+'}' for k in glyph(gi) if len(k) > 2)
        out.append(f'{{{c},{{{adv:.4f}f,{{{cs}}}}}}}')
    return '{{'+',\n'.join(out)+'}}'
fs = ['inter-latin-900-normal', 'anton-latin-400-normal', 'playfair-display-latin-700-normal', 'caveat-latin-700-normal']
(D.parent/'engine/fonts.cpp').write_text('#include "core.h"\nFont FONTS[4]={\n'+',\n'.join(bake(D/(f+'.woff')) for f in fs)+'};\n'); print('fonts.cpp ok')

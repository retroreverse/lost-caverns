"""Listing rows (address, length, text, note) for every code segment; Worldgroup 2.00 import names."""
import os
import re, sys, subprocess, tempfile
from pathlib import Path
sys.dont_write_bytecode = True
W = Path(__file__).resolve().parent
REF = W.parent / 'ref/CHRGAME.DLL'
CODE = range(1, 17)
KIT = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/wg200-patches/toolchain/WG20DLIB'
src = (W.parent / 'ne.py').read_text()
exec(compile(src, 'ne.py', 'exec'), globals())


def imports():
    names = {}
    for lib in ('GALIMP.LIB', 'GSBLIMP.LIB', 'MSGIMP.LIB'):
        if not (KIT / lib).exists(): continue
        b = (KIT / lib).read_bytes()
        for m in re.finditer(rb'\x88..\x00\xa0\x01\x01', b, re.S):
            p = m.end(); n = b[p]; name = b[p + 1:p + 1 + n].decode('latin1'); p += 1 + n
            n = b[p]; mod = b[p + 1:p + 1 + n].decode('latin1'); p += 1 + n
            names[mod.split('.')[0], b[p] | b[p + 1] << 8] = name[1:].lower() if name[0] == '_' else name
    return names


NAMES = imports()
body = (W.parents[1] / 'tournament-chess2-dos/analysis/nedis.py').read_text()
body = body[body.index('def listing('):body.index("if __name__")].replace('pos - low < 256', 'pos - low < 1024').replace('jump - 0x800', 'jump - 0x1800').replace('NE(path), {**imports(), **imports_wg12()}', 'NE(path), NAMES')
exec(compile(body, 'nedis.py', 'exec'), globals())


def functions(path, seg):
    rows = listing(path, seg, 0x1a8 if seg == 1 else 0)
    if seg == 8: rows = [r for r in rows if not (0x1e90 <= r[0] < 0x1eae or 0x2425 <= r[0] < 0x2437)]
    out = []; cur = []; far = 0; prev = ''
    for r in rows:
        if cur and (prev == 'retf' or (prev.startswith('dw') and not r[2].startswith('dw'))):
            if not r[2].startswith(('dw', 'db')) and r[0] > far: out.append(cur); cur = []
        if seg == 8 and r[0] in (0x1eae, 0x2437) and cur: out.append(cur); cur = []; far = 0
        cur.append(r); prev = r[2]
        m = re.match(r'j\w+ 0x([0-9a-f]+)$', prev)
        if m: far = max(far, int(m[1], 16))
    return out + [cur]


if __name__ == '__main__':
    for seg in CODE:
        fs = functions(REF, seg); print(seg, len(fs), ' '.join('%04x' % f[0][0] for f in fs))

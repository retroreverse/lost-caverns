"""Annotated listing:  dis.py SEG START [END]   (function at START when END is missing); strings of the module shown.
The activation routine (6:084C-0B13) is left out."""
import re, sys
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import nedis
seg, a = int(sys.argv[1]), int(sys.argv[2], 16)
fs = nedis.functions(nedis.REF, seg)
b = int(sys.argv[3], 16) if len(sys.argv) > 3 else next(f[-1][0] + 1 for f in fs if f[0][0] <= a <= f[-1][0])
for f in fs:
    for o, n, t, note in f:
        if a <= o < b and not (seg == 6 and 0x84c <= o < 0xb14): print(f'{o:04x} {t}' + (f' ; {note}' if note else ''))

"""Clean build of CHRGAME.DLL (Lost Caverns 1.19, DOS), then the comparison.

    python3 build.py        # exit 0 only if the DLL is byte-identical to the released one

Deletes obj/, ref/ and out/, stages everything again (prepare.py), then in headless DOSBox Staging: BBSMSX, IMPLIB,
BCC, TLINK.  TLINK's output is the DLL; nothing is changed after the link and nothing is taken from the original DLL.
"""
import shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dos, prepare

TOOLS = {'b:BIN/BCC.EXE': '87c6dfbad817', 'b:BIN/TLINK.EXE': 'ab8b8b96c1bd', 'b:BIN/IMPLIB.EXE': 'ef489c6a308b',
         'k:BBSMSX.EXE': 'dec916da1c16', 'p:BC3/LIB/C0PHDLL.OBJ': '6a22aed8ab93', 'p:BC3/LIB/PHAPI.LIB': '9a3858381611',
         's:gcomm.h': '0eb54df90a0e', 's:majorbbs.h': 'cac7f2fd8e70', 's:bbsutils.h': '81f8617c118a'}


def main():
    for tool, sha in TOOLS.items():
        path = dos.MOUNTS[tool[0]] / tool[2:]
        assert sha256(path.read_bytes()).hexdigest().startswith(sha), f'{path} is not the expected file'
    obj, ref, out = prepare.OBJ, prepare.REF, prepare.OUT
    for d in (obj, ref, out): shutil.rmtree(d, ignore_errors=True)
    prepare.main()
    bad, warned = dos.run(obj, 'RUN.BAT', 1200) != 0, 0
    for o in prepare.OBJECTS:
        log = obj / f'{o}.LOG'
        lines = log.read_text('cp437').splitlines() if log.exists() else []
        errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
        warned += sum(l.startswith('Warning') for l in lines)
        made = (obj / f'{o}.OBJ').exists()
        if errors or not made: bad = True; print(f'{o}: object {"made" if made else "MISSING"}', *errors, sep='\n    ')
    link = (obj / 'LINK.LOG').read_text('cp437') if (obj / 'LINK.LOG').exists() else 'Error: not run'
    for l in link.splitlines():
        if 'rror' in l or 'arning' in l or 'ndefined' in l: print('TLINK:', l)
    print(f'{len(prepare.OBJECTS)} C files, {warned} compiler warnings (obj/*.LOG)')
    if bad or not (obj / 'LINK.OK').exists(): print('build failed'); return 1
    out.mkdir()
    shutil.copyfile(obj / prepare.DLL, out / prepare.DLL)
    return subprocess.run([sys.executable, '-B', str(prepare.HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())

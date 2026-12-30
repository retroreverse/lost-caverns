"""Stage the inputs of the CHRGAME.DLL (Lost Caverns 1.19, DOS) build in obj/ and ref/.

Everything but SRC/ is a genuine vendor file, read from read-only places:

    release archive      CHRGAME.MSG (BBSMSX makes the message numbers, CHRGAME.H, of it) and the original DLL
    Worldgroup 2.0 DOS   MAJORBBS.EXE, GALMSG.DLL, GALGSBL.DLL: IMPLIB makes the import libraries of them
    build kit            Borland C++ 3.1, Phar Lap 286 SDK, BBSMSX; Worldgroup 2.00 headers (see dos.py)
"""
import io, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF, OUT = (HERE / d for d in ('SRC', 'obj', 'ref', 'out'))
ARCHIVES = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP')
ARCHIVE = ARCHIVES / '2 Modules/Games/Lost Caverns/Lost Caverns 1.19 DOS.zip'
HOST = ARCHIVES / '1 Host/Worldgroup DOS/Worldgroup 2.0 DOS [6faa04].zip'
DLL, MSGFILE = 'CHRGAME.DLL', 'CHRGAME.MSG'
DLL_SHA = '2613ff66325c66c2c80e2b14518ed12765b7b2cba3fd5262f34136e3e6bc57ce'
# import library: (host file, zip in the archive, start of the file's SHA-256)
HOST_FILES = {'GALIMP': ('MAJORBBS.EXE', 'GALWGS.ZIP', '1b1bb8e9ffde'), 'MSGIMP': ('GALMSG.DLL', 'GALDLL.ZIP', 'f8863290b5b6'),
              'GSBLIMP': ('GALGSBL.DLL', 'GALDLL.ZIP', 'ff5be9429845')}
# link order.  LCHIGH + LCSYSOP and LCLOOK + LCSHOP are small enough for TLINK to pack each pair into one segment.
OBJECTS = ('CHRGAME LCMOVE LCITEM LCTICK LCCHAR LCUTIL LCWALK LCVARS LCMONST LCHIGH LCSYSOP LCPLAYR LCROOM LCLOOK LCSHOP '
           'LCSPELL LCHELP LCLOCK').split()
CFG = ['-P-c -d -mh! -h -Tt', '-DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op -O -Z', '-3 -g255 -w-pro -w-par',
       r'-I.;S:\;P:\INC;B:\INCLUDE']


def nested(archive, *path):
    """A file inside zips inside a zip (the archives are only read)."""
    data = Path(archive).read_bytes()
    for name in path:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            data = z.read(next(n for n in z.namelist() if n.upper().endswith(name.upper())))
    return data


def original(): return nested(ARCHIVE, DLL)


def main():
    for d in (OBJ, REF): d.mkdir(parents=True, exist_ok=True)

    def put(name, lines): (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))
    data = original()
    assert sha256(data).hexdigest() == DLL_SHA, 'not the expected DLL'
    (REF / DLL).write_bytes(data)
    (OBJ / MSGFILE).write_bytes(nested(ARCHIVE, MSGFILE))
    for name, zipname, sha in HOST_FILES.values():
        data = nested(HOST, zipname, name)
        assert sha256(data).hexdigest().startswith(sha), f'{name} is not the expected file'
        (OBJ / name).write_bytes(data)
    # SRC/ is UTF-8; the box characters of the room map are code page 437 on the BBS
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_text('utf-8').replace('\n', '\r\n').encode('cp437'))
    put('CC.CFG', CFG)
    put('BUILD.LNK', [r'P:\BC3\LIB\C0PHDLL +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'CHRGAME.MAP', r'P:\BC3\LIB\PHAPI ' + ' '.join(HOST_FILES) + ' /Twd /s /n', 'CHRGAME.DEF'])
    put('RUN.BAT', ['@echo off', r'path B:\BIN', r'K:\BBSMSX CHRGAME > MSX.LOG'] +
        [f'implib {lib}.LIB {f[0]} >> IMPLIB.LOG' for lib, f in HOST_FILES.items()] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])

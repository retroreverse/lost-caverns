"""Headless DOSBox Staging runner for the CHRGAME.DLL (Lost Caverns 1.19) build.

    K: The Major BBS 6.2 SDK directory (only BBSMSX.EXE is used), read-only
    B: Borland C++ 3.1   P: Phar Lap 286 SDK   S: Worldgroup 2.00 headers, read-only
    C: the work directory
No window, no sound.  Nothing but the batch file runs.
"""
import os, shutil, subprocess, sys
from pathlib import Path

RESEARCH = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research'
KIT = RESEARCH / 'point-patches-fromtag/work/td/build/drive'
MOUNTS = {'k': KIT / 'BBSV6', 'b': KIT / 'BC31', 'p': KIT / 'RUN286',
          's': RESEARCH / 'wg200-patches/work/base200/src'}


def run(work, batch, timeout=600):
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', TZ='UTC')
    env.pop('DISPLAY', None); env.pop('WAYLAND_DISPLAY', None)
    args = ['timeout', str(timeout), 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): args += ['-set', s]
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} "{p}" -ro']
    args += ['-c', f'mount c "{work}"', '-c', 'c:', '-c', f'call {batch}', '-c', 'exit']
    with (Path(work) / 'dosbox.log').open('w') as f:
        return subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode


if __name__ == '__main__': sys.exit(run(Path(sys.argv[1]).resolve(), sys.argv[2]))

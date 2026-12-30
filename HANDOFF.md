# Lost Caverns 1.19 (DOS) / lost-caverns-dos: HANDOFF (2026-12-23)

**Status: byte-identical.** `out/CHRGAME.DLL` is TLINK's own output, `cmp -s` exit 0 against a fresh extraction. No
post-link step.

| | |
|---|---|
| Archive | `2 Modules/Games/Lost Caverns/Lost Caverns 1.19 DOS.zip`, member `CHRGAME.DLL` (dated 1996-08-02) |
| Size | 240,277 bytes, built and released |
| SHA-256, built and released | `2613ff66325c66c2c80e2b14518ed12765b7b2cba3fd5262f34136e3e6bc57ce` |
| NE | 36 of 36 segments and 11,304 of 11,304 relocation records the same, 0 differing header bytes |

    python3 build.py      # deletes obj/, ref/ and out/, rebuilds, compares; exit 0 = identical (about 10 seconds)
    python3 compare.py    # against a fresh extraction: whole file (cmp -s), then segment by segment

**Vendor.** Original Cheersoft: `CHRGAME.MDF` says "Developer: Cheersoft", the release notes are signed Russell Sprague,
and no file of the archive contains "Elwynor".

## Files

- `SRC/`: 18 C files in link order (list in `prepare.py`), `LC.H` (records, flags, prototypes), `CHRGAME.DEF`. No inline
  assembly, no `\x` escapes, no hex data. UTF-8; `prepare.py` turns it into code page 437 for the compiler.
- `SRC/LCACTIV.H`: the routine that makes the activation code, included by `LCUTIL.C`. It has a table of 36 small decimal
  numbers, which is the original's own data. **Do not publish or commit it**, nor `out/`, `ref/` and `obj/` (vendor files).
  `CHRGAME.MSG` in the release and in `obj/` has a value for the option `ACTCOD`: do not print it.
- `prepare.py` (staging, link order, options), `dos.py` (DOSBox runner), `ne.py` (NE reader), `tools/dis.py`
  (disassembler; leaves the activation routine out, but do not dump data segment 22 with other tools).
- `CHRGAME.H` (message numbers) is made in the build by `BBSMSX` from the release's `CHRGAME.MSG`.

## Toolchain

Vendor tools in DOSBox Staging, from read-only places. `build.py` and `prepare.py` check the hashes.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), huge model |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up, library | Phar Lap 286 `C0PHDLL.OBJ` (`6a22aed8ab93`), `PHAPI.LIB` (`9a3858381611`) |
| Headers | Worldgroup 2.00 DOS, `research/wg200-patches/work/base200/src` (from `wg20src.zip`) |
| Import libraries | made in the build by `IMPLIB.EXE` (`ef489c6a308b`), see below |

Flags: `-P-c -d -mh! -h -Tt -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op -O -Z -3`.

**Import libraries.** The original imports from `MAJORBBS`, `GALMSG` and `GALGSBL`. The Worldgroup 2.0 kit's libraries
say `MAJORBBS.DLL` and so on, which changes 49 header bytes. So the build runs `IMPLIB` on the released host files of
`Worldgroup 2.0 DOS [6faa04].zip`. Nothing is taken from the game's DLL.

## What is certain and what is not

- The match proves code and data. Names, comments, layout and file names are ours. File boundaries are proven by the data
  segments: one for each object file. TLINK packed `LCHIGH` + `LCSYSOP` and `LCLOOK` + `LCSHOP` into one code segment each.
- Local variables that are declared and never used leave no trace, so any the author had are missing.
- `score` must not be declared in `LC.H`: with an earlier `extern`, `LCHIGH.C` compiles differently.
- Not run on a BBS.

## Found in the original, and kept

Marked in the source where they are. The ones that matter to players or sysops:

- Move editor: after the energy question the substate is `MOVABL`, but the code handles `MONABL`, so a new move cannot
  be finished.
- `flags&=!P_AUTO` and `flags&=0` clear all of a player's flags, not only auto attack.
- `room_is_open()`: its last two tests let nearly everyone in at any hour.
- Classes and races are tested with a 16-bit `1<<n`, so numbers above 15 do not work for moves, spells and help.
- The shop looks at the price of the second item, and charges by the weight carried instead of the item chosen.
- `remove_bonuses()` has the option numbers with the wrong sign.
- Lockers: the arrays have 3 elements but are used from 1 to 3; `free_sack_slot()` looks in the locker; the lock command
  reads a word that is not there; the price of a locker is never charged.
- `show_players_in()` has an empty loop, so players in neighbor rooms are never shown.
- Spell 19 (hurt) falls into 20 (make an item).

## Not done

- **1.14** (`Lost Caverns 1.14 DOS.zip`): its DLL has 187,029 bytes and 11 segments, a differently divided program. It
  needs work of its own; this source does not build it.
- Nothing committed or pushed. Nothing outside this directory was changed, apart from scratch files.

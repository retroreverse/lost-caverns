# Release Notes — Lost Caverns v1.19 — Worldgroup 3.x NT Port (`CHRGAME.DLL`)

## What's Fixed / New in This Release

- **New Worldgroup 3.x NT Port:** Added a native 32-bit Worldgroup 3.x NT build of `CHRGAME.DLL` (143,360 bytes, exporting `_init__chrgame`) using Borland C++ 5.0 (`BCC32` + `TLINK32`) along with `nt/build.py`, `nt/BUILD.BAT`, `nt/CHRGAME.DEF`, `nt/CHRGAME.H`, `nt/bbsutils.h`, and `nt/wg3_compat.c`.
- **Freshly Compiled Message Catalog:** Built `CHRGAME.MCV` (81,992 bytes) from `CHRGAME.MSG` using `WGSMSX.EXE`.
- **Unified Single-Source Tree:** Minimal `#ifdef GCWINNT` guards in `SRC/LC.H`, `SRC/CHRGAME.C`, `SRC/LCCHAR.C`, `SRC/LCPLAYR.C`, `SRC/LCUTIL.C`, `SRC/LCROOM.C`, and `SRC/LCHELP.C` preserve 100% Tier 1 byte-exact compatibility with the original MajorBBS 6.x / Worldgroup 2.0 DOS build (`240,277` bytes, SHA-256 `2613ff66325c66c2c80e2b14518ed12765b7b2cba3fd5262f34136e3e6bc57ce`).
- **CP437 Source Staging:** `nt/build.py` converts UTF-8 `SRC/*.C` and `SRC/*.H` to CP437 CRLF before invoking `BCC32` so room-map box-drawing characters and version strings match the original BBS output.

## DOS vs NT Behavioral & Compatibility Choices

- **256-Line Safety:** Per-channel session state is dynamically allocated (`alczer(nterms * sizeof(struct session))`), per-user state lives in the dynamic volatile data area (`dclvda(sizeof(struct chrvda) + 100)`), and all legacy `user[...]` / `othusp = user` / `othusp++` accesses are guarded under `#ifdef GCWINNT` to use `usroff()` and `uacoff()`. References to `othusp->class` are guarded to use `othusp->usrcls` on NT, and the unused DOS `othexp = extoff(othusn)` assignment in `list_players()` is omitted on NT.
- **Btrieve / DFA Compatibility:** `nt/wg3_compat.c` maps all 18 legacy DOS Btrieve calls (`opnbtv`, `setbtv`, `rstbtv`, `clsbtv`, `acqbtv`, `agebtv`, `agtbtv`, `ahibtv`, `alebtv`, `altbtv`, `qeqbtv`, `insbtv`, `dinsbtv`, `invbtv`, `updbtv`, `dupdbtv`, `upvbtv`, `delbtv`) to Worldgroup 3.x DFA APIs (`dfaOpen`, `dfaSetBlk`, `dfaRstBlk`, `dfaClose`, `dfaAcqEQ`, `dfaAcqGE`, `dfaAcqGT`, `dfaAcqHI`, `dfaAcqLE`, `dfaAcqLT`, `dfaQueryEQ`, `dfaInsert`, `dfaInsertDup`, `dfaInsertV`, `dfaUpdate`, `dfaUpdateDup`, `dfaUpdateV`, `dfaDelete`), including NULL-safe `clsbtv()` and a 16 KB scratch buffer when `NULL` is passed as a destination buffer.
- **Exact On-Disk & VDA Record Layouts:** All 10 on-disk Btrieve record structs (`locker`, `item`, `shop`, `spell`, `move`, `monster`, `player`, `help`, `room`, `score`) and all 3 overlaid VDA structs (`chrvda`, `itmvda`, `monvda`) use `#pragma option -a1` with 16-bit `LC_INT` / `LC_UINT` (`short` / `unsigned short`) fields on NT, verified at compile time in `nt/wg3_compat.c` (`507`, `505`, `505`, `505`, `510`, `510`, `2057`, `252`, `1001`, `507`, `1307`, `1067`, and `1383` bytes respectively), preserving binary compatibility with the original `.VIR` / `.DAT` files and `ROOMCOPY` / `EXITCOPY` layout offsets without database conversion.
- **Editor, Module & Message Catalog Compatibility:** Uses `HMCVFILE` for `gamemb`, `LC_INT` (`SHORT` / `GBOOL` on NT) for `login_message()`, `play()`, and the 5 `bgnedt()` completion callbacks (`new_room_edited`, `monster_edited`, `item_edited`, `room_edited`, `help_edited`), defines `LEVEL3` as `0` when omitted by `WGSMSX.EXE`, and provides the `msgbyts` global in `nt/wg3_compat.c`.

## Built-vs-Copied Asset Manifest (`lost-caverns-nt-port-nt.zip`)

### Built from Source
| File | Size (bytes) | Origin |
|---|---:|---|
| `CHRGAME.DLL` | 143,360 | Freshly compiled from `SRC/*.C` (18 files) + `nt/wg3_compat.c` (Borland C++ 5.0 `BCC32` + `TLINK32`) |
| `CHRGAME.MCV` | 81,992 | Freshly compiled from `CHRGAME.MSG` via `WGSMSX.EXE` |

### Copied Unaltered from Original v1.19 Distribution
| File | Size (bytes) | Purpose |
|---|---:|---|
| `CHRGAME.MDF` | 296 | Worldgroup / MajorBBS module definition file |
| `CHRGAME.MSG` | 125,376 | Game text & configuration catalog source |
| `CHRMMI.VIR` | 1,536 | Virgin Btrieve monsters/moves/items/shops/spells/lockers database template |
| `CHRHIGH.VIR` | 5,120 | Virgin Btrieve high-scores database template |
| `CHRROOM.VIR` | 6,144 | Virgin Btrieve rooms database template |
| `CHRPLYR.VIR` | 6,144 | Virgin Btrieve players database template |
| `CHRGHLP.VIR` | 1,536 | Virgin Btrieve help/keyword database template |
| `CHRGAME.RLN` | 6,086 | Original v1.19 Beta release notes |

### Documentation
| File | Purpose |
|---|---|
| `RELEASE_NOTES.md` | This changelog, compatibility notes, manifest, and install guide |

## Sysop Installation

1. Back up any existing `CHRGAME.*` and `CHR*.DAT` / `CHR*.VIR` files in your Worldgroup 3.x NT server directory.
2. Unzip `lost-caverns-nt-port-nt.zip` into your Worldgroup 3.x NT server directory (skip overwriting existing `CHR*.DAT` files if upgrading an existing installation with saved world/player state).
3. Run Worldgroup Configuration (`WGSETUP` / `CNF`) to verify module options (`CHRGAME.MSG`), add Lost Caverns (`CHRGAME`) to your menu tree, and restart the BBS.
4. To reproduce the original unmodified MajorBBS 6.x / Worldgroup 2.0 DOS binary byte-for-byte, run `python3 build.py --target dos`.

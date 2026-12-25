# linker_pc — Call of Duty: World at War Fastfile Linker (Byte-Identical Source)

Compiles with Visual C++ 2005 (8.0) to the exact bytes of the original `linker_pc.exe`, with the metadata stamp described below.

A source reconstruction of `linker_pc.exe`, the tool that links assets into fastfiles (it reads the zone source lists, loads the
converted materials, images, models, animations, effects, sounds, menus, weapons, destructibles and the compiled map, and writes the
compressed `.ff` file) that shipped with version 1.2 of the Call of Duty: World at War mod tools (linked 2009-03-13). The
source is written so that Microsoft Visual C++ 2005 reproduces the original machine code and layout.

This project is not affiliated with or endorsed by Activision, Treyarch, Infinity Ward, id Software, ZeniMax or Microsoft.
"Call of Duty" and "Quake" are trademarks of their respective owners and are used here only to describe what the code is.
No game data, no original binary and no Microsoft software is part of this repository.

## Status

- **265 of 265** translation units compile and link into the image: 100 of the program and 165 of the libraries it contains. Every
  function of the image is identical to the original in code, relocations and data.
- The program links normally. `--identical` writes a separate copy with the recorded link-time stamp fields (PE time stamp, debug
  directory time stamp, CodeView GUID and age, and the PE checksum computed from the result). That copy is **byte-identical** to the
  original: 1,171,456 bytes, SHA-256 `5818b1b303e223d0c4b3a718e15d42e2bae0500bf62982db1eec3a15922251eb`. Code, data, imports, layout
  and the Rich header come from compilation and linking; the stamp changes only the metadata fields.
- Byte identity proves the compiled image, not the source text: where several spellings compile to the same bytes, the choice among
  them is not evidence about the original.
- The source also contains functions that the linker discards. They are reconstructions, not recovered code, and are marked as such.

Details: [docs/KNOWN_DIFFERENCES.md](docs/KNOWN_DIFFERENCES.md). The C/C++ runtime, zlib, minizip, LibTomCrypt and LibTomMath are
third-party code.

## Requirements

- Windows and Python 3.9 or later (standard library only).
- Visual C++ 2005 SP1: `cl.exe` 14.00.50727.762 and `link.exe` 8.00.50727.762, with its static runtime.
- Windows Server 2003 R2 Platform SDK (March 2006): headers, import libraries and `mt.exe`.
- DirectX SDK (March 2008): headers and `d3dx9.lib`.
- Every tool and library file the build uses is SHA-256 pinned in `build/linker_pc.json`; other versions are refused.
- The original image contains source paths below `D:\cod5\cod\modsrc`. With `--identical` the build therefore creates the directory
  junctions `libs` and `src\database` there for the length of the compilation and removes them afterwards; this needs a drive `D:`.
  It refuses to run if one of the two already exists, and it touches nothing else there. A build without `--identical` does not need
  the path.

## Build

```bat
python -I build\build.py --out <empty folder> --vc <VC folder> --sdk <Platform SDK folder> --dxsdk <DirectX SDK folder> --identical
```

The folders can also be given as the environment variables `LINKER_PC_VC`, `LINKER_PC_SDK` and `LINKER_PC_DXSDK`. The build runs from
any working directory and any location of the repository. It compiles the 265 units listed in `build/linker_pc.json` (well under
a minute), links them and embeds the manifest. With `--identical` it also writes `linker_pc_identical.exe`; the last line is
`IDENTICAL to the original image` when that file equals the original. It never runs the resulting program. The output folder also
receives the compiler and linker logs, the link map and the PDB.

## Binaries

This repository contains no executables. The program it rebuilds is the original `linker_pc.exe` from the World at War mod tools;
if you just need the tool, use the official mod tools.

## How the match is established

Each function is compiled with the original compiler and measured flags. Its instruction bytes, relocation targets, jump tables and
C++ exception-handling contributions must agree with the original. The complete linked image is then compared byte for byte,
including headers, data, imports and padding. The per-function checks used private tooling; the standalone build needs only the
source in `src/` and the manifest in `build/linker_pc.json`. Where several spellings give identical bytes, the choice among them is
not evidence about the original source.

## Repository layout

```
src/        the reconstruction (linker/ the program itself, common/ shared tool code, src/ engine code: database (asset writing and
            fastfile streams), gfx_d3d, xanim, EffectsCore, qcommon, universal, ui, game, bgame, stringed, script, physics, win32
            and the sound files; libs/ third-party libraries)
build/      build.py, linker_pc.json (units, flags, link line, pinned tool chain, recorded stamp values)
docs/       known differences, evidence, inferred names
COPYING     GPLv3 with id Software's additional terms
THIRD_PARTY_NOTICES.md
```

## License

GPL-3.0-or-later with the additional terms id Software applied to its Wolfenstein source releases: see [COPYING](COPYING). Files that
carry id Software's original Quake III Arena header keep it (GPL version 2 or, at your option, any later version), which is used
here under version 3. Third-party code (zlib, minizip, LibTomCrypt, LibTomMath) is under its own terms: see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Credits

- Reconstruction by Jane.
- Published by Rose.

Evidence and sources (details in [EVIDENCE.md](docs/EVIDENCE.md) and [INFERRED_NAMES.md](docs/INFERRED_NAMES.md)):

- id Software: Quake III Arena and the Return to Castle Wolfenstein and Wolfenstein: Enemy Territory source releases, the base of
  the engine family.
- Jean-loup Gailly and Mark Adler (zlib 1.1.4), Gilles Vollant (minizip), Tom St Denis (LibTomCrypt and LibTomMath).
- Function and variable names come from strings in the binary, the published sources above and the symbol tables, link maps and
  debug information of other builds of the same game family, wherever the compiled image agrees; the rest are descriptive.

## Ports

This repository is the byte-identical reference build and stays that way. Ports to x64, to modern compilers or to other
platforms are welcome as forks; the hope is that someone takes this on.

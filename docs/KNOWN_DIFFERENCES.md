# Known differences and limits

The stamped image has **zero differing, added or missing bytes** compared with the original `linker_pc.exe` from version 1.2 of the
World at War mod tools: **1,171,456 bytes**, SHA-256 `5818b1b303e223d0c4b3a718e15d42e2bae0500bf62982db1eec3a15922251eb`.

## Metadata that changes with each link

A fresh link writes a new time stamp and CodeView identity. With `--identical`, `build/build.py` sets these fields in a separate copy
to the values of the original image, which are recorded in `build/linker_pc.json`, and recomputes the PE checksum over the result:

| Field | Original value |
| --- | --- |
| COFF time stamp and debug directory time stamp | `0x49BAEDCF` (2009-03-13 23:35:43 UTC) |
| CodeView (RSDS) GUID | `b9b553b4-c100-4946-a778-99882b5cbd90` |
| PDB age | 1 |
| PE checksum | `0x00121F8B`, computed over the stamped image |

The original PDB path is given to the linker (`/PDBALTPATH`). Headers, sections, instructions, constants, initialised data, imports,
padding and the Rich header otherwise come from ordinary compilation and linking; the build never patches code or data.

## Source paths

LibTomCrypt's assertions and one assertion of the program store the path of their source file. The original was compiled below
`D:\cod5\cod\modsrc`, so a byte-identical image can only be made with the source at that place; `--identical` uses temporary directory
junctions for it. Without `--identical` these 55 strings hold the paths of the machine that builds it.

## Functions that the linker discards

The original was linked with `/OPT:REF` and `/OPT:ICF`: unused functions are removed, and functions with equal code are merged into
one. Which of several equal functions survives also depends on the functions that were removed. The original program had such unused
functions, but nothing of them is left in the image. The source therefore contains plausible ones, in the style of the file they stand
in, chosen so that the linker makes the same choices as in the original. They are not recovered code. Each is marked
`Dead-code reconstruction (not original source)`; none of them contributes a byte to the image.

The order of a few unused functions and of the explicit template instantiations in `src/src/database/db_assetnames.cpp` was chosen for the
same reason.

## What is a choice

- Names without a surviving witness are descriptive: see [INFERRED_NAMES.md](INFERRED_NAMES.md).
- Where several spellings compile to identical bytes, the spelling in the source is one of them; it is not a claim about the
  original text.
- `CM_CullBox` (`src/src/qcommon/cm_trace.cpp`, `cm_mesh.cpp`) is `__forceinline`: it is inlined at every call in the image, and Visual
  C++ 2005 does not inline it with plain `inline`.
- The seven row pointers in `R_WaterSimulationUpdateFrame` are `__restrict`, as the debug information of the Black Ops server shows
  for the same function.
- `volatile` stands on values that are passed to interlocked functions, on the allocation counter in `db_stream_save.cpp` and on two
  reads in `cm_test.cpp` and `cm_trace.cpp`. In those three places the original program repeats a read that the compiler would
  otherwise drop, and other builds of the same functions do so too.
- `CM_CullBox`, `trace_t` and the vector class of `cm_tracebox.h` exist in more than one file in slightly different forms, because the
  compiled objects differ.
- Inline assembly is used only where the original has it: the fast memory routines and `BoxOnPlaneSide` published with Quake III Arena,
  the x87 rounding and sine/cosine helpers and the `int 3` breakpoint helper.

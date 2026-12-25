# Inferred names

The binary carries no symbol table. A name is taken from the strongest witness available, in this order:

1. **Published source.** Functions, types and variables that descend from Quake III Arena, Return to Castle Wolfenstein /
   Enemy Territory or one of the libraries keep the published spelling.
2. **Strings in `linker_pc.exe`.** Error and progress messages name routines and variables. Assertions are switched off in this
   program except in `src/src/database/db_auth.cpp`.
3. **Symbols of related original builds.** The Call of Duty 4 Xbox 360 debug builds (2007) carry a PDB and link map with function,
   type and member names for the shared engine code; version 1.0 of the World at War mod tools
   has the assertion texts that 1.2 lacks; World at War console builds and the Black Ops dedicated server PDB name the same files in
   other versions.
4. **Descriptive names.** Code without any surviving witness is named after what it does, in the style of the surrounding
   Quake / Call of Duty code. This applies mainly to functions and file-level variables of `src/linker/linker.cpp` and
   `src/linker/linker_mapents.cpp`, which exist only in this tool, to many local variables, and to all functions marked
   `Dead-code reconstruction (not original source)`.

A spelling found in a sibling build is evidence for the name, not proof that this binary used it.

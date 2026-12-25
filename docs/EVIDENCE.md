# Evidence

The reconstruction is checked against one binary, the original `linker_pc.exe` (World at War mod tools 1.2, linked 2009-03-13,
1,171,456 bytes). Everything else below informed names, types, file organisation and code shape; none of it replaced the comparison
with the image.

## The original program

- Machine code, relocations, data, imports and the Rich header: the compiler (Visual C++ 2005 SP1), the linker version, the flags
  (`/O2`, `/MT`, `/GS`, linked with `/OPT:REF /OPT:ICF`) and the import libraries.
- Strings in the binary: console messages, option names, the paths of LibTomCrypt's assertions and one assertion path of the program
  (`D:\cod5\cod\modsrc\src\database\db_auth.cpp`). All other assertions are switched off; the source keeps their expressions.
- The debug directory: the PDB path `D:\cod5\cod\cod5modtools\bin\linker_pc.pdb`.

## Published source

- id Software: Quake III Arena (`qcommon`, `botlib`, `q3map` common code) and the Return to Castle Wolfenstein and Wolfenstein: Enemy
  Territory source releases. The shared engine code and the tool library descend from them; where the binary agrees, their text is
  kept as published.
- zlib 1.1.4, minizip (unzip 0.15), LibTomCrypt 1.17 and LibTomMath 0.41.

## Other builds of the same code family

- `linker_pc.exe` of version 1.0 of the World at War mod tools (November 2008) and of the Call of Duty 4 mod tools (January 2008): the
  same program in earlier states.
- The other World at War mod tools and the console builds of World at War, whose symbols name shared engine code.
- The Call of Duty 4 Xbox 360 debug builds (2007), whose PDB files and link maps name the shared engine code, its types and
  members, and give the order of the object files.
- The Call of Duty: Black Ops dedicated server symbol files, which name later versions of the same shared files.

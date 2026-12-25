/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef COM_STRINGTABLE_H
#define COM_STRINGTABLE_H

struct StringTable
{
	const char *name;
	int columnCount;
	int rowCount;
	const char **values;
};

#endif

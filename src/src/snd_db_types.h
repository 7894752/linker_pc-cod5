/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef SND_DB_TYPES_H
#define SND_DB_TYPES_H

struct PackIndexHeader
{
	unsigned int magic;
	unsigned int version;
	unsigned int count;
	unsigned int totalSize;
	unsigned int flags;
};

struct PackIndexEntry
{
	unsigned int hash;
	unsigned int offset;
	unsigned int size;
};

struct PackIndex
{
	const char *name;
	PackIndexHeader header;
	PackIndexEntry *entries;
};

#endif

/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef DB_ASSETLIST_H
#define DB_ASSETLIST_H

#include "db_assettype.h"
#include "db_assetheader.h"

struct ScriptStringList
{
	int count;
	const char **strings;
};

struct XAsset
{
	XAssetType type;
	XAssetHeader header;
};

struct XAssetList
{
	ScriptStringList stringList;
	int assetCount;
	XAsset *assets;
};

#endif

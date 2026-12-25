/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef R_LIGHTGRID_H
#define R_LIGHTGRID_H

#include "../qcommon/qfiles.h"

struct GfxLightGridRow
{
	unsigned short colStart;
	unsigned short colCount;
	unsigned short zStart;
	unsigned short zCount;
	unsigned int firstEntry;
};

struct GfxLightGrid
{
	bool hasLightRegions;
	unsigned int sunPrimaryLightIndex;
	unsigned short mins[3];
	unsigned short maxs[3];
	unsigned int rowAxis;
	unsigned int colAxis;
	unsigned short *rowDataStart;
	unsigned int rawRowDataSize;
	unsigned char *rawRowData;
	unsigned int entryCount;
	GfxLightGridEntry *entries;
	unsigned int colorCount;
	GfxLightGridColors *colors;
};

struct GfxLightRegionAxis
{
	float dir[3];
	float midPoint;
	float halfSize;
};

struct GfxLightRegionHull
{
	float kdopMidPoint[9];
	float kdopHalfSize[9];
	unsigned int axisCount;
	GfxLightRegionAxis *axis;
};

struct GfxLightRegion
{
	unsigned int hullCount;
	GfxLightRegionHull *hulls;
};

#endif

/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef COM_BSP_API_H
#define COM_BSP_API_H

#include "../universal/assertive.h"

struct ComPrimaryLight
{
	unsigned char type;
	unsigned char canUseShadowMap;
	unsigned char exponent;
	unsigned char unused;
	short primaryLightIndex;
	float color[3];
	float dir[3];
	float origin[3];
	float radius;
	float cosHalfFovOuter;
	float cosHalfFovInner;
	float cosHalfFovExpanded;
	float rotationLimit;
	float translationLimit;
	const char *defName;
};

struct ComWaterCell
{
	short waterheight;
	char flooroffset;
	unsigned char shoredist;
	unsigned char color[4];
};

struct ComBurnableCell
{
	int x;
	int y;
	unsigned char *data;
};

struct ComWaterHeader
{
	int minx;
	int miny;
	int maxx;
	int maxy;
};

struct ComBurnableHeader
{
	int minx;
	int miny;
	int maxx;
	int maxy;
};

struct ComWorld
{
	const char *name;
	int isInUse;
	unsigned int primaryLightCount;
	ComPrimaryLight *primaryLights;
	ComWaterHeader waterHeader;
	unsigned int numWaterCells;
	ComWaterCell *waterCells;
	ComBurnableHeader burnableHeader;
	unsigned int numBurnableCells;
	ComBurnableCell *burnableCells;
};

extern ComWorld comWorld;

static inline unsigned int Com_GetPrimaryLightCount( void )
{
	assert( comWorld.isInUse );
	return comWorld.primaryLightCount;
}

static inline const ComPrimaryLight *Com_GetPrimaryLight( unsigned int primaryLightIndex )
{
	assert( comWorld.isInUse );
	assert( primaryLightIndex < comWorld.primaryLightCount );
	return &comWorld.primaryLights[primaryLightIndex];
}

#endif

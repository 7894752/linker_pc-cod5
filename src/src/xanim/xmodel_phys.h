/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef XMODEL_PHYS_H
#define XMODEL_PHYS_H

#include "../physics/physpreset.h"

struct cplane_s;

struct cbrushside_t
{
	cplane_s *plane;
	unsigned int materialNum;
	short firstAdjacentSideOffset;
	unsigned char edgeCount;
};

struct __declspec(align(16)) BrushWrapper
{
	float mins[3];
	int contents;
	float maxs[3];
	unsigned int numsides;
	cbrushside_t *sides;
	short axialMaterialNum[2][3];
	unsigned char *baseAdjacentSide;
	short firstAdjacentSideOffsets[2][3];
	unsigned char edgeCount[2][3];
	unsigned int numverts;
	float (*verts)[3];
	int totalEdgeCount;
	cplane_s *planes;
};

struct PhysGeomInfo
{
	BrushWrapper *brush;
	int type;
	float orientation[3][3];
	float offset[3];
	float halfLengths[3];
};

struct PhysGeomList
{
	unsigned int count;
	PhysGeomInfo *geoms;
	PhysMass mass;
};

#endif

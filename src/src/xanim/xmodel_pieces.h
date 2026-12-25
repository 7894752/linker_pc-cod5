/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef XMODEL_PIECES_H
#define XMODEL_PIECES_H

struct XModel;

struct XModelCollTri_s
{
	float plane[4];
	float svec[4];
	float tvec[4];
};

struct XModelCollSurf_s
{
	XModelCollTri_s *collTris;
	int numCollTris;
	float mins[3];
	float maxs[3];
	int boneIdx;
	int contents;
	int surfFlags;
};

struct XModelPiece
{
	XModel *model;
	float offset[3];
};

struct XModelPieces
{
	const char *name;
	int numpieces;
	XModelPiece *pieces;
};

#endif

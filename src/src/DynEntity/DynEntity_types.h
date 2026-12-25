/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef DYNENTITY_TYPES_H
#define DYNENTITY_TYPES_H

#include "../physics/physpreset.h"

struct XModel;
struct FxEffectDef;
struct XModelPieces;

struct GfxPlacement
{
	float quat[4];
	float origin[3];
};

enum DynEntityType
{
	DYNENT_TYPE_INVALID = 0,
	DYNENT_TYPE_CLUTTER = 1,
	DYNENT_TYPE_DESTRUCT = 2,
	DYNENT_TYPE_COUNT = 3
};

enum DynEntityDrawType
{
	DYNENT_DRAW_MODEL = 0,
	DYNENT_DRAW_BRUSH = 1,
	DYNENT_DRAW_COUNT = 2
};

struct DynEntityDef
{
	DynEntityType type;
	GfxPlacement pose;
	XModel *xModel;
	unsigned short brushModel;
	unsigned short physicsBrushModel;
	FxEffectDef *destroyFx;
	XModelPieces *destroyPieces;
	PhysPreset *physPreset;
	unsigned char physConstraints[4];
	int health;
	PhysMass mass;
	int flags;
	int contents;
	unsigned short targetname;
	unsigned short pad;
};

struct DynEntityPose
{
	GfxPlacement pose;
	float radius;
};

struct DynEntityClient
{
	int physObjId;
	unsigned short flags;
	unsigned short lightingHandle;
	int health;
	unsigned short burnTime;
	unsigned short fadeTime;
};

struct DynEntityServer
{
	unsigned short flags;
	int health;
};

struct DynEntityColl
{
	unsigned short sector;
	unsigned short nextEntInSector;
	float linkMins[2];
	float linkMaxs[2];
	int contents;
	float origin[2];
};

#endif

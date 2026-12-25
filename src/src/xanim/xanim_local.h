/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef XANIM_LOCAL_H
#define XANIM_LOCAL_H

enum XAnimPartType
{
	PART_TYPE_NO_QUAT = 0,
	PART_TYPE_HALF_QUAT = 1,
	PART_TYPE_FULL_QUAT = 2,
	PART_TYPE_HALF_QUAT_NO_SIZE = 3,
	PART_TYPE_FULL_QUAT_NO_SIZE = 4,
	PART_TYPE_SMALL_TRANS = 5,
	PART_TYPE_TRANS = 6,
	PART_TYPE_TRANS_NO_SIZE = 7,
	PART_TYPE_NO_TRANS = 8,
	PART_TYPE_ALL = 9,
	PART_TYPE_COUNT = 10
};

union XAnimIndices
{
	unsigned char *_1;
	unsigned short *_2;
	void *data;
};

union XAnimDynamicIndices
{
	unsigned char _1[1];
	unsigned short _2[1];
};

union XAnimDynamicIndicesTrans
{
	unsigned char _1[1];
	unsigned short _2[1];
};

union XAnimDynamicIndicesDeltaQuat
{
	unsigned char _1[1];
	unsigned short _2[1];
};

union XAnimDynamicFrames
{
	unsigned char (*_1)[3];
	unsigned short (*_2)[3];
};

struct XAnimPartTransFrames
{
	float mins[3];
	float size[3];
	XAnimDynamicFrames frames;
	XAnimDynamicIndicesTrans indices;
};

union XAnimPartTransData
{
	XAnimPartTransFrames frames;
	float frame0[3];
};

struct XAnimPartTrans
{
	unsigned short size;
	unsigned char smallTrans;
	XAnimPartTransData u;
};

struct XAnimDeltaPartQuatDataFrames
{
	short (*frames)[2];
	XAnimDynamicIndicesDeltaQuat indices;
};

union XAnimDeltaPartQuatData
{
	XAnimDeltaPartQuatDataFrames frames;
	short frame0[2];
};

struct XAnimDeltaPartQuat
{
	unsigned short size;
	XAnimDeltaPartQuatData u;
};

struct XAnimDeltaPart
{
	XAnimPartTrans *trans;
	XAnimDeltaPartQuat *quat;
};

struct XAnimNotifyInfo
{
	unsigned short name;
	float time;
};

struct XAnimParts
{
	const char *name;
	unsigned short dataByteCount;
	unsigned short dataShortCount;
	unsigned short dataIntCount;
	unsigned short randomDataByteCount;
	unsigned short randomDataIntCount;
	unsigned short numframes;
	bool bLoop;
	bool bDelta;
	unsigned char boneCount[PART_TYPE_COUNT];
	unsigned char notifyCount;
	unsigned char assetType;
	unsigned int randomDataShortCount;
	unsigned int indexCount;
	float framerate;
	float frequency;
	unsigned short *names;
	unsigned char *dataByte;
	short *dataShort;
	int *dataInt;
	short *randomDataShort;
	unsigned char *randomDataByte;
	int *randomDataInt;
	XAnimIndices indices;
	XAnimNotifyInfo *notify;
	XAnimDeltaPart *deltaPart;
};

#endif

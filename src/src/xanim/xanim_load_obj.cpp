/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <new>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "../script/scr_stringlist.h"

#define DOBJ_MAX_PARTS 128

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );

#include "xanim_local.h"

struct XAnimPartQuatFrames
{
	short (*frames)[4];
	XAnimDynamicIndices indices;
};

union XAnimPartQuatData
{
	XAnimPartQuatFrames frames;
	short frame0[4];
};

struct XAnimPartQuat
{
	unsigned short size;
	XAnimPartQuatData u;
};

struct XAnimPartQuatPtr
{
	XAnimPartQuat *quat;
	unsigned char partIndex;
};

struct XAnimPartTransPtr
{
	XAnimPartTrans *trans;
	unsigned char partIndex;
};

#define XANIM_FILE_VERSION 17
#define XANIM_FLAG_LOOP 1
#define XANIM_FLAG_DELTA 2
#define XANIM_QUAT_SCALE 32767
#define XANIM_SMALL_INDEX_LIMIT 256
#define XANIM_SHORT_INDEX_TABLE_LIMIT 64
#define XANIM_TEMP_HUNK_SIZE 0x20000
#define XANIM_VIEWMODEL_PREFIX_LEN 10
#define XANIM_NOTETRACK_ALLOC_TYPE 3
#define XANIM_BONE_ALLOC_TYPE 9
#define XANIM_HUNK_ALLOC_TYPE 12

static const char *g_highPrecisionParts[18] =
{
	"j_ankle_le",
	"j_ankle_ri",
	"j_clavicle_le",
	"j_clavicle_ri",
	"j_elbow_le",
	"j_elbow_ri",
	"j_hip_le",
	"j_hip_ri",
	"j_knee_le",
	"j_knee_ri",
	"j_mainroot",
	"j_shoulder_le",
	"j_shoulder_ri",
	"j_spine4",
	"j_spinelower",
	"j_spineupper",
	"j_wrist_le",
	"j_wrist_ri"
};

static XAnimPartTransPtr *g_partTransArray;
int marker_xanim_load_obj;
static char *g_simpleQuatBits;
static int g_highPrecisionPart[DOBJ_MAX_PARTS];
static HunkUser *g_animUser;
static XAnimPartQuatPtr *g_partQuatArray;

static short ConsumeShort( const unsigned char **pos )
{
	union
	{
		short val;
		unsigned char b[2];
	} u;
	memcpy( u.b, *pos, 2 );
	*pos += 2;
	return u.val;
}

static unsigned short ConsumeUShort( const unsigned char **pos )
{
	union
	{
		unsigned short val;
		unsigned char b[2];
	} u;
	memcpy( u.b, *pos, 2 );
	*pos += 2;
	return u.val;
}

static float ConsumeFloat( const unsigned char **pos )
{
	union
	{
		float val;
		unsigned char b[4];
	} u;
	memcpy( u.b, *pos, 4 );
	*pos += 4;
	return u.val;
}

/*
=============
ConsumeQuat
=============
*/
static void ConsumeQuat( const unsigned char **pos, short *out )
{
	int iQ;

	out[0] = ConsumeShort( pos );
	out[1] = ConsumeShort( pos );
	out[2] = ConsumeShort( pos );

	int x = out[0];
	int y = out[1];
	int z = out[2];
	int sq = XANIM_QUAT_SCALE * XANIM_QUAT_SCALE - x * x - y * y - z * z;
	if ( sq > 0 )
		iQ = (int)floorf( (float)((float)sqrt( (double)sq ) + 0.5) );
	else
		iQ = 0;
	out[3] = (short)iQ;
}

/*
=============
ConsumeQuat2
=============
*/
static void ConsumeQuat2( const unsigned char **pos, short *out )
{
	int iQ;

	out[0] = ConsumeShort( pos );

	int sq = XANIM_QUAT_SCALE * XANIM_QUAT_SCALE - out[0] * out[0];
	if ( sq > 0 )
		iQ = (int)floorf( (float)((float)sqrt( (double)sq ) + 0.5) );
	else
		iQ = 0;
	out[1] = (short)iQ;
}

/*
=============
LoadNoteTracks
=============
*/
static void LoadNoteTracks( const char *name, const unsigned char **pos, XAnimParts *parts, void *(*Alloc)(int) )
{
	int numNoteTracks = *(*pos)++;
	parts->notifyCount = (unsigned char)(numNoteTracks + 1);
	XAnimNotifyInfo *notify = (XAnimNotifyInfo *)Alloc( sizeof( XAnimNotifyInfo ) * parts->notifyCount );
	parts->notify = notify;

	for ( int i = 0; i < numNoteTracks; ++i )
	{
		notify->name = (unsigned short)SL_GetString_( (const char *)*pos, 0, XANIM_NOTETRACK_ALLOC_TYPE );
		*pos += strlen( (const char *)*pos ) + 1;
		unsigned short frame = ConsumeUShort( pos );
		if ( parts->numframes )
			notify->time = (float)frame / (float)parts->numframes;
		else
			notify->time = 0.0f;
		++notify;
	}
	notify->name = (unsigned short)SL_GetString_( "end", 0, XANIM_NOTETRACK_ALLOC_TYPE );
	notify->time = 1.0f;
}

/*
=============
LoadDeltaQuat
=============
*/
const unsigned char *LoadDeltaQuat( XAnimDeltaPart *deltaPart, void *(*Alloc)(int), const unsigned char *pos, unsigned short numloopframes, bool useSmallIndices )
{
	short q[4];
	unsigned short numQuatIndices = ConsumeUShort( &pos );
	if ( !numQuatIndices )
	{
		deltaPart->quat = NULL;
	}
	else if ( numQuatIndices == 1 )
	{
		ConsumeQuat2( &pos, q );
		deltaPart->quat = (XAnimDeltaPartQuat *)Alloc( 8 );
		deltaPart->quat->size = 0;
		deltaPart->quat->u.frame0[0] = q[0];
		deltaPart->quat->u.frame0[1] = q[1];
	}
	else
	{
		if ( useSmallIndices )
		{
			deltaPart->quat = (XAnimDeltaPartQuat *)Alloc( numQuatIndices + 8 );
			if ( numQuatIndices < numloopframes )
			{
				memcpy( deltaPart->quat->u.frames.indices._1, pos, numQuatIndices );
				pos += numQuatIndices;
			}
			else
			{
				for ( int i = 0; i < numQuatIndices; ++i )
					deltaPart->quat->u.frames.indices._1[i] = (unsigned char)i;
			}
		}
		else
		{
			deltaPart->quat = (XAnimDeltaPartQuat *)Alloc( 2 * numQuatIndices + 8 );
			if ( numQuatIndices < numloopframes )
			{
				memcpy( deltaPart->quat->u.frames.indices._2, pos, 2 * numQuatIndices );
				pos += 2 * numQuatIndices;
			}
			else
			{
				for ( int i = 0; i < numQuatIndices; ++i )
					deltaPart->quat->u.frames.indices._2[i] = (unsigned short)i;
			}
		}
		deltaPart->quat->size = numQuatIndices - 1;
		deltaPart->quat->u.frames.frames = (short (*)[2])Alloc( 4 * numQuatIndices );
		for ( int i = 0; i < numQuatIndices; ++i )
		{
			ConsumeQuat2( &pos, q );
			deltaPart->quat->u.frames.frames[i][0] = q[0];
			deltaPart->quat->u.frames.frames[i][1] = q[1];
		}
		for ( int i = 1; i < numQuatIndices; ++i )
		{
			short *prev = deltaPart->quat->u.frames.frames[i - 1];
			short *cur = deltaPart->quat->u.frames.frames[i];
			if ( prev[0] * cur[0] + prev[1] * cur[1] < 0 )
			{
				cur[0] = -cur[0];
				cur[1] = -cur[1];
			}
		}
	}
	return pos;
}

/*
=============
LoadTransFrames
=============
*/
static const unsigned char *LoadTransFrames( void *(*Alloc)(int), unsigned short numTransIndices, const unsigned char *pos, XAnimPartTrans *trans )
{
	trans->smallTrans = *pos++;
	trans->u.frames.mins[0] = ConsumeFloat( &pos );
	trans->u.frames.mins[1] = ConsumeFloat( &pos );
	trans->u.frames.mins[2] = ConsumeFloat( &pos );
	trans->u.frames.size[0] = ConsumeFloat( &pos );
	trans->u.frames.size[1] = ConsumeFloat( &pos );
	trans->u.frames.size[2] = ConsumeFloat( &pos );
	if ( trans->smallTrans )
		Vec3Scale( trans->u.frames.size, 1.0f / 255.0f, trans->u.frames.size );
	else
		Vec3Scale( trans->u.frames.size, 1.0f / 65535.0f, trans->u.frames.size );
	trans->size = numTransIndices - 1;
	if ( trans->smallTrans )
	{
		trans->u.frames.frames._1 = (unsigned char (*)[3])Alloc( 3 * numTransIndices );
		memcpy( trans->u.frames.frames._1, pos, 3 * numTransIndices );
		pos += 3 * numTransIndices;
	}
	else
	{
		trans->u.frames.frames._2 = (unsigned short (*)[3])Alloc( 6 * numTransIndices );
		memcpy( trans->u.frames.frames._2, pos, 6 * numTransIndices );
		pos += 6 * numTransIndices;
	}
	return pos;
}

/*
=============
XAnim_HasSmallTransFrames
=============
*/
// Dead-code reconstruction (not original source)
bool XAnim_HasSmallTransFrames( const XAnimPartTrans *trans )
{
	if ( !trans || !trans->size )
		return false;
	return trans->smallTrans != 0;
}

/*
=============
LoadDeltaTrans
=============
*/
const unsigned char *LoadDeltaTrans( const char *name, XAnimPartTrans **transPtr, void *(*Alloc)(int), const unsigned char *pos, unsigned short numloopframes, bool useSmallIndices )
{
	unsigned short numTransIndices = ConsumeUShort( &pos );
	if ( !numTransIndices )
	{
		*transPtr = NULL;
	}
	else if ( numTransIndices == 1 )
	{
		float frame0[3];
		frame0[0] = ConsumeFloat( &pos );
		frame0[1] = ConsumeFloat( &pos );
		frame0[2] = ConsumeFloat( &pos );
		*transPtr = (XAnimPartTrans *)Alloc( 16 );
		(*transPtr)->size = 0;
		Vec3Copy( frame0, (*transPtr)->u.frame0 );
	}
	else
	{
		if ( useSmallIndices )
		{
			*transPtr = (XAnimPartTrans *)Alloc( numTransIndices + 32 );
			if ( numTransIndices < numloopframes )
			{
				memcpy( (*transPtr)->u.frames.indices._1, pos, numTransIndices );
				pos += numTransIndices;
			}
			else
			{
				for ( int i = 0; i < numTransIndices; ++i )
					(*transPtr)->u.frames.indices._1[i] = (unsigned char)i;
			}
		}
		else
		{
			*transPtr = (XAnimPartTrans *)Alloc( 2 * numTransIndices + 32 );
			if ( numTransIndices < numloopframes )
			{
				memcpy( (*transPtr)->u.frames.indices._2, pos, 2 * numTransIndices );
				pos += 2 * numTransIndices;
			}
			else
			{
				for ( int i = 0; i < numTransIndices; ++i )
					(*transPtr)->u.frames.indices._2[i] = (unsigned short)i;
			}
		}
		pos = LoadTransFrames( Alloc, numTransIndices, pos, *transPtr );
	}
	return pos;
}

static void *XAnimTempAlloc( int size )
{
	return Hunk_UserAlloc( g_animUser, size, 4 );
}

/*
=============
LoadPartQuat
=============
*/
static const unsigned char *LoadPartQuat( const unsigned char *pos, XAnimPartQuatPtr *partQuatPtr, bool bFlipped, bool bSimpleQuat, unsigned short numloopframes, bool useSmallIndices )
{
	short q[4];
	unsigned short size;
	int allocSize;
	unsigned short numQuatIndices = ConsumeUShort( &pos );
	if ( !numQuatIndices )
	{
		partQuatPtr->quat = NULL;
	}
	else if ( numQuatIndices == 1 )
	{
		if ( bSimpleQuat )
		{
			ConsumeQuat2( &pos, q );
			if ( bFlipped )
			{
				q[0] = -q[0];
				q[1] = -q[1];
			}
			partQuatPtr->quat = (XAnimPartQuat *)XAnimTempAlloc( 8 );
			partQuatPtr->quat->u.frame0[0] = q[0];
			partQuatPtr->quat->u.frame0[1] = q[1];
		}
		else
		{
			ConsumeQuat( &pos, q );
			if ( bFlipped )
			{
				q[0] = -q[0];
				q[1] = -q[1];
				q[2] = -q[2];
				q[3] = -q[3];
			}
			partQuatPtr->quat = (XAnimPartQuat *)XAnimTempAlloc( 12 );
			partQuatPtr->quat->u.frame0[0] = q[0];
			partQuatPtr->quat->u.frame0[1] = q[1];
			partQuatPtr->quat->u.frame0[2] = q[2];
			partQuatPtr->quat->u.frame0[3] = q[3];
		}
		partQuatPtr->quat->size = 0;
	}
	else
	{
		if ( useSmallIndices )
		{
			allocSize = numQuatIndices + 8;
			partQuatPtr->quat = (XAnimPartQuat *)XAnimTempAlloc( allocSize );
			if ( numQuatIndices < numloopframes )
			{
				memcpy( partQuatPtr->quat->u.frames.indices._1, pos, numQuatIndices );
				pos += numQuatIndices;
			}
			else
			{
				for ( int i = 0; i < numQuatIndices; ++i )
					partQuatPtr->quat->u.frames.indices._1[i] = (unsigned char)i;
			}
		}
		else
		{
			partQuatPtr->quat = (XAnimPartQuat *)XAnimTempAlloc( 2 * numQuatIndices + 8 );
			if ( numQuatIndices < numloopframes )
			{
				memcpy( partQuatPtr->quat->u.frames.indices._2, pos, 2 * numQuatIndices );
				pos += 2 * numQuatIndices;
			}
			else
			{
				for ( int i = 0; i < numQuatIndices; ++i )
					partQuatPtr->quat->u.frames.indices._2[i] = (unsigned short)i;
			}
		}

		if ( bSimpleQuat )
		{
			partQuatPtr->quat->u.frames.frames = (short (*)[4])XAnimTempAlloc( 4 * numQuatIndices );
			ConsumeQuat2( &pos, q );
			if ( bFlipped )
			{
				q[0] = -q[0];
				q[1] = -q[1];
			}
			((short (*)[2])partQuatPtr->quat->u.frames.frames)[0][0] = q[0];
			((short (*)[2])partQuatPtr->quat->u.frames.frames)[0][1] = q[1];
			for ( int i = 1; i < numQuatIndices; ++i )
			{
				ConsumeQuat2( &pos, q );
				((short (*)[2])partQuatPtr->quat->u.frames.frames)[i][0] = q[0];
				((short (*)[2])partQuatPtr->quat->u.frames.frames)[i][1] = q[1];
			}
			for ( int i = 1; i < numQuatIndices; ++i )
			{
				short *cur = ((short (*)[2])partQuatPtr->quat->u.frames.frames)[i];
				short *prev = ((short (*)[2])partQuatPtr->quat->u.frames.frames)[i - 1];
				if ( prev[0] * cur[0] + prev[1] * cur[1] < 0 )
				{
					cur[0] = -cur[0];
					cur[1] = -cur[1];
				}
			}
		}
		else
		{
			partQuatPtr->quat->u.frames.frames = (short (*)[4])XAnimTempAlloc( 8 * numQuatIndices );
			ConsumeQuat( &pos, q );
			if ( bFlipped )
			{
				q[0] = -q[0];
				q[1] = -q[1];
				q[2] = -q[2];
				q[3] = -q[3];
			}
			partQuatPtr->quat->u.frames.frames[0][0] = q[0];
			partQuatPtr->quat->u.frames.frames[0][1] = q[1];
			partQuatPtr->quat->u.frames.frames[0][2] = q[2];
			partQuatPtr->quat->u.frames.frames[0][3] = q[3];
			for ( int i = 1; i < numQuatIndices; ++i )
			{
				ConsumeQuat( &pos, q );
				partQuatPtr->quat->u.frames.frames[i][0] = q[0];
				partQuatPtr->quat->u.frames.frames[i][1] = q[1];
				partQuatPtr->quat->u.frames.frames[i][2] = q[2];
				partQuatPtr->quat->u.frames.frames[i][3] = q[3];
			}
			for ( int i = 1; i < numQuatIndices; ++i )
			{
				short *prev = partQuatPtr->quat->u.frames.frames[i - 1];
				short *cur = partQuatPtr->quat->u.frames.frames[i];
				if ( prev[0] * cur[0] + prev[1] * cur[1] + prev[2] * cur[2] + prev[3] * cur[3] < 0 )
				{
					cur[0] = -cur[0];
					cur[1] = -cur[1];
					cur[2] = -cur[2];
					cur[3] = -cur[3];
				}
			}
		}
		size = numQuatIndices - 1;
		partQuatPtr->quat->size = size;
	}
	return pos;
}

/*
=============
LoadPartTrans
=============
*/
static const unsigned char *LoadPartTrans( XAnimPartTransPtr *partTransPtr, const unsigned char *pos, unsigned short numloopframes, bool useSmallIndices )
{
	unsigned short numTransIndices = ConsumeUShort( &pos );
	if ( !numTransIndices )
	{
		partTransPtr->trans = NULL;
	}
	else if ( numTransIndices == 1 )
	{
		float frame0[3];
		frame0[0] = ConsumeFloat( &pos );
		frame0[1] = ConsumeFloat( &pos );
		frame0[2] = ConsumeFloat( &pos );
		partTransPtr->trans = (XAnimPartTrans *)XAnimTempAlloc( 16 );
		partTransPtr->trans->size = 0;
		Vec3Copy( frame0, partTransPtr->trans->u.frame0 );
	}
	else
	{
		if ( useSmallIndices )
		{
			partTransPtr->trans = (XAnimPartTrans *)XAnimTempAlloc( numTransIndices + 32 );
			if ( numTransIndices < numloopframes )
			{
				memcpy( partTransPtr->trans->u.frames.indices._1, pos, numTransIndices );
				pos += numTransIndices;
			}
			else
			{
				for ( int i = 0; i < numTransIndices; ++i )
					partTransPtr->trans->u.frames.indices._1[i] = (unsigned char)i;
			}
		}
		else
		{
			partTransPtr->trans = (XAnimPartTrans *)XAnimTempAlloc( 2 * numTransIndices + 32 );
			if ( numTransIndices < numloopframes )
			{
				memcpy( partTransPtr->trans->u.frames.indices._2, pos, 2 * numTransIndices );
				pos += 2 * numTransIndices;
			}
			else
			{
				for ( int i = 0; i < numTransIndices; ++i )
					partTransPtr->trans->u.frames.indices._2[i] = (unsigned short)i;
			}
		}
		pos = LoadTransFrames( XAnimTempAlloc, numTransIndices, pos, partTransPtr->trans );
	}
	return pos;
}

static int XAnimGetPartQuatType( unsigned int animPartIndex )
{
	XAnimPartQuat *quat = g_partQuatArray[animPartIndex].quat;
	if ( g_simpleQuatBits[animPartIndex >> 3] & (1 << (animPartIndex & 7)) )
	{
		if ( quat )
			return quat->size ? PART_TYPE_HALF_QUAT : PART_TYPE_HALF_QUAT_NO_SIZE;
		return PART_TYPE_NO_QUAT;
	}
	else
	{
		return quat->size ? PART_TYPE_FULL_QUAT : PART_TYPE_FULL_QUAT_NO_SIZE;
	}
}

/*
=============
XAnim_CountPartQuatFrames
=============
*/
// Dead-code reconstruction (not original source)
unsigned int XAnim_CountPartQuatFrames( const XAnimPartQuat *quat )
{
	if ( !quat )
		return 0;
	return (unsigned int)quat->size + 1;
}

/*
=============
XAnimCompareQuatParts
=============
*/
static int __cdecl XAnimCompareQuatParts( const void *part0, const void *part1 )
{
	unsigned int index[2];
	int type[2];

	index[0] = *(const unsigned short *)part0;
	index[1] = *(const unsigned short *)part1;
	for ( unsigned int i = 0; i < 2; ++i )
		type[i] = XAnimGetPartQuatType( index[i] );
	int diff = type[0] - type[1];
	if ( diff )
		return diff;
	return g_partQuatArray[index[0]].partIndex - g_partQuatArray[index[1]].partIndex;
}

static int XAnimGetPartTransType( unsigned int animPartIndex )
{
	XAnimPartTrans *trans = g_partTransArray[animPartIndex].trans;
	if ( trans )
	{
		if ( !trans->size )
			return PART_TYPE_TRANS_NO_SIZE;
		return trans->smallTrans ? PART_TYPE_SMALL_TRANS : PART_TYPE_TRANS;
	}
	return PART_TYPE_NO_TRANS;
}

/*
=============
XAnimCompareTransParts
=============
*/
static int __cdecl XAnimCompareTransParts( const void *part0, const void *part1 )
{
	unsigned int index[2];
	int type[2];

	index[0] = *(const unsigned short *)part0;
	index[1] = *(const unsigned short *)part1;
	for ( unsigned int i = 0; i < 2; ++i )
		type[i] = XAnimGetPartTransType( index[i] );
	int diff = type[0] - type[1];
	if ( diff )
		return diff;
	return g_partTransArray[index[0]].partIndex - g_partTransArray[index[1]].partIndex;
}

/*
=============
XAnimIsHighPrecisionPart
=============
*/
static int XAnimIsHighPrecisionPart( const char *name )
{
	unsigned int low = 0;
	unsigned int high = ARRAY_COUNT( g_highPrecisionParts );
	while ( low < high )
	{
		unsigned int mid = (low + high) >> 1;
		int cmp = strcmp( name, g_highPrecisionParts[mid] );
		if ( cmp < 0 )
			high = mid;
		else if ( cmp > 0 )
			low = mid + 1;
		else
			return 1;
	}
	return 0;
}

/*
=============
XAnimEmitFrameIndices
=============
*/
static void XAnimEmitFrameIndices( unsigned int tableSize, unsigned char **dataByte, short **dataShort, XAnimIndices *indices, XAnimDynamicIndices *frameIndices, bool useSmallIndices )
{
	if ( useSmallIndices )
	{
		memcpy( *dataByte, frameIndices->_1, tableSize + 1 );
		*dataByte += tableSize + 1;
	}
	else if ( tableSize < XANIM_SHORT_INDEX_TABLE_LIMIT )
	{
		memcpy( *dataShort, frameIndices->_2, 2 * (tableSize + 1) );
		*dataShort += tableSize + 1;
	}
	else
	{
		memcpy( indices->_2, frameIndices->_2, 2 * (tableSize + 1) );
		indices->_2 += tableSize + 1;
		unsigned int longTableSize = ((tableSize - 1) >> 8) + 1;
		for ( unsigned int i = 0; i < longTableSize; ++i )
			(*dataShort)[i] = frameIndices->_2[i * 256];
		(*dataShort)[longTableSize] = frameIndices->_2[tableSize];
		*dataShort += longTableSize + 1;
	}
}

/*
=============
XAnimLoadFile
=============
*/
XAnimParts *XAnimLoadFile( const char *name, void *(*Alloc)(int) )
{
	XAnimPartTransPtr transArray[DOBJ_MAX_PARTS];
	XAnimPartQuatPtr quatArray[DOBJ_MAX_PARTS];
	XAnimPartTransPtr sortedTransArray[DOBJ_MAX_PARTS];
	XAnimPartQuatPtr sortedQuatArray[DOBJ_MAX_PARTS];
	int typeCount[PART_TYPE_COUNT];
	unsigned short boneNames[DOBJ_MAX_PARTS];
	unsigned short transSortOrder[DOBJ_MAX_PARTS];
	unsigned short quatSortOrder[DOBJ_MAX_PARTS];
	char filename[MAX_QPATH];
	char simpleQuatBits[DOBJ_MAX_PARTS / 8];
	void *buf;

	if ( Com_sprintf( filename, sizeof( filename ), "xanim/%s", name ) < 0 )
	{
		Com_PrintError( CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename );
		return NULL;
	}

	int fileSize = FS_ReadFile( filename, &buf );
	if ( fileSize < 0 )
	{
		Com_PrintError( CON_CHANNEL_ANIM, "ERROR: xanim '%s' not found\n", name );
		return NULL;
	}
	if ( !fileSize )
	{
		Com_PrintError( CON_CHANNEL_ANIM, "ERROR: xanim '%s' has 0 length\n", name );
		FS_FreeFile( buf );
		return NULL;
	}

	const unsigned char *pos = (const unsigned char *)buf;
	short version = ConsumeShort( &pos );
	if ( version != XANIM_FILE_VERSION )
	{
		FS_FreeFile( buf );
		Com_PrintError( CON_CHANNEL_ANIM, "ERROR: xanim '%s' out of date (version %d, expecting %d)\n", name, version, XANIM_FILE_VERSION );
		return NULL;
	}

	int isViewmodel = I_strnicmp( name, "viewmodel_", XANIM_VIEWMODEL_PREFIX_LEN ) == 0;
	XAnimParts *parts = (XAnimParts *)Alloc( sizeof( XAnimParts ) );

	unsigned short numframes = ConsumeUShort( &pos );
	unsigned int numBones = ConsumeShort( &pos );
	parts->boneCount[PART_TYPE_ALL] = (unsigned char)numBones;

	unsigned char flags = *pos++;
	parts->bLoop = (flags & XANIM_FLAG_LOOP) != 0;
	parts->bDelta = (flags & XANIM_FLAG_DELTA) != 0;
	parts->assetType = *pos++;
	parts->framerate = (float)ConsumeShort( &pos );

	unsigned short numloopframes = parts->bLoop ? (numframes + 1) : numframes;
	bool useSmallIndices = numloopframes <= XANIM_SMALL_INDEX_LIMIT;
	parts->numframes = numloopframes - 1;
	parts->frequency = parts->numframes ? (parts->framerate / (float)parts->numframes) : 0.0f;

	if ( parts->bDelta )
	{
		parts->deltaPart = (XAnimDeltaPart *)Alloc( sizeof( XAnimDeltaPart ) );
		pos = LoadDeltaQuat( parts->deltaPart, Alloc, pos, numloopframes, useSmallIndices );
		pos = LoadDeltaTrans( name, &parts->deltaPart->trans, Alloc, pos, numloopframes, useSmallIndices );
	}

	const unsigned char *flippedBits;
	if ( numBones )
	{
		unsigned int numBytes = ((numBones - 1) >> 3) + 1;
		flippedBits = pos;
		pos += numBytes;
		memcpy( simpleQuatBits, pos, numBytes );
		pos += numBytes;
		memset( quatArray, 0, sizeof( XAnimPartQuatPtr ) * numBones );
		memset( transArray, 0, sizeof( XAnimPartTransPtr ) * numBones );
		for ( unsigned int i = 0; i < numBones; ++i )
		{
			quatArray[i].partIndex = (unsigned char)i;
			transArray[i].partIndex = (unsigned char)i;
		}
	}
	else
	{
		flippedBits = NULL;
	}

	for ( unsigned int i = 0; i < numBones; ++i )
	{
		unsigned int len = strlen( (const char *)pos ) + 1;
		boneNames[i] = (unsigned short)SL_GetStringOfSize( (const char *)pos, 0, len, XANIM_BONE_ALLOC_TYPE );
		g_highPrecisionPart[i] = isViewmodel || XAnimIsHighPrecisionPart( (const char *)pos );
		pos += len;
	}

	g_animUser = Hunk_UserCreate( XANIM_TEMP_HUNK_SIZE, "XAnimLoadFile", false, false, false, XANIM_HUNK_ALLOC_TYPE );

	for ( unsigned int i = 0; i < numBones; ++i )
	{
		bool bFlipped = (flippedBits[i >> 3] & (1 << (i & 7))) != 0;
		bool bSimpleQuat = (simpleQuatBits[i >> 3] & (1 << (i & 7))) != 0;
		pos = LoadPartQuat( pos, &quatArray[i], bFlipped, bSimpleQuat, numloopframes, useSmallIndices );
		pos = LoadPartTrans( &transArray[i], pos, numloopframes, useSmallIndices );
	}

	LoadNoteTracks( name, &pos, parts, Alloc );
	FS_FreeFile( buf );

	if ( numBones )
	{
		for ( unsigned int i = 0; i < numBones; ++i )
			quatSortOrder[i] = (unsigned short)i;

		g_partQuatArray = quatArray;
		g_partTransArray = transArray;
		g_simpleQuatBits = simpleQuatBits;
		parts->names = (unsigned short *)Alloc( sizeof( unsigned short ) * numBones );

		memset( typeCount, 0, sizeof( typeCount ) );
		qsort( quatSortOrder, numBones, sizeof( unsigned short ), XAnimCompareQuatParts );

		for ( unsigned int i = 0; i < numBones; ++i )
		{
			unsigned int idx = quatSortOrder[i];
			quatArray[idx].partIndex = (unsigned char)i;
			sortedQuatArray[i] = quatArray[idx];
			transArray[idx].partIndex = (unsigned char)i;
			parts->names[i] = boneNames[idx];
			typeCount[XAnimGetPartQuatType( idx )] = i + 1;
		}

		for ( int i = 1; i < PART_TYPE_SMALL_TRANS; ++i )
		{
			if ( typeCount[i] < typeCount[i - 1] )
				typeCount[i] = typeCount[i - 1];
		}

		parts->boneCount[PART_TYPE_NO_QUAT] = (unsigned char)typeCount[PART_TYPE_NO_QUAT];
		parts->boneCount[PART_TYPE_HALF_QUAT] = (unsigned char)(typeCount[PART_TYPE_HALF_QUAT] - typeCount[PART_TYPE_NO_QUAT]);
		parts->boneCount[PART_TYPE_FULL_QUAT] = (unsigned char)(typeCount[PART_TYPE_FULL_QUAT] - typeCount[PART_TYPE_HALF_QUAT]);
		parts->boneCount[PART_TYPE_HALF_QUAT_NO_SIZE] = (unsigned char)(typeCount[PART_TYPE_HALF_QUAT_NO_SIZE] - typeCount[PART_TYPE_FULL_QUAT]);
		parts->boneCount[PART_TYPE_FULL_QUAT_NO_SIZE] = (unsigned char)(typeCount[PART_TYPE_FULL_QUAT_NO_SIZE] - typeCount[PART_TYPE_HALF_QUAT_NO_SIZE]);

		memcpy( transSortOrder, quatSortOrder, sizeof( unsigned short ) * numBones );
		qsort( transSortOrder, numBones, sizeof( unsigned short ), XAnimCompareTransParts );

		for ( unsigned int i = 0; i < numBones; ++i )
		{
			unsigned int idx = transSortOrder[i];
			sortedTransArray[i] = transArray[idx];
			typeCount[XAnimGetPartTransType( idx )] = i + 1;
		}

		for ( int i = PART_TYPE_TRANS; i < PART_TYPE_ALL; ++i )
		{
			if ( typeCount[i] < typeCount[i - 1] )
				typeCount[i] = typeCount[i - 1];
		}

		parts->boneCount[PART_TYPE_SMALL_TRANS] = (unsigned char)typeCount[PART_TYPE_SMALL_TRANS];
		parts->boneCount[PART_TYPE_TRANS] = (unsigned char)(typeCount[PART_TYPE_TRANS] - typeCount[PART_TYPE_SMALL_TRANS]);
		parts->boneCount[PART_TYPE_TRANS_NO_SIZE] = (unsigned char)(typeCount[PART_TYPE_TRANS_NO_SIZE] - typeCount[PART_TYPE_TRANS]);
		parts->boneCount[PART_TYPE_NO_TRANS] = (unsigned char)(typeCount[PART_TYPE_NO_TRANS] - typeCount[PART_TYPE_TRANS_NO_SIZE]);

		unsigned int dataByteCount = 0;
		unsigned int dataShortCount = 0;
		unsigned int dataIntCount = 0;
		unsigned int randomDataByteCount = 0;
		unsigned int randomDataShortCount = 0;
		unsigned int indexCount = 0;

		unsigned int animPartIndex = parts->boneCount[PART_TYPE_NO_QUAT];
		unsigned int partEnd = animPartIndex + parts->boneCount[PART_TYPE_HALF_QUAT];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			unsigned int tableSize = sortedQuatArray[animPartIndex].quat->size;
			++dataShortCount;
			if ( useSmallIndices )
			{
				dataByteCount += tableSize + 1;
			}
			else if ( tableSize < XANIM_SHORT_INDEX_TABLE_LIMIT )
			{
				dataShortCount += tableSize + 1;
			}
			else
			{
				dataShortCount += ((tableSize - 1) >> 8) + 2;
				indexCount += tableSize + 1;
			}
			randomDataShortCount += 2 * (tableSize + 1);
		}

		partEnd += parts->boneCount[PART_TYPE_FULL_QUAT];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			unsigned int tableSize = sortedQuatArray[animPartIndex].quat->size;
			++dataShortCount;
			if ( useSmallIndices )
			{
				dataByteCount += tableSize + 1;
			}
			else if ( tableSize < XANIM_SHORT_INDEX_TABLE_LIMIT )
			{
				dataShortCount += tableSize + 1;
			}
			else
			{
				dataShortCount += ((tableSize - 1) >> 8) + 2;
				indexCount += tableSize + 1;
			}
			randomDataShortCount += 4 * (tableSize + 1);
		}

		animPartIndex += parts->boneCount[PART_TYPE_HALF_QUAT_NO_SIZE] + parts->boneCount[PART_TYPE_FULL_QUAT_NO_SIZE];
		dataShortCount += 2 * parts->boneCount[PART_TYPE_HALF_QUAT_NO_SIZE] + 4 * parts->boneCount[PART_TYPE_FULL_QUAT_NO_SIZE];

		animPartIndex = 0;
		partEnd = parts->boneCount[PART_TYPE_SMALL_TRANS];
		dataByteCount += parts->boneCount[PART_TYPE_SMALL_TRANS];
		dataIntCount += 6 * parts->boneCount[PART_TYPE_SMALL_TRANS];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			unsigned int tableSize = sortedTransArray[animPartIndex].trans->size;
			++dataShortCount;
			if ( useSmallIndices )
			{
				dataByteCount += tableSize + 1;
			}
			else if ( tableSize < XANIM_SHORT_INDEX_TABLE_LIMIT )
			{
				dataShortCount += tableSize + 1;
			}
			else
			{
				dataShortCount += ((tableSize - 1) >> 8) + 2;
				indexCount += tableSize + 1;
			}
			randomDataByteCount += 3 * (tableSize + 1);
		}

		partEnd += parts->boneCount[PART_TYPE_TRANS];
		dataByteCount += parts->boneCount[PART_TYPE_TRANS];
		dataIntCount += 6 * parts->boneCount[PART_TYPE_TRANS];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			unsigned int tableSize = sortedTransArray[animPartIndex].trans->size;
			++dataShortCount;
			if ( useSmallIndices )
			{
				dataByteCount += tableSize + 1;
			}
			else if ( tableSize < XANIM_SHORT_INDEX_TABLE_LIMIT )
			{
				dataShortCount += tableSize + 1;
			}
			else
			{
				dataShortCount += ((tableSize - 1) >> 8) + 2;
				indexCount += tableSize + 1;
			}
			randomDataShortCount += 3 * (tableSize + 1);
		}

		dataByteCount += parts->boneCount[PART_TYPE_TRANS_NO_SIZE];
		dataIntCount += 3 * parts->boneCount[PART_TYPE_TRANS_NO_SIZE];
		animPartIndex += parts->boneCount[PART_TYPE_TRANS_NO_SIZE];
		dataByteCount += parts->boneCount[PART_TYPE_NO_TRANS];
		animPartIndex += parts->boneCount[PART_TYPE_NO_TRANS];

		unsigned char *dataByte = dataByteCount ? (unsigned char *)Alloc( 2 * dataByteCount ) : NULL;
		parts->dataByteCount = (unsigned short)dataByteCount;
		parts->dataByte = dataByte;

		short *dataShort = dataShortCount ? (short *)Alloc( 2 * dataShortCount ) : NULL;
		parts->dataShortCount = (unsigned short)dataShortCount;
		parts->dataShort = dataShort;

		int *dataInt = dataIntCount ? (int *)Alloc( 4 * dataIntCount ) : NULL;
		parts->dataIntCount = (unsigned short)dataIntCount;
		parts->dataInt = dataInt;

		unsigned char *randomDataByte = randomDataByteCount ? (unsigned char *)Alloc( 2 * randomDataByteCount ) : NULL;
		parts->randomDataByteCount = (unsigned short)randomDataByteCount;
		parts->randomDataByte = randomDataByte;

		short *randomDataShort = randomDataShortCount ? (short *)Alloc( 2 * randomDataShortCount ) : NULL;
		parts->randomDataShortCount = randomDataShortCount;
		parts->randomDataShort = randomDataShort;

		parts->randomDataIntCount = 0;
		parts->randomDataInt = NULL;

		XAnimIndices indices;
		if ( useSmallIndices )
		{
			if ( indexCount )
				indices._1 = (unsigned char *)Alloc( indexCount );
			else
				indices._1 = NULL;
		}
		else
		{
			if ( indexCount )
				indices._2 = (unsigned short *)Alloc( 2 * indexCount );
			else
				indices._2 = NULL;
		}
		parts->indices = indices;
		parts->indexCount = indexCount;

		unsigned int tableSize;
		animPartIndex = parts->boneCount[PART_TYPE_NO_QUAT];
		partEnd = animPartIndex + parts->boneCount[PART_TYPE_HALF_QUAT];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			XAnimPartQuat *quat = sortedQuatArray[animPartIndex].quat;
			tableSize = quat->size;
			*dataShort++ = (unsigned short)tableSize;
			memcpy( randomDataShort, quat->u.frames.frames, 4 * (tableSize + 1) );
			randomDataShort += 2 * (tableSize + 1);
			XAnimEmitFrameIndices( tableSize, &dataByte, &dataShort, &indices, &quat->u.frames.indices, useSmallIndices );
		}

		partEnd += parts->boneCount[PART_TYPE_FULL_QUAT];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			XAnimPartQuat *quat = sortedQuatArray[animPartIndex].quat;
			tableSize = quat->size;
			*dataShort++ = (unsigned short)tableSize;
			memcpy( randomDataShort, quat->u.frames.frames, 8 * (tableSize + 1) );
			randomDataShort += 4 * (tableSize + 1);
			XAnimEmitFrameIndices( tableSize, &dataByte, &dataShort, &indices, &quat->u.frames.indices, useSmallIndices );
		}

		partEnd += parts->boneCount[PART_TYPE_HALF_QUAT_NO_SIZE];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			XAnimPartQuat *quat = sortedQuatArray[animPartIndex].quat;
			memcpy( dataShort, quat->u.frame0, 4 );
			dataShort += 2;
		}

		partEnd += parts->boneCount[PART_TYPE_FULL_QUAT_NO_SIZE];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			XAnimPartQuat *quat = sortedQuatArray[animPartIndex].quat;
			memcpy( dataShort, quat->u.frame0, 8 );
			dataShort += 4;
		}

		animPartIndex = 0;
		partEnd = parts->boneCount[PART_TYPE_SMALL_TRANS];
		for ( ; animPartIndex < partEnd; ++animPartIndex, dataInt += 6 )
		{
			*dataByte++ = sortedTransArray[animPartIndex].partIndex;
			XAnimPartTrans *trans = sortedTransArray[animPartIndex].trans;
			tableSize = (unsigned short)(*dataShort++ = trans->size);
			for ( int k = 0; k < 3; ++k )
				memcpy( &dataInt[k], &trans->u.frames.mins[k], 4 );
			for ( int k = 0; k < 3; ++k )
				memcpy( &dataInt[k + 3], &trans->u.frames.size[k], 4 );
			for ( unsigned int i = 0; i <= tableSize; ++i, randomDataByte += 3 )
			{
				for ( int k = 0; k < 3; ++k )
					randomDataByte[k] = trans->u.frames.frames._1[i][k];
			}
			XAnimEmitFrameIndices( tableSize, &dataByte, &dataShort, &indices, (XAnimDynamicIndices *)&trans->u.frames.indices, useSmallIndices );
		}

		partEnd += parts->boneCount[PART_TYPE_TRANS];
		for ( ; animPartIndex < partEnd; ++animPartIndex, dataInt += 6 )
		{
			*dataByte++ = sortedTransArray[animPartIndex].partIndex;
			XAnimPartTrans *trans = sortedTransArray[animPartIndex].trans;
			tableSize = (unsigned short)(*dataShort++ = trans->size);
			for ( int k = 0; k < 3; ++k )
				memcpy( &dataInt[k], &trans->u.frames.mins[k], 4 );
			for ( int k = 0; k < 3; ++k )
				memcpy( &dataInt[k + 3], &trans->u.frames.size[k], 4 );
			for ( unsigned int i = 0; i <= tableSize; ++i, randomDataShort += 3 )
			{
				for ( int k = 0; k < 3; ++k )
					randomDataShort[k] = trans->u.frames.frames._2[i][k];
			}
			XAnimEmitFrameIndices( tableSize, &dataByte, &dataShort, &indices, (XAnimDynamicIndices *)&trans->u.frames.indices, useSmallIndices );
		}

		partEnd += parts->boneCount[PART_TYPE_TRANS_NO_SIZE];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			*dataByte++ = sortedTransArray[animPartIndex].partIndex;
			XAnimPartTrans *trans = sortedTransArray[animPartIndex].trans;
			memcpy( dataInt, trans->u.frame0, 12 );
			dataInt += 3;
		}

		partEnd += parts->boneCount[PART_TYPE_NO_TRANS];
		for ( ; animPartIndex < partEnd; ++animPartIndex )
		{
			*dataByte++ = sortedTransArray[animPartIndex].partIndex;
		}
	}

	Hunk_UserDestroy( g_animUser );
	g_animUser = NULL;
	return parts;
}

/*
=============
XAnim_CountNonEmptyTransParts
=============
*/
// Dead-code reconstruction (not original source)
unsigned int XAnim_CountNonEmptyTransParts( const XAnimPartTransPtr *parts, unsigned int count )
{
	unsigned int i;
	unsigned int active;

	if ( !parts )
		return 0;
	active = 0;
	for ( i = 0; i < count; i++ )
	{
		if ( parts[i].trans && parts[i].trans->size )
			active++;
	}
	return active;
}


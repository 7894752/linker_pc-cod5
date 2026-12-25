/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef SCR_STRINGLIST_H
#define SCR_STRINGLIST_H

#include <stddef.h>
#include <ctype.h>
#include <string.h>
#include "../universal/q_shared.h"

enum
{
	MT_NODE_SIZE = 32,
	MT_SIZE = 0x200000,
	STRINGLIST_SIZE = 0x8000,
	MEMORY_NODE_BITS = 16,
	MEMORY_NODE_COUNT = 65536,
	NUM_BUCKETS = 256
};

#define MT_TYPE_EXTERNAL 6
#define MT_TYPE_MODEL_PART 10
#define MT_TYPE_MODEL_DUPLICATE_PARTS 12
#define MT_TYPE_MODEL_LIST 13
#define MT_TYPE_SCRIPT_STRING 15

struct scrMemTreePub_t
{
	char *mt_buffer;
};
extern scrMemTreePub_t scrMemTreePub;

struct MemoryNode
{
	unsigned short prev;
	unsigned short next;
	unsigned int padding[(MT_NODE_SIZE - 4) / 4];
};

struct __declspec(align(128)) scrMemTreeGlob_t
{
	MemoryNode nodes[MEMORY_NODE_COUNT];
	unsigned char leftBits[256], numBits[256], logBits[256];
	unsigned short head[17];
	int totalAlloc, totalAllocBuckets;
};

struct scrMemTreeDebugGlob_t
{
	unsigned char mt_usage[65536], mt_usage_size[65536];
};

typedef unsigned int scr_string_t;

struct RefString
{
	union
	{
		struct
		{
			unsigned int refCount : 16;
			unsigned int user : 8;
			unsigned int byteLen : 8;
		};
		volatile unsigned int data;
	};
	char str[1];
};

union HashEntryValue
{
	unsigned int prev;
	unsigned int str;
};

struct HashEntry
{
	unsigned int status_next;
	HashEntryValue u;
};

struct __declspec(align(128)) scrStringGlob_t
{
	HashEntry hashTable[STRINGLIST_SIZE];
	bool inited;
	HashEntry *nextFreeEntry;
};

const unsigned int HASH_DIRECT_LENGTH_LIMIT = 256, HASH_LONG_LENGTH_SHIFT = 2, HASH_MULTIPLIER = 31, HASH_BUCKET_COUNT = STRINGLIST_SIZE - 1;
const unsigned int REF_STRING_LENGTH_GRANULARITY = 256, REF_STRING_LENGTH_MASK = 255, REF_STRING_USER_SHIFT = 16, REF_STRING_REF_COUNT_MASK = 0xffff;
const unsigned int HASH_STAT_FREE = 0, HASH_STAT_MOVABLE = 0x10000, HASH_STAT_HEAD = 0x20000, HASH_STAT_MASK = 0x30000, HASH_NEXT_MASK = 0xffff;
const unsigned int REF_STRING_HEADER_SIZE = offsetof(RefString, str);

extern void MT_Init( void );
extern unsigned short MT_AllocIndex( int numBytes, int type );
extern void MT_FreeIndex( unsigned int nodeNum, int numBytes );

const char *SL_ConvertToString( unsigned int stringValue );
const char *SL_ConvertToStringSafe( unsigned int stringValue );
const char *SL_DebugConvertToString( unsigned int stringValue );
int SL_GetStringLen( unsigned int stringValue );
unsigned int SL_ConvertFromString( const char *str );
void SL_Init( void );
void SL_Shutdown( void );
unsigned int SL_FindString( const char *str );
unsigned int SL_FindLowercaseString( const char *str );
int SL_IsLowercaseString( unsigned int stringValue );
extern "C" void SL_AddUser( unsigned int stringValue, unsigned int user );
extern "C" unsigned int SL_GetUser( unsigned int stringValue );
extern "C" unsigned int SL_GetStringOfSize( const char *str, unsigned int user, unsigned int len, int type );
extern "C" unsigned int SL_GetString_( const char *str, unsigned int user, int type );
unsigned int SL_GetString( const char *str, unsigned int user );
unsigned int SL_GetLowercaseString_( const char *str, unsigned int user, int type );
unsigned int SL_GetLowercaseString( const char *str, unsigned int user );
extern "C" void SL_TransferRefToUser( unsigned int stringValue, unsigned int user );
void SL_AddRefToString( unsigned int stringValue );
void SL_RemoveRefToStringOfSize( unsigned int stringValue, unsigned int len );
void SL_RemoveRefToString( unsigned int stringValue );
unsigned int SL_GetStringForFloat( float f );
unsigned int SL_GetStringForInt( int i );
unsigned int SL_GetStringForVector( const float *v );
void SL_ShutdownSystem( unsigned int user );
extern "C" unsigned int SL_ConvertToLowercase( unsigned int stringValue, unsigned int user, int type );
void SL_TransferSystem( unsigned int from, unsigned int to );

#endif

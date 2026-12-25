/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DB_STREAM_H
#define DB_STREAM_H

#include "db_file.h"

struct StreamDelayInfo
{
	const void *ptr;
	int size;
};

struct StreamPosInfo
{
	unsigned char *pos;
	unsigned int index;
};

extern XBlock *g_streamBlocks;
extern unsigned int g_streamDelayIndex;
extern int g_streamTempSize;
extern unsigned char *g_streamPosArray[MAX_XFILE_COUNT];
extern unsigned int g_streamPosIndex;
extern StreamDelayInfo g_streamDelayArray[4096];

void DB_InitStreams( XBlock *blocks );
void DB_PushStreamPos( unsigned int index );
void DB_PopStreamPos();
unsigned char *DB_GetStreamPos();
unsigned char *DB_AllocStreamPos( int alignment );
void DB_IncStreamPos( int size );
const void **DB_InsertPointer();

void DB_CommitStreamPage( void *pos );

#endif

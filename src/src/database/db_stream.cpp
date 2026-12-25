/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "db_stream.h"

static unsigned int g_streamPosStackIndex = 0;
int marker_db_stream = 0;
unsigned int g_streamDelayIndex = 0;
XBlock *g_streamBlocks = NULL;
static unsigned char *g_streamPos = NULL;
int g_streamTempSize = 0;
unsigned char *g_streamPosArray[MAX_XFILE_COUNT] = { 0 };
unsigned int g_streamPosIndex = 0;
StreamDelayInfo g_streamDelayArray[4096] = { 0 };
static StreamPosInfo g_streamPosStack[64] = { 0 };

void DB_InitStreams( XBlock *blocks )
{
	int i;

	g_streamBlocks = blocks;
	g_streamPos = blocks[0].data;
	g_streamPosIndex = 0;
	g_streamDelayIndex = 0;
	g_streamPosArray[0] = NULL;
	g_streamTempSize = 0;
	g_streamPosStackIndex = 0;
	for ( i = 1; i < MAX_XFILE_COUNT; ++i )
		g_streamPosArray[i] = blocks[i].data;
}

// Dead-code reconstruction (not original source)
unsigned int DB_StreamBlockTotalSize( const XBlock *blocks, unsigned int blockCount )
{
	unsigned int total = 0;
	unsigned int i;
	if ( !blocks )
		return 0;
	for ( i = 0; i < blockCount; ++i )
		total += blocks[i].size;
	return total;
}

static void DB_SetStreamIndex( unsigned int index )
{
	if ( index != g_streamPosIndex )
	{
		g_streamPosArray[g_streamPosIndex] = g_streamPos;
		g_streamPosIndex = index;
		g_streamPos = g_streamPosArray[index];
		g_streamPosArray[index] = NULL;
	}
}

void DB_PushStreamPos( unsigned int index )
{
	assert( index < ARRAY_COUNT( g_streamPosArray ) );
	assert( g_streamPosIndex < ARRAY_COUNT( g_streamPosArray ) );
	assert( g_streamPosStackIndex < ARRAY_COUNT( g_streamPosStack ) );

	g_streamPosStack[g_streamPosStackIndex].index = g_streamPosIndex;
	++g_streamPosStackIndex;
	DB_SetStreamIndex( index );
	g_streamPosStack[g_streamPosStackIndex - 1].pos = g_streamPos;
}

void DB_PopStreamPos()
{
	assertWithInt( g_streamPosStackIndex > 0, g_streamPosStackIndex );
	--g_streamPosStackIndex;
	if ( g_streamPosIndex == XFILE_BLOCK_TEMP )
	{
		int size = g_streamPos - g_streamBlocks[XFILE_BLOCK_TEMP].data;
		if ( g_streamTempSize < size )
			g_streamTempSize = size;
		g_streamPos = g_streamPosStack[g_streamPosStackIndex].pos;
	}
	DB_SetStreamIndex( g_streamPosStack[g_streamPosStackIndex].index );
}

unsigned char *DB_GetStreamPos()
{
	return g_streamPos;
}

unsigned char *DB_AllocStreamPos( int alignment )
{
	g_streamPos = (unsigned char *)(((int)g_streamPos + alignment) & ~alignment);
	return g_streamPos;
}

void DB_IncStreamPos( int size )
{
	assert( g_streamPos );
	g_streamPos += size;
}

const void **DB_InsertPointer()
{
	const void **pos;

	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	pos = (const void **)DB_AllocStreamPos( 3 );
	DB_CommitStreamPage( pos );
	DB_IncStreamPos( sizeof( void * ) );
	DB_PopStreamPos();
	return pos;
}

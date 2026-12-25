/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/com_memory.h"
#include "l_memory.h"

#define MEM_ID 0x12345678

int allocatedmemory;
int numblocks;
int totalmemorysize;
int marker_l_memory;

void *GetMemory( unsigned long size )
{
	int *ptr;

	ptr = (int *)Z_MallocInternal( size + sizeof( int ) );
	if ( !ptr )
		return NULL;
	*ptr = MEM_ID;
	return (void *)( ptr + 1 );
}

void *GetClearedMemory( unsigned long size )
{
	void *ptr;

	ptr = GetMemory( size );
	memset( ptr, 0, size );
	return ptr;
}

void FreeMemory( void *ptr )
{
	int *memid;

	memid = (int *)ptr - 1;
	if ( *memid == MEM_ID )
		Z_FreeInternal( memid );
}

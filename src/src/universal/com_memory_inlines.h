/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#ifndef COM_MEMORY_INLINES_H
#define COM_MEMORY_INLINES_H

#include <windows.h>
#include "com_memory.h"

inline void *Z_Malloc( int size )
{
	return Z_MallocInternal( size );
}

inline void Z_Free( void *ptr )
{
	Z_FreeInternal( ptr );
}
extern void Z_Free( void *ptr );

#endif

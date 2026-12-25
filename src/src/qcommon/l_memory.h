/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef L_MEMORY_H
#define L_MEMORY_H

void *GetMemory( unsigned long size );
void *GetClearedMemory( unsigned long size );
void FreeMemory( void *ptr );

#endif

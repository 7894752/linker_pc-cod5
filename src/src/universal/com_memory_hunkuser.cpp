/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "com_memory.h"

int marker_com_memory_hunkuser = 0;
static HunkUser *g_hunkUser = 0;

/*
=============
Com_SetHunkUser
=============
*/
void Com_SetHunkUser( HunkUser *user )
{
	g_hunkUser = user;
}

/*
=============
Com_HunkUserAlloc
=============
*/
void *Com_HunkUserAlloc( int size )
{
	return Hunk_UserAlloc( g_hunkUser, size, 1 );
}

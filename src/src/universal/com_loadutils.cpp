/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include "q_shared.h"

extern "C" {
int FS_ReadFile( const char *qpath, void **buffer );
void FS_FreeFile( void *buffer );
}

const char *Com_LoadRawTextFile( const char *fullpath )
{
	const char *filebuf;

	if ( FS_ReadFile( fullpath, (void **)&filebuf ) < 0 )
		return NULL;
	return filebuf;
}

void Com_UnloadRawTextFile( const char *filebuf )
{
	FS_FreeFile( (void *)filebuf );
}

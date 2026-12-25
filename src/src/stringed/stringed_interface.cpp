/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "stringed_interface.h"

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );

unsigned char *SE_LoadFileData( const char *psFileName )
{
	void *pvLoadedData;
	int iLen;

	iLen = FS_ReadFile( psFileName, &pvLoadedData );
	if ( iLen > 0 )
		return (unsigned char *)pvLoadedData;

	return NULL;
}

void SE_FreeFileDataAfterLoad( unsigned char *psLoadedFile )
{
	assert( psLoadedFile );
	FS_FreeFile( psLoadedFile );
}

int giFilesFound;

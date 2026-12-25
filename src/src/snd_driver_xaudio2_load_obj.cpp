/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "universal/q_shared.h"
#include "universal/assertive.h"
#include "universal/com_memory.h"

extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );

#include "universal/com_sndalias_types.h"

#define SND_DRIVER_MAX_OSPATH 256

/*
=============
SND_LoadSoundFile
=============
*/
LoadedSound *SND_LoadSoundFile( const char *name )
{
	char fullpath[SND_DRIVER_MAX_OSPATH];
	void *buffer;
	int size;
	LoadedSound *loadSnd;

	assert( name );

	Com_sprintf( fullpath, sizeof( fullpath ), "sound/%s", name );
	size = FS_ReadFile( fullpath, &buffer );
	if ( size < 0 )
	{
		Com_PrintError( CON_CHANNEL_ERROR, "ERROR: Sound file '%s' not found\n", fullpath );
		return NULL;
	}

	{
		const void *src = buffer;
		loadSnd = (LoadedSound *)Hunk_AllocInternal( sizeof( LoadedSound ) );
		memset( &loadSnd->sound, 0, sizeof( loadSnd->sound ) );
		loadSnd->name = name;
		loadSnd->sound.size = size;
		loadSnd->sound.data = (unsigned char *)Hunk_AllocInternal( size );
		memcpy( loadSnd->sound.data, src, size );
	}
	FS_FreeFile( buffer );
	return loadSnd;
}

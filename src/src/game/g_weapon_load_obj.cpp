/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/q_parse.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../bgame/bg_weapons.h"
#include "../bgame/bg_weapon_states.h"

#include "../universal/file_system.h"

int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
int FS_Read( void *buffer, int len, int f );
void FS_FCloseFile( int h );

#define G_MAX_ACCURACY_GRAPH_KNOTS 16
#define G_MAX_ACCURACY_GRAPH_FILE_SIZE 8192

static const char *g_accuracyGraphDirName[2] =
{
	"aivsai",
	"aivsplayer"
};

/*
=============
G_ParseAIWeaponAccurayGraphFile
=============
*/
static bool G_ParseAIWeaponAccurayGraphFile( const char *buffer, const char *fileName, vec2_t *knots, int *knotCount )
{
	const char *token;
	int count;

	assert( buffer );
	assert( fileName );
	assert( knots );
	assert( knotCount );

	Com_BeginParseSession( fileName );
	token = Com_Parse( &buffer );
	*knotCount = atoi( token );
	count = 0;

	while ( 1 )
	{
		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;

		knots[count][0] = (float)atof( token );

		token = Com_Parse( &buffer );
		if ( !token[0] || token[0] == '}' )
			break;

		knots[count][1] = (float)atof( token );
		++count;

		if ( count >= G_MAX_ACCURACY_GRAPH_KNOTS )
		{
			Com_PrintWarning( CON_CHANNEL_SERVER, "WARNING: \"%s\" has too many graph knots\n", fileName );
			Com_EndParseSession();
			return false;
		}
	}

	Com_EndParseSession();

	if ( count != *knotCount )
	{
		Com_PrintError( CON_CHANNEL_SERVER, "ERROR: \"%s\" Error in parsing an ai weapon accuracy file\n", fileName );
		return false;
	}

	if ( knots[count - 1][0] != 1.0f )
	{
		Com_PrintError( CON_CHANNEL_SERVER, "ERROR: \"%s\" Range must be 0.0 to 1.0\n", fileName );
		return false;
	}

	return true;
}

/*
=============
G_GetAccuracyGraphDirName
=============
*/
// Dead-code reconstruction (not original source)
const char *G_GetAccuracyGraphDirName( bool vsPlayer, int *outNameLen )
{
	const char *dirName;
	int len;

	dirName = vsPlayer ? g_accuracyGraphDirName[1] : g_accuracyGraphDirName[0];
	len = 0;
	if ( dirName )
	{
		while ( dirName[len] )
			len++;
	}
	if ( outNameLen )
		*outNameLen = len;
	return dirName;
}

/*
=============
G_ParseWeaponAccurayGraphInternal
=============
*/
static bool G_ParseWeaponAccurayGraphInternal( WeaponDef *weaponDef, const char *dirName, const char *graphName, vec2_t *knots, int *knotCount )
{
	char fileName[MAX_QPATH];
	char buffer[G_MAX_ACCURACY_GRAPH_FILE_SIZE];
	int fileHandle;
	int fileSize;
	int headerLen;
	int parsedKnotCount;
	const char *header = "WEAPONACCUFILE";

	headerLen = strlen( header );

	assert( weaponDef );
	assert( graphName );
	assert( knots );
	assert( knotCount );
	assert( dirName );

	if ( ( weaponDef->weapType == WEAPTYPE_BULLET || weaponDef->weapType == WEAPTYPE_PROJECTILE || weaponDef->weapType == WEAPTYPE_GAS ) && graphName[0] )
	{
		sprintf( fileName, "accuracy/%s/%s", dirName, graphName );
		fileSize = FS_FOpenFileByMode( fileName, &fileHandle, FS_READ );
		if ( fileSize < 0 )
		{
			Com_PrintWarning( CON_CHANNEL_SERVER, "WARNING: Could not load ai weapon accuracy file '%s'\n", fileName );
			return false;
		}

		FS_Read( buffer, headerLen, fileHandle );
		buffer[headerLen] = '\0';
		if ( strncmp( buffer, header, headerLen ) )
		{
			Com_PrintWarning( CON_CHANNEL_SERVER, "WARNING: \"%s\" does not appear to be an ai weapon accuracy file\n", fileName );
			FS_FCloseFile( fileHandle );
			return false;
		}

		fileSize -= headerLen;
		if ( fileSize >= (int)sizeof( buffer ) )
		{
			Com_PrintWarning( CON_CHANNEL_SERVER, "WARNING: \"%s\" Is too long of an ai weapon accuracy file to parse\n", fileName );
			FS_FCloseFile( fileHandle );
			return false;
		}

		memset( buffer, 0, sizeof( buffer ) );
		FS_Read( buffer, fileSize, fileHandle );
		buffer[fileSize] = '\0';
		FS_FCloseFile( fileHandle );

		parsedKnotCount = 0;
		if ( !G_ParseAIWeaponAccurayGraphFile( buffer, fileName, knots, &parsedKnotCount ) )
			return false;

		*knotCount = parsedKnotCount;
	}

	return true;
}

/*
=============
G_ParseWeaponAccurayGraphs
=============
*/
bool G_ParseWeaponAccurayGraphs( WeaponDef *weaponDef )
{
	int graphIndex;
	vec2_t knots[G_MAX_ACCURACY_GRAPH_KNOTS];
	int knotCount;

	for ( graphIndex = 0; graphIndex < (int)ARRAY_COUNT( g_accuracyGraphDirName ); ++graphIndex )
	{
		memset( knots, 0, sizeof( knots ) );
		knotCount = 0;
		if ( !G_ParseWeaponAccurayGraphInternal( weaponDef, g_accuracyGraphDirName[graphIndex], weaponDef->accuracyGraphName[graphIndex], knots, &knotCount ) )
			return false;

		if ( knotCount > 0 )
		{
			weaponDef->accuracyGraphKnots[graphIndex] = (vec2_t *)Hunk_AllocLowAlignInternal( knotCount * sizeof( vec2_t ), 4 );
			weaponDef->originalAccuracyGraphKnots[graphIndex] = weaponDef->accuracyGraphKnots[graphIndex];
			memcpy( weaponDef->accuracyGraphKnots[graphIndex], knots, knotCount * sizeof( vec2_t ) );
			weaponDef->accuracyGraphKnotCount[graphIndex] = knotCount;
			weaponDef->originalAccuracyGraphKnotCount[graphIndex] = knotCount;
		}
	}

	return true;
}

int marker_g_weapon_load_obj;

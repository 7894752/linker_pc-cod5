/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <intrin.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <set>
#include "q_shared.h"
#include "assertive.h"
#include "com_math.h"
#include "com_memory.h"
#include "com_files.h"
#include "q_parse.h"
#include "com_sndalias_load_obj.h"

extern void *Hunk_AllocateTempMemoryInternal( int size );
extern const char *Com_GetFilenameSubString( const char *pathname );
extern void Com_StripExtension( const char *in, char *out );
extern const char **FS_ListFiles( const char *path, const char *extension, FsListBehavior_e behavior, int *numfiles, int allocTrackType );

extern void *Com_TempAllocSoundAliasMemory( int size, const char *name );
extern LoadedSound *Com_LoadSoundFile( const char *filename );
extern bool Com_AddSoundAliasList( const char *name, snd_alias_list_t *list );
#define SA_ALLOC_TYPE_SOUND 16

#define SA_FLAG_LOOPING 0x01
#define SA_FLAG_MASTER 0x02
#define SA_FLAG_SLAVE 0x04
#define SA_FLAG_FULLDRYLEVEL 0x08
#define SA_FLAG_NOWETLEVEL 0x10
#define SA_FLAG_RANDOMLOOPING 0x20
#define SA_FLAG_SPATIALIZED 0x40
#define SA_FLAG_REALDELAY 0x80
#define SA_FLAG_DISTANCELPF 0x100
#define SA_FLAG_MATURE_ADULT 0x200
#define SA_FLAG_MATURE_TEEN 0x400
#define SA_FLAG_MATURE_MASK 0x600
#define SA_FLAG_DOPPLER 0x800
#define SA_FLAG_ISBIG 0x1000
#define SA_FLAG_TYPE_SHIFT 13
#define SA_FLAG_TYPE_MASK 0xFFFF9FFF
#define SA_FLAG_PRIORITY_SHIFT 15
#define SA_FLAG_PRIORITY_MASK 0xFFC07FFF
#define SA_FLAG_BUS_SHIFT 22
#define SA_FLAG_BUS_MASK 0xF03FFFFF
#define SA_FLAG_MOVETYPE_SHIFT 28
#define SA_FLAG_MOVETYPE_MASK 0x8FFFFFFF

extern void *Com_SoundAliasAlloc( int size, const char *name, int type );
extern void Com_ReserveSoundAliasHash( int aliasCount );
extern void SND_LoadDriverGlobals( SndDriverGlobals *globals );
extern unsigned int SND_HashName( const char *name );

typedef const char *XString;
extern XString **varXStringPtr;
extern XString **outXStringPtr;
extern void Save_XStringPtr( bool atStreamStart );
extern void Mark_XStringPtr( bool atStreamStart );
extern XString *DB_AddXString( const char *var );

extern bool g_useNullSound;

const char *g_platformNames[4] =
{
	"ps3",
	"xbox",
	"wii",
	"pc"
};

extern const char *g_spkrMapChannelNames[9];

struct snd_alias_build_s
{
	char szSourceFile[64];
	char aliasName[64];
	char secondaryAliasName[64];
	char chainAliasName[64];
	const char *subtitle;
	int iSequence;
	char soundFile[64];
	SoundFile *permSoundFile;
	float fVolMin;
	float fVolMax;
	float fPitchMin;
	float fPitchMax;
	float fDistMin;
	float fDistMax;
	float fDistReverbMax;
	int iBus;
	int iPriority;
	snd_alias_type_t eType;
	int volumeFalloffCurve;
	int volumeMinFalloffCurve;
	int reverbFalloffCurve;
	int reverbMinFalloffCurve;
	float envelopMin;
	float envelopMax;
	float envelopPercentage;
	int speakerMap;
	float fSlavePercentage;
	float fProbability;
	float fLfePercentage;
	float fCenterPercentage;
	int startDelay;
	bool bLooping;
	bool bMaster;
	bool bSlave;
	bool bFullDryLevel;
	bool bNoWetLevel;
	bool bRandomLooping;
	bool bSpatialized;
	bool bRealDelay;
	bool bDistanceLpf;
	int mature;
	bool bDoppler;
	bool bIsBig;
	float minPriority;
	float maxPriority;
	float minPriorityThreshold;
	float maxPriorityThreshold;
	float coneInnerAngle;
	float coneOuterAngle;
	float coneOuterLevel;
	float cylInnerRadius;
	float cylOuterRadius;
	float cylOuterLevel;
	float reverbSend;
	int limitCount;
	int limitType;
	int entityLimitCount;
	int entityLimitType;
	float teamVolMod;
	float teamPitchMod;
	int randomizeType;
	float occlusionLevel;
	float occlusionWetDry;
	float moveTime;
	int moveType;
	bool bError;
	bool bKeep;
	bool bVariant;
	snd_alias_build_s *pSameSoundFile;
	snd_alias_build_s *pNext;
};

const char *g_pszSndAliasKeyNames[SA_NUMFIELDS] =
{
	NULL,
	"name",
	"sequence",
	"file",
	"subtitle",
	"vol_min",
	"vol_max",
	"pitch_min",
	"pitch_max",
	"dist_min",
	"dist_max",
	"dist_reverb_max",
	"bus",
	"priority",
	"spatialized",
	"type",
	"loop",
	"probability",
	"loadspec",
	"masterslave",
	"secondaryaliasname",
	"chainaliasname",
	"volumefalloffcurve",
	"reverb_falloff_curve",
	"volume_min_falloff_curve",
	"reverb_min_falloff_curve",
	"startdelay",
	"speakermap",
	"reverb",
	"lfe percentage",
	"center percentage",
	"envelop_min",
	"envelop_max",
	"envelop percentage",
	"real_delay",
	"distance_lpf",
	"mature",
	"stay_occluded",
	"min_priority",
	"max_priority",
	"min_priority_threshold",
	"max_priority_threshold",
	"compression",
	"platform",
	"cone_inner_angle",
	"cone_outer_angle",
	"cone_outer_level",
	"cyl_inner_radius",
	"cyl_outer_radius",
	"cyl_outer_level",
	"reverb_send",
	"limit_count",
	"limit_type",
	"entity_limit_count",
	"entity_limit_type",
	"team_vol_mod",
	"team_pitch_mod",
	"randomize_type",
	"occlusion_level",
	"occlusion_wet_dry",
	"move_type",
	"move_time",
	"doppler",
	"isbig"
};

const char *g_spkrMapChannelNames[9] =
{
	"MONOSOURCE",
	"LEFTSOURCE",
	"RIGHTSOURCE",
	"LEFTSPEAKER",
	"RIGHTSPEAKER",
	"CENTERSPEAKER",
	"LFESPEAKER",
	"LEFTSURROUNDSPEAKER",
	"RIGHTSURROUNDSPEAKER"
};

int g_spkrMapChannelIndices[9] =
{
	0, 0, 1,
	0, 1, 2, 3, 4, 5
};

struct SoundAliasGlobals
{
	snd_alias_build_s *buildList;
	int buildCount;
	SndDriverGlobals *globals;
};

static SoundAliasGlobals g_sa = { 0 };
const char *g_spkrMapParseBuffer = NULL;
static const char *g_platform = g_platformNames[3];

bool Com_StartsWithCaseInsensitive( const char *str, const char *prefix )
{
	while ( *str && *prefix )
	{
		if ( tolower( *str ) != tolower( *prefix ) )
			return false;
		str++;
		prefix++;
	}
	if ( *prefix )
		return false;
	return true;
}

bool Com_SoundAliasPlatform( const char *platform, const char *csvPlatform, const char *sourceFile, const char *aliasName )
{
	char buf[64];
	char *p;
	char *tokens[4];
	unsigned int i;
	bool included;
	bool excluded;
	bool hasExclude;

	p = buf;
	if ( !strlen( csvPlatform ) )
		return true;

	strncpy( buf, csvPlatform, sizeof( buf ) );
	for ( i = 0; i < sizeof( buf ) && buf[i]; i++ )
		buf[i] = (char)tolower( buf[i] );

	for ( i = 0; i < 4; i++ )
		tokens[i] = NULL;

	for ( i = 0; i < 4 && *p; i++ )
	{
		while ( isspace( *p ) )
			p++;
		tokens[i] = p;
		while ( *p && !isspace( *p ) )
			p++;
		if ( *p )
		{
			*p = '\0';
			p++;
		}
	}

	excluded = false;
	included = false;
	hasExclude = false;
	for ( i = 0; i < 4 && tokens[i]; i++ )
	{
		if ( tokens[i][0] == '!' )
		{
			hasExclude = true;
			excluded = excluded || !_stricmp( tokens[i] + 1, platform );
		}
		else
		{
			included = included || !_stricmp( tokens[i], platform );
		}
	}

	if ( excluded )
	{
		if ( included )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: file %s alias %s has a platform both excluded and included\n" );
		return false;
	}

	if ( included )
		return true;
	return hasExclude;
}

typedef bool ( *SoundAliasVariantCallback )( const char *soundFile, int sequence, snd_alias_build_s *alias, const char *sourceFile, const char *aliasName );

/*
=============
Com_CountExistingSoundFiles
=============
*/
// Dead-code reconstruction (not original source)
int Com_CountExistingSoundFiles( const SndAliasFileList *fileList )
{
	int i;
	int found;

	if ( !fileList || fileList->count <= 0 )
		return 0;
	found = 0;
	for ( i = 0; i < fileList->count; i++ )
	{
		if ( fileList->files[i].exists )
			found++;
	}
	return found;
}

void Com_ExpandSoundAliasVariants( const char *filePrefix, snd_alias_build_s *alias, SoundAliasVariantCallback callback, const char *sourceFile, const char *aliasName )
{
	char relDir[64];
	char searchDir[64];
	char fullRelPath[256];
	const char *basePrefix;
	const char **fileList;
	int fileCount;
	int addedCount;
	int i;

	I_strncpyz( relDir, filePrefix, sizeof( relDir ) );
	I_strncpyz( searchDir, "sound/", sizeof( searchDir ) );
	I_strncat( searchDir, sizeof( searchDir ), filePrefix );
	basePrefix = Com_GetFilenameSubString( searchDir );
	fileList = FS_ListFiles( searchDir, NULL, FS_LIST_PURE_ONLY, &fileCount, 10 );

	addedCount = 0;
	for ( i = 0; i < fileCount; i++ )
	{
		const char *candidateName;

		I_strncpyz( fullRelPath, relDir, sizeof( fullRelPath ) );
		I_strncat( fullRelPath, sizeof( fullRelPath ), "/" );
		I_strncat( fullRelPath, sizeof( fullRelPath ), fileList[i] );
		Com_StripExtension( fullRelPath, fullRelPath );
		candidateName = Com_GetFilenameSubString( fullRelPath );
		if ( strlen( candidateName ) == strlen( basePrefix ) + 3 && Com_StartsWithCaseInsensitive( candidateName, basePrefix ) )
		{
			I_strncat( fullRelPath, sizeof( fullRelPath ), ".wav" );
			if ( callback( fullRelPath, i, alias, sourceFile, aliasName ) )
				addedCount++;
		}
	}

	if ( !addedCount )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: alias %s in %s had zero variants\n", aliasName, sourceFile );

	if ( fileCount )
		FS_FreeFileList( fileList, 10 );
}

int Com_SoundAliasBusForName( const char *name, const char *sourceFile, snd_alias_build_s *alias )
{
	int i;

	for ( i = 0; i < MAX_SND_BUSES; i++ )
	{
		if ( g_sa.globals->groups[i].name[0] && !I_stricmp( name, g_sa.globals->groups[i].name ) )
			return i;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound file %s alias %s: Unknown bus '%s'\n", sourceFile, alias->aliasName, name );
	return -1;
}

int Com_SoundAliasCurveForName( const char *name, const char *sourceFile )
{
	int i;

	if ( !name[0] )
		return -1;

	for ( i = 0; i < MAX_SND_CURVES; i++ )
	{
		if ( g_sa.globals->curves[i].name[0] && !I_stricmp( name, g_sa.globals->curves[i].name ) )
			return i;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown curve '%s'\n", sourceFile, name );
	return -1;
}

int Com_SoundAliasSpeakerMapForName( const char *name, const char *sourceFile )
{
	int i;

	if ( !name[0] )
		name = "default";

	for ( i = 0; i < MAX_SND_SPEAKERMAPS; i++ )
	{
		if ( g_sa.globals->speakerMaps[i].name[0] && !I_stricmp( name, g_sa.globals->speakerMaps[i].name ) )
			return i;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown speakermap '%s'\n", sourceFile, name );
	return 0;
}

/*
=============
Com_LoadSoundAliasDefaults
=============
*/
static void Com_LoadSoundAliasDefaults( snd_alias_build_s *alias, const char *sourceFile, const char *loadSpec )
{
	strcpy( alias->szSourceFile, sourceFile );
	alias->aliasName[0] = '\0';
	alias->secondaryAliasName[0] = '\0';
	alias->chainAliasName[0] = '\0';
	alias->iSequence = 0;
	alias->soundFile[0] = '\0';
	alias->subtitle = NULL;
	alias->fVolMin = 1.0f;
	alias->fVolMax = 1.0f;
	alias->fPitchMin = 1.0f;
	alias->fPitchMax = 1.0f;
	alias->fDistMin = 120.0f;
	alias->fDistMax = 0.0f;
	alias->fDistReverbMax = 0.0f;
	alias->iBus = 0;
	alias->iPriority = 0;
	alias->eType = SAT_LOADED;
	alias->fProbability = 1.0f;
	alias->fLfePercentage = 0.0f;
	alias->fCenterPercentage = 0.0f;
	alias->bLooping = false;
	alias->bRandomLooping = false;
	alias->bSpatialized = true;
	alias->bError = false;
	alias->bKeep = true;
	alias->bVariant = false;
	alias->fSlavePercentage = 1.0f;
	alias->bMaster = false;
	alias->bSlave = false;
	alias->bFullDryLevel = false;
	alias->bNoWetLevel = false;
	alias->bRealDelay = false;
	alias->bDistanceLpf = true;
	alias->mature = 0;
	alias->bDoppler = false;
	alias->bIsBig = false;
	alias->startDelay = 0;
	alias->volumeFalloffCurve = Com_SoundAliasCurveForName( "default", "code" );
	alias->reverbFalloffCurve = Com_SoundAliasCurveForName( "default", "code" );
	alias->volumeMinFalloffCurve = Com_SoundAliasCurveForName( "defaultmin", "code" );
	alias->reverbMinFalloffCurve = Com_SoundAliasCurveForName( "defaultmin", "code" );
	alias->speakerMap = Com_SoundAliasSpeakerMapForName( "default", "code" );
	alias->envelopMin = 0.0f;
	alias->envelopMax = 0.0f;
	alias->envelopPercentage = 0.0f;
	alias->pNext = NULL;
	alias->minPriority = 0.0f;
	alias->maxPriority = 0.0f;
	alias->minPriorityThreshold = 0.0f;
	alias->maxPriorityThreshold = 0.0f;
	alias->coneInnerAngle = 0.0f;
	alias->coneOuterAngle = 0.0f;
	alias->coneOuterLevel = 1.0f;
	alias->cylInnerRadius = 0.0f;
	alias->cylOuterRadius = 0.0f;
	alias->cylOuterLevel = 1.0f;
	alias->reverbSend = 0.5f;
	alias->limitCount = 0;
	alias->limitType = 0;
	alias->entityLimitCount = 0;
	alias->entityLimitType = 0;
	alias->teamVolMod = 1.0f;
	alias->teamPitchMod = 1.0f;
	alias->randomizeType = 0;
	alias->occlusionLevel = 0.5f;
	alias->occlusionWetDry = 0.5f;
	alias->moveTime = 0.0f;
	alias->moveType = 0;
}

static int Com_IsValidAliasName( const char *pszName )
{
	char c;
	const char *p;

	c = *pszName;
	if ( c < ' ' || ( !isalnum( c ) && *pszName != '_' ) )
		return 0;

	for ( p = pszName + 1; ( c = *p ) != '\0'; p++ )
	{
		if ( c < ' ' || ( !isalnum( c ) && *p != '_' ) )
			return 0;
	}

	return 1;
}

static void Com_SoundAliasSpatialized( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	if ( !I_stricmp( token, "2d" ) || !I_stricmp( token, "nonspatialized" ) )
	{
		alias->bSpatialized = false;
	}
	else if ( !I_stricmp( token, "3d" ) || !I_stricmp( token, "spatialized" ) )
	{
		alias->bSpatialized = true;
	}
	else
	{
		Com_PrintError(
			CON_CHANNEL_SOUND,
			"ERROR: Sound alias file %s: Unknown sound spatialized type '%s'; valid values are either blank, '3d', or 'spatialized' for true, or either '2d' or 'nonspatialized' for false.\n",
			sourceFile,
			token );
		alias->bError = true;
	}
}

/*
=============
Com_CountPendingSoundAliases
=============
*/
// Dead-code reconstruction (not original source)
int Com_CountPendingSoundAliases( snd_alias_type_t filterType, const char **outKeyName )
{
	snd_alias_build_s *cur;
	int count;

	if ( outKeyName )
		*outKeyName = g_pszSndAliasKeyNames[SA_FILE];
	if ( g_sa.buildCount <= 0 || !g_platformNames[3] )
		return 0;
	count = 0;
	for ( cur = g_sa.buildList; cur; cur = cur->pNext )
	{
		if ( !cur->bError && cur->eType == filterType )
			count++;
	}
	return count;
}

int Com_SoundAliasEnumForName( const char *token, const char *fieldName, const char **names, snd_alias_build_s *alias, const char *sourceFile )
{
	int i;

	for ( i = 0; names[i]; i++ )
	{
		if ( !I_stricmp( names[i], token ) )
			return i;
	}

	Com_PrintError(
		CON_CHANNEL_SOUND,
		"ERROR: Sound alias %s file %s: Unknown %s '%s'; should be ",
		alias->aliasName ? alias->aliasName : "unknown",
		sourceFile,
		fieldName,
		token );
	for ( i = 0; names[i]; i++ )
		Com_PrintError( CON_CHANNEL_SOUND, "%s%s", i ? "," : "", names[i] );
	Com_PrintError( CON_CHANNEL_SOUND, "\n" );
	alias->bError = true;
	return 0;
}

int Com_SoundAliasBitfieldForName( const char *token, const char *fieldName, const char **names, snd_alias_build_s *alias, const char *sourceFile )
{
	char subToken[64];
	const char *p;
	char c;
	unsigned int i;
	int mask;
	int bit;

	mask = 0;
	p = token;
	while ( ( c = *p ) != '\0' )
	{
		while ( c && isspace( c ) )
			c = *++p;
		for ( i = 0; i < sizeof( subToken ); i++ )
		{
			if ( !*p || isspace( *p ) )
				break;
			subToken[i] = *p++;
		}
		subToken[i] = '\0';
		if ( subToken[0] )
		{
			bit = Com_SoundAliasEnumForName( subToken, fieldName, names, alias, sourceFile );
			if ( bit >= 0 )
				mask |= ( 1 << bit );
		}
	}
	return mask;
}

int Com_SoundAliasLimitType( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	static const char *g_limitTypeNames[] =
	{
		"none",
		"oldest",
		"reject",
		"priority",
		NULL
	};
	return Com_SoundAliasEnumForName( token, "limit_type", g_limitTypeNames, alias, sourceFile );
}

int Com_SoundAliasRandomizeType( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	static const char *g_randomizeTypeNames[] =
	{
		"volume",
		"pitch",
		"variant",
		NULL
	};
	return Com_SoundAliasBitfieldForName( token, "randomize_type", g_randomizeTypeNames, alias, sourceFile );
}

int Com_SoundAliasMoveType( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	static const char *g_moveTypeNames[] =
	{
		"none",
		"left_player",
		"right_player",
		"left_shot",
		"right_shot",
		NULL
	};
	return Com_SoundAliasEnumForName( token, "move_type", g_moveTypeNames, alias, sourceFile );
}

int Com_SoundAliasMature( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	static const char *g_matureNames[] =
	{
		"both",
		"yes",
		"no",
		NULL
	};
	return Com_SoundAliasEnumForName( token, "mature", g_matureNames, alias, sourceFile );
}

static void Com_SoundAliasTypeForName( const char *name, snd_alias_build_s *alias, const char *sourceFile )
{
	if ( !I_stricmp( name, "streamed" ) )
	{
		alias->eType = SAT_STREAMED;
	}
	else if ( !I_stricmp( name, "loaded" ) )
	{
		alias->eType = SAT_LOADED;
	}
	else if ( !I_stricmp( name, "primed" ) )
	{
		alias->eType = SAT_PRIMED;
	}
	else
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown sound type '%s'; should be primed, streamed or loaded\n", sourceFile, name );
		alias->bError = true;
	}
}

static void Com_SoundAliasLoop( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	if ( !I_stricmp( token, "looping" ) )
	{
		alias->bLooping = true;
	}
	else if ( !I_stricmp( token, "rlooping" ) )
	{
		alias->bLooping = true;
		alias->bRandomLooping = true;
	}
	else if ( !I_stricmp( token, "nonlooping" ) )
	{
		alias->bLooping = false;
	}
	else
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown sound looping type '%s'; valid values are 'looping, rlooping, nonlooping'.\n", sourceFile, token );
		alias->bError = true;
	}
}

/*
=============
Com_SoundAliasLoadSpec
=============
*/
static bool Com_SoundAliasLoadSpec( const char *loadSpec, const char *loadSpecCurGame, const char *csvLoadSpec, const char *sourceFile )
{
	const char *p;
	char token[256];
	int i;
	bool include;
	bool includeCurGame;
	bool hasAllSp;
	bool hasAllMp;
	bool hasMenu;
	bool hasOther;
	bool matchedSpec;
	bool matchedCurGame;

	if ( csvLoadSpec[0] == '!' )
	{
		include = false;
		p = csvLoadSpec + 1;
	}
	else
	{
		include = true;
		p = csvLoadSpec;
	}

	includeCurGame = true;
	if ( loadSpecCurGame[0] == '!' )
	{
		loadSpecCurGame++;
		includeCurGame = false;
	}

	hasOther = false;
	hasAllSp = false;
	hasAllMp = false;
	hasMenu = false;
	matchedSpec = false;
	matchedCurGame = false;

	while ( 1 )
	{
		while ( *p == ' ' )
			p++;
		if ( !*p )
			break;
		if ( *p == '!' )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: '!' can only be the very first character in a loadspec: %s\n", sourceFile, csvLoadSpec );

		i = 0;
		while ( *p != ' ' && *p != '\0' )
		{
			if ( *p == '!' )
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: '!' can only be the very first character in a loadspec: %s\n", sourceFile, csvLoadSpec );
			token[i++] = (char)tolower( *p );
			if ( i == sizeof( token ) )
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Load spec token too long: %s\n", sourceFile, csvLoadSpec );
			p++;
		}
		token[i] = '\0';

		if ( !strcmp( token, "all_sp" ) )
		{
			hasAllSp = true;
			if ( !strcmp( token, loadSpecCurGame ) )
				matchedCurGame = true;
		}
		else if ( !strcmp( token, "all_mp" ) )
		{
			hasAllMp = true;
			if ( !strcmp( token, loadSpecCurGame ) )
				matchedCurGame = true;
		}
		else
		{
			if ( !strcmp( token, "menu" ) )
				hasMenu = true;
			else
				hasOther = true;
			if ( !strcmp( token, loadSpec ) )
				matchedSpec = true;
		}
	}

	if ( hasMenu )
	{
		if ( hasAllSp || hasAllMp || hasOther )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: 'menu' load spec must be by itself: %s\n", sourceFile, csvLoadSpec );
		return ( matchedSpec || !loadSpec[0] ) ? include : !include;
	}

	if ( matchedSpec )
		return include;
	if ( matchedCurGame )
		return includeCurGame && include;
	if ( hasOther )
	{
		if ( loadSpec[0] && strcmp( loadSpec, "menu" ) )
			return !include;
		return false;
	}
	if ( includeCurGame )
	{
		if ( include )
		{
			if ( !hasAllSp && !hasAllMp )
				return true;
		}
		else if ( hasAllSp || hasAllMp )
		{
			return true;
		}
	}
	return false;
}

static void Com_SoundAliasMasterSlave( const char *token, snd_alias_build_s *alias, const char *sourceFile )
{
	float val;

	if ( !I_stricmp( token, "master" ) )
	{
		alias->bMaster = true;
		alias->bSlave = false;
	}
	else
	{
		alias->bMaster = false;
		alias->bSlave = true;
		val = (float)atof( token );
		alias->fSlavePercentage = val;
		if ( val < 0.0f || val > 1.0f )
		{
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: SlavePercentage'%f' is not within the range of '%f'-'%f'.\n", sourceFile, val, 0.0f, 1.0f );
			alias->bError = true;
		}
	}
}

static void Com_SoundAliasReverb( const char *token, snd_alias_build_s *alias )
{
	if ( strstr( token, "fulldrylevel" ) )
		alias->bFullDryLevel = true;
	if ( strstr( token, "nowetlevel" ) )
		alias->bNoWetLevel = true;
}

static void Com_SoundAliasBoolForString( const char *token, snd_alias_build_s *alias, const char *columnName, bool *outVal )
{
	while ( *token && isspace( *token ) )
		token++;
	if ( !*token )
		return;
	if ( strstr( token, "yes" ) == token )
		*outVal = true;
	else if ( strstr( token, "no" ) == token )
		*outVal = false;
	else
		Com_PrintError( CON_CHANNEL_SOUND, "Invalid token '%s' in column '%s' for alias '%s'\n", token, columnName, alias->aliasName );
}

static int Com_SoundAliasIntForString( const char *token, int minVal, int maxVal, snd_alias_build_s *alias, snd_alias_field_t field, const char *sourceFile )
{
	int val;

	val = atoi( token );
	if ( val < minVal || val > maxVal )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%d' is not within the range of '%d'-'%d'.\n", sourceFile, g_pszSndAliasKeyNames[field], val, minVal, maxVal );
		alias->bError = true;
	}
	return I_clamp( val, minVal, maxVal );
}

static float Com_SoundAliasFloatForString( const char *token, float minVal, float maxVal, snd_alias_build_s *alias, snd_alias_field_t field, const char *sourceFile )
{
	float val;

	val = (float)atof( token );
	if ( val < minVal || val > maxVal )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%f' is not within the range of '%f'-'%f'.\n", sourceFile, g_pszSndAliasKeyNames[field], val, minVal, maxVal );
		alias->bError = true;
	}
	return I_fclamp( val, minVal, maxVal );
}

static bool Com_SoundAliasStringValid( const char *token, unsigned int maxLen, int ( *validFunc )( const char * ), snd_alias_build_s *alias, snd_alias_field_t field, const char *sourceFile )
{
	bool valid = true;

	if ( strlen( token ) >= maxLen )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%s' is longer than %i characters\n", sourceFile, g_pszSndAliasKeyNames[field], token, maxLen - 1 );
		valid = false;
	}
	if ( valid && validFunc && !validFunc( token ) )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%s' is an invalid name string\n", sourceFile, g_pszSndAliasKeyNames[field], token );
		valid = false;
	}
	if ( !valid )
		alias->bError = true;
	return valid;
}

/*
=============
Com_LoadSoundAliasField
=============
*/
static void Com_LoadSoundAliasField( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile, const char *token, snd_alias_field_t field, bool *fieldFound, snd_alias_build_s *alias )
{
	int i;
	float val;

	if ( field == SA_INVALID )
		return;

	if ( fieldFound[field] )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Duplicate entries for the '%s' column\n", sourceFile, g_pszSndAliasKeyNames[field] );
		alias->bError = true;
		return;
	}
	fieldFound[field] = true;

	switch ( field )
	{
	case SA_NAME:
		if ( Com_SoundAliasStringValid( token, sizeof( alias->aliasName ), Com_IsValidAliasName, alias, field, sourceFile ) )
			strcpy( alias->aliasName, token );
		break;
	case SA_SECONDARYALIASNAME:
		if ( Com_SoundAliasStringValid( token, sizeof( alias->secondaryAliasName ), Com_IsValidAliasName, alias, field, sourceFile ) )
			strcpy( alias->secondaryAliasName, token );
		break;
	case SA_CHAINALIASNAME:
		if ( Com_SoundAliasStringValid( token, sizeof( alias->chainAliasName ), Com_IsValidAliasName, alias, field, sourceFile ) )
			strcpy( alias->chainAliasName, token );
		break;
	case SA_SEQUENCE:
		alias->iSequence = atoi( token );
		break;
	case SA_FILE:
		if ( g_useNullSound )
			strcpy( alias->soundFile, "null.wav" );
		else if ( Com_SoundAliasStringValid( token, sizeof( alias->soundFile ), NULL, alias, field, sourceFile ) )
			strcpy( alias->soundFile, token );
		break;
	case SA_SUBTITLE:
		for ( i = 0; token[i]; i++ )
		{
			if ( token[i] < 0 )
			{
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Subtitle '%s' has invalid character '%c' ascii %i\n", sourceFile, token, token[i], (unsigned char)token[i] );
				alias->bError = true;
				return;
			}
		}
		alias->subtitle = (char *)Hunk_AllocateTempMemoryInternal( i + 1 );
		memcpy( (char *)alias->subtitle, token, i );
		( (char *)alias->subtitle )[i] = '\0';
		break;
	case SA_VOL_MIN:
		alias->fVolMin = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		if ( !fieldFound[SA_VOL_MAX] )
			alias->fVolMax = alias->fVolMin;
		break;
	case SA_VOL_MAX:
		alias->fVolMax = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_PITCH_MIN:
		val = (float)atof( token );
		alias->fPitchMin = val;
		if ( !fieldFound[SA_PITCH_MAX] )
			alias->fPitchMax = val;
		break;
	case SA_PITCH_MAX:
		alias->fPitchMax = (float)atof( token );
		break;
	case SA_DIST_MIN:
		alias->fDistMin = (float)atof( token );
		break;
	case SA_DIST_MAX:
		alias->fDistMax = (float)atof( token );
		break;
	case SA_DIST_REVERB_MAX:
		alias->fDistReverbMax = (float)atof( token );
		break;
	case SA_BUS:
		alias->iBus = Com_SoundAliasBusForName( token, sourceFile, alias );
		if ( alias->iBus == -1 )
			alias->bError = true;
		break;
	case SA_PRIORITY:
		alias->iPriority = Com_SoundAliasIntForString( token, 0, 127, alias, field, sourceFile );
		break;
	case SA_SPATIALIZED:
		Com_SoundAliasSpatialized( token, alias, sourceFile );
		break;
	case SA_TYPE:
		Com_SoundAliasTypeForName( token, alias, sourceFile );
		break;
	case SA_LOOP:
		Com_SoundAliasLoop( token, alias, sourceFile );
		break;
	case SA_PROBABILITY:
		alias->fProbability = (float)atof( token );
		break;
	case SA_LOADSPEC:
		alias->bKeep = alias->bKeep && Com_SoundAliasLoadSpec( loadSpec, loadSpecCurGame, token, sourceFile );
		break;
	case SA_MASTERSLAVE:
		Com_SoundAliasMasterSlave( token, alias, sourceFile );
		break;
	case SA_VOLUMEFALLOFFCURVE:
		alias->volumeFalloffCurve = Com_SoundAliasCurveForName( token, sourceFile );
		break;
	case SA_REVERB_FALLOFF_CURVE:
		alias->reverbFalloffCurve = Com_SoundAliasCurveForName( token, sourceFile );
		break;
	case SA_VOLUME_MIN_FALLOFF_CURVE:
		alias->volumeMinFalloffCurve = Com_SoundAliasCurveForName( token, sourceFile );
		break;
	case SA_REVERB_MIN_FALLOFF_CURVE:
		alias->reverbMinFalloffCurve = Com_SoundAliasCurveForName( token, sourceFile );
		break;
	case SA_STARTDELAY:
		alias->startDelay = atoi( token );
		break;
	case SA_SPEAKERMAP:
		alias->speakerMap = Com_SoundAliasSpeakerMapForName( token, sourceFile );
		break;
	case SA_REVERB:
		Com_SoundAliasReverb( token, alias );
		break;
	case SA_LFEPERCENTAGE:
		alias->fLfePercentage = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_CENTERPERCENTAGE:
		alias->fCenterPercentage = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_ENVELOP_MIN:
		alias->envelopMin = (float)atof( token );
		break;
	case SA_ENVELOP_MAX:
		alias->envelopMax = (float)atof( token );
		break;
	case SA_ENVELOPPERCENTAGE:
		alias->envelopPercentage = Com_SoundAliasFloatForString( token, -1.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_REAL_DELAY:
		Com_SoundAliasBoolForString( token, alias, g_pszSndAliasKeyNames[field], &alias->bRealDelay );
		break;
	case SA_DISTANCE_LPF:
		Com_SoundAliasBoolForString( token, alias, g_pszSndAliasKeyNames[field], &alias->bDistanceLpf );
		break;
	case SA_MATURE:
		alias->mature = Com_SoundAliasMature( token, alias, sourceFile );
		break;
	case SA_DOPPLER:
		Com_SoundAliasBoolForString( token, alias, g_pszSndAliasKeyNames[field], &alias->bDoppler );
		break;
	case SA_ISBIG:
		Com_SoundAliasBoolForString( token, alias, g_pszSndAliasKeyNames[field], &alias->bIsBig );
		break;
	case SA_MIN_PRIORITY:
		alias->minPriority = Com_SoundAliasFloatForString( token, 0.0f, 127.0f, alias, field, sourceFile );
		break;
	case SA_MAX_PRIORITY:
		alias->maxPriority = Com_SoundAliasFloatForString( token, 0.0f, 127.0f, alias, field, sourceFile );
		break;
	case SA_MIN_PRIORITY_THRESHOLD:
		alias->minPriorityThreshold = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_MAX_PRIORITY_THRESHOLD:
		alias->maxPriorityThreshold = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_PLATFORM:
		alias->bKeep = alias->bKeep && Com_SoundAliasPlatform( g_platform, token, sourceFile, alias->aliasName );
		break;
	case SA_CONE_INNER_ANGLE:
		alias->coneInnerAngle = Com_SoundAliasFloatForString( token, 1.0f, 360.0f, alias, field, sourceFile );
		break;
	case SA_CONE_OUTER_ANGLE:
		alias->coneOuterAngle = Com_SoundAliasFloatForString( token, 1.0f, 360.0f, alias, field, sourceFile );
		break;
	case SA_CONE_OUTER_LEVEL:
		alias->coneOuterLevel = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_CYL_INNER_RADIUS:
		alias->cylInnerRadius = Com_SoundAliasFloatForString( token, 0.0f, 100000.0f, alias, field, sourceFile );
		break;
	case SA_CYL_OUTER_RADIUS:
		alias->cylOuterRadius = Com_SoundAliasFloatForString( token, 0.0f, 100000.0f, alias, field, sourceFile );
		break;
	case SA_CYL_OUTER_LEVEL:
		alias->cylOuterLevel = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_REVERB_SEND:
		alias->reverbSend = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_LIMIT_COUNT:
		alias->limitCount = Com_SoundAliasIntForString( token, 1, 256, alias, field, sourceFile );
		break;
	case SA_LIMIT_TYPE:
		alias->limitType = Com_SoundAliasLimitType( token, alias, sourceFile );
		break;
	case SA_ENTITY_LIMIT_COUNT:
		alias->entityLimitCount = Com_SoundAliasIntForString( token, 1, 256, alias, field, sourceFile );
		break;
	case SA_ENTITY_LIMIT_TYPE:
		alias->entityLimitType = Com_SoundAliasLimitType( token, alias, sourceFile );
		break;
	case SA_TEAM_VOL_MOD:
		alias->teamVolMod = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_TEAM_PITCH_MOD:
		alias->teamPitchMod = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_RANDOMIZE_TYPE:
		alias->randomizeType = Com_SoundAliasRandomizeType( token, alias, sourceFile );
		break;
	case SA_OCCLUSION_LEVEL:
		alias->occlusionLevel = Com_SoundAliasFloatForString( token, 0.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_OCCLUSION_WET_DRY:
		alias->occlusionWetDry = Com_SoundAliasFloatForString( token, -1.0f, 1.0f, alias, field, sourceFile );
		break;
	case SA_MOVE_TIME:
		alias->moveTime = Com_SoundAliasFloatForString( token, 0.0f, 100.0f, alias, field, sourceFile );
		break;
	case SA_MOVE_TYPE:
		alias->moveType = Com_SoundAliasMoveType( token, alias, sourceFile );
		break;
	default:
		break;
	}
}

/*
=============
Com_FinishBuildingSoundAlias
=============
*/
static bool Com_FinishBuildingSoundAlias( const char *sourceFile, snd_alias_build_s *build )
{
	float temp;

	if ( build->fPitchMin > build->fPitchMax )
	{
		temp = build->fPitchMax;
		build->fPitchMax = build->fPitchMin;
		build->fPitchMin = temp;
	}
	if ( build->fPitchMin <= 0.0f )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has pitch_min %g <= 0 in %s\n", build->aliasName, build->fPitchMin, sourceFile );
		return false;
	}

	if ( build->fVolMin > build->fVolMax )
	{
		temp = build->fVolMax;
		build->fVolMax = build->fVolMin;
		build->fVolMin = temp;
	}
	if ( build->fVolMin < 0.0f )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has vol_min %g < 0 in %s\n", build->aliasName, build->fVolMin, sourceFile );
		return false;
	}

	if ( build->fDistMax == 0.0f )
		build->fDistMax = build->fDistMin * 5.0f;
	if ( build->fDistMax < build->fDistMin )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has dist_min %g <= dist_max %g in %s\n", build->aliasName, build->fDistMin, build->fDistMax, sourceFile );
		return false;
	}
	if ( build->fDistMin <= 0.0f )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has dist_min %g <= 0\n", build->aliasName, build->fDistMin );
		return false;
	}

	if ( build->fDistMax > build->fDistReverbMax )
		build->fDistReverbMax = build->fDistMax;

	if ( build->envelopMax < build->envelopMin )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has envelop_min %g <= envelop_max %g in %s\n", build->aliasName, build->envelopMin, build->envelopMax, sourceFile );
		return false;
	}
	if ( build->envelopMin < 0.0f )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has envelop_min %g < 0 in %s\n", build->aliasName, build->envelopMin, sourceFile );
		return false;
	}
	if ( build->maxPriorityThreshold < build->maxPriorityThreshold )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has envelop_min %g < 0 in %s\n", build->aliasName, build->envelopMin, sourceFile );
		return false;
	}

	if ( build->coneInnerAngle > build->coneOuterAngle )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has cone_inner_angle(%3.0f) > cone_outer_angle (%3.0f) in %s\n", build->aliasName, build->coneInnerAngle, build->coneOuterAngle, sourceFile );
		return false;
	}

	if ( build->cylInnerRadius > build->cylOuterRadius )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias '%s' has cyl_inner_radius(%3.0f) > cyl_outer_radius (%3.0f)in %s\n", build->aliasName, build->cylInnerRadius, build->cylOuterRadius, sourceFile );
		return false;
	}

	if ( build->reverbFalloffCurve == -1 )
		build->reverbFalloffCurve = build->volumeFalloffCurve;
	if ( build->reverbMinFalloffCurve == -1 )
		build->reverbMinFalloffCurve = build->volumeMinFalloffCurve;

	return true;
}

static void Com_AddBuildSoundAlias( const snd_alias_build_s *alias )
{
	snd_alias_build_s *newAlias;

	newAlias = (snd_alias_build_s *)Com_TempAllocSoundAliasMemory( sizeof( snd_alias_build_s ), "Com_AddBuildSoundAlias" );
	*newAlias = *alias;
	newAlias->pNext = g_sa.buildList;
	g_sa.buildList = newAlias;
	g_sa.buildCount++;
}

static bool Com_AddSoundAliasVariant( const char *soundFile, int sequence, snd_alias_build_s *alias, const char *sourceFile, const char *aliasName )
{
	if ( strlen( soundFile ) >= sizeof( alias->soundFile ) )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: %s '%s' is longer than %i characters\n", sourceFile, g_pszSndAliasKeyNames[SA_FILE], soundFile, sizeof( alias->soundFile ) - 1 );
		alias->bError = true;
		return false;
	}
	alias->iSequence = sequence;
	I_strncpyz( alias->soundFile, soundFile, sizeof( alias->soundFile ) );
	Com_AddBuildSoundAlias( alias );
	return true;
}

void Com_InitSoundAlias( void )
{
	static SndDriverGlobals defaultGlobals;

	g_sa.buildList = NULL;
	g_sa.buildCount = 0;
	if ( !g_sa.globals )
	{
		g_sa.globals = &defaultGlobals;
		SND_LoadDriverGlobals( &defaultGlobals );
	}
}

static bool Com_HasColumnField( unsigned int numColumns, const snd_alias_field_t *columnFields, snd_alias_field_t field )
{
	unsigned int j;

	for ( j = 0; j < numColumns; j++ )
	{
		if ( columnFields[j] == field )
			return true;
	}
	return false;
}

void Com_CheckColumnGroup( const char *sourceFile, unsigned int numColumns, const snd_alias_field_t *columnFields, const char *groupName, unsigned int groupCount, const snd_alias_field_t *groupFields )
{
	unsigned int i;
	bool allPresent;
	bool anyPresent;

	allPresent = true;
	anyPresent = false;
	for ( i = 0; i < groupCount; i++ )
	{
		allPresent = allPresent && Com_HasColumnField( numColumns, columnFields, groupFields[i] );
		anyPresent = anyPresent && Com_HasColumnField( numColumns, columnFields, groupFields[i] );
	}

	if ( anyPresent && !allPresent )
	{
		char names[1000] = "";
		for ( i = 0; i < groupCount; i++ )
			I_strncat( names, sizeof( names ), g_pszSndAliasKeyNames[groupFields[i]] );
		Com_Error( ERR_DROP, "Not all %s columns present (%s) in %s", groupName, names, sourceFile );
	}
}

void Com_ValidateColumns( unsigned int numColumns, const snd_alias_field_t *columnFields, const char *sourceFile )
{
	snd_alias_field_t fields[4];

	fields[0] = SA_MIN_PRIORITY;
	fields[1] = SA_MAX_PRIORITY;
	fields[2] = SA_MIN_PRIORITY_THRESHOLD;
	fields[3] = SA_MAX_PRIORITY_THRESHOLD;
	Com_CheckColumnGroup( sourceFile, numColumns, columnFields, "global priority", 4, fields );

	fields[0] = SA_CONE_INNER_ANGLE;
	fields[1] = SA_CONE_OUTER_ANGLE;
	fields[2] = SA_CONE_OUTER_LEVEL;
	Com_CheckColumnGroup( sourceFile, numColumns, columnFields, "cone columns", 3, fields );

	fields[0] = SA_CYL_INNER_RADIUS;
	fields[1] = SA_CYL_OUTER_RADIUS;
	fields[2] = SA_CYL_OUTER_LEVEL;
	Com_CheckColumnGroup( sourceFile, numColumns, columnFields, "cyl columns", 3, fields );

	fields[0] = SA_LIMIT_TYPE;
	fields[1] = SA_LIMIT_COUNT;
	Com_CheckColumnGroup( sourceFile, numColumns, columnFields, "limit columns", 2, fields );
}

/*
=============
Com_LoadSoundAliasFile
=============
*/
void Com_LoadSoundAliasFile( const char *loadSpec, const char *loadSpecCurGame, const char *sourceFile )
{
	char fullName[64];
	char *fileBuf;
	const char *p;
	const char *token;
	snd_alias_field_t columnFields[MAX_SOUND_ALIAS_COLUMNS] = { SA_INVALID };
	bool fieldFound[SA_NUMFIELDS];
	snd_alias_build_s alias;
	unsigned int numColumns;
	int foundName;
	int foundFile;
	int f;
	unsigned int col;
	char *variantTag;

	memset( &alias, 0, sizeof( alias ) );
	Com_sprintf( fullName, sizeof( fullName ), "soundaliases/%s", sourceFile );
	if ( FS_ReadFile( fullName, (void **)&fileBuf ) < 0 )
		return;

	Com_BeginParseSession( fullName );
	Com_SetCSV( 1 );
	p = fileBuf;
	numColumns = 0;

	for ( token = Com_Parse( &p ); p; token = Com_Parse( &p ) )
	{
		if ( !token[0] || token[0] == '#' )
		{
			Com_SkipRestOfLine( &p );
			continue;
		}
		if ( !numColumns )
		{
			foundName = 0;
			foundFile = 0;
			while ( 1 )
			{
				columnFields[numColumns] = SA_INVALID;
				for ( f = SA_NAME; f < SA_NUMFIELDS; f++ )
				{
					if ( !I_stricmp( g_pszSndAliasKeyNames[f], token ) )
					{
						columnFields[numColumns] = (snd_alias_field_t)f;
						if ( f == SA_NAME )
							foundName = 1;
						else if ( f == SA_FILE )
							foundFile = 1;
						break;
					}
				}
				if ( columnFields[numColumns] == SA_INVALID && token[0] )
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Invalid column name '%s' in %s at column %d\n", token, sourceFile, numColumns );
				numColumns++;
				if ( numColumns == MAX_SOUND_ALIAS_COLUMNS || !p || *p == '\n' )
					break;
				token = Com_ParseOnLine( &p );
			}
			Com_ValidateColumns( numColumns, columnFields, sourceFile );
			if ( !foundName || !foundFile )
			{
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: missing 'name' and/or 'file' columns\n", sourceFile );
				Com_EndParseSession();
				return;
			}
		}
		else
		{
			memset( fieldFound, 0, sizeof( fieldFound ) );
			Com_LoadSoundAliasDefaults( &alias, sourceFile, loadSpec );
			col = 0;
			while ( 1 )
			{
				if ( token[0] )
					Com_LoadSoundAliasField( loadSpec, loadSpecCurGame, sourceFile, token, columnFields[col], fieldFound, &alias );
				col++;
				if ( col == numColumns )
					break;
				token = Com_ParseOnLine( &p );
			}
			if ( !fieldFound[SA_NAME] || !fieldFound[SA_FILE] )
			{
				Com_PrintError(
					CON_CHANNEL_SOUND,
					"ERROR: Sound alias file '%s': alias entry missing name and/or file. Error details:\n"
					"\talias name: '%s', sound file: '%s', previous alias in file: '%s'\n",
					sourceFile,
					alias.aliasName,
					alias.soundFile,
					g_sa.buildList ? g_sa.buildList->aliasName : "" );
				Com_EndParseSession();
				return;
			}
			if ( !fieldFound[SA_LOADSPEC] )
				alias.bKeep = alias.bKeep && Com_SoundAliasLoadSpec( loadSpec, loadSpecCurGame, "", sourceFile );
			if ( alias.bKeep && !alias.bError && Com_FinishBuildingSoundAlias( fullName, &alias ) )
			{
				variantTag = strstr( alias.soundFile, "_##" );
				if ( !variantTag )
				{
					Com_AddBuildSoundAlias( &alias );
				}
				else
				{
					*variantTag = '\0';
					alias.bVariant = true;
					Com_ExpandSoundAliasVariants( alias.soundFile, &alias, Com_AddSoundAliasVariant, sourceFile, alias.aliasName );
				}
			}
		}
		Com_SkipRestOfLine( &p );
	}

	Com_EndParseSession();
}

static int Com_CompareSoundAliasByName( const snd_alias_build_s *a, const snd_alias_build_s *b )
{
	return I_stricmp( a->aliasName, b->aliasName );
}

/*
=============
Com_SortTempSoundAliases_r
=============
*/
static snd_alias_build_s *Com_SortTempSoundAliases_r( snd_alias_build_s *pAliasList, int *piAliasCount, int ( *compare )( const snd_alias_build_s *, const snd_alias_build_s * ), bool removeDuplicates )
{
	int count1;
	int count2;
	int i;
	snd_alias_build_s *list1;
	snd_alias_build_s *list2;
	snd_alias_build_s **tail;
	int cmp;

	if ( *piAliasCount == 1 )
	{
		pAliasList->pNext = NULL;
		return pAliasList;
	}

	count1 = *piAliasCount / 2;
	count2 = *piAliasCount - count1;
	list2 = pAliasList;
	for ( i = 0; i < count1; i++ )
		list2 = list2->pNext;

	list1 = Com_SortTempSoundAliases_r( pAliasList, &count1, compare, removeDuplicates );
	list2 = Com_SortTempSoundAliases_r( list2, &count2, compare, removeDuplicates );

	*piAliasCount = 0;
	pAliasList = NULL;
	tail = &pAliasList;

	while ( count1 && count2 )
	{
		cmp = compare( list1, list2 );
		if ( removeDuplicates && cmp == 0 )
		{
			if ( ( list1->bVariant || list2->bVariant ) && !I_stricmp( list1->soundFile, list2->soundFile ) )
			{
				if ( list1->bVariant )
				{
					list2->iSequence = list1->iSequence;
					list1 = list1->pNext;
					count1--;
				}
				else
				{
					list1->iSequence = list2->iSequence;
					list2 = list2->pNext;
					count2--;
				}
				continue;
			}
			cmp = list1->iSequence - list2->iSequence;
			if ( cmp == 0 )
			{
				cmp = I_stricmp( list1->szSourceFile, list2->szSourceFile );
				if ( cmp == 0 )
				{
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: sound alias file %s: duplicate alias '%s'\n", list1->szSourceFile, list1->aliasName );
					list1 = list1->pNext;
					count1--;
					list2 = list2->pNext;
					count2--;
				}
				else if ( cmp < 0 )
				{
					list1 = list1->pNext;
					count1--;
				}
				else
				{
					list2 = list2->pNext;
					count2--;
				}
				continue;
			}
		}

		if ( cmp <= 0 )
		{
			*tail = list1;
			list1 = list1->pNext;
			count1--;
		}
		else
		{
			*tail = list2;
			list2 = list2->pNext;
			count2--;
		}
		(*piAliasCount)++;
		tail = &( *tail )->pNext;
	}

	if ( count1 )
	{
		*tail = list1;
		*piAliasCount += count1;
	}
	else
	{
		*tail = list2;
		*piAliasCount += count2;
	}

	return pAliasList;
}

static int Com_CompareSoundAliasBySoundFile( const snd_alias_build_s *a, const snd_alias_build_s *b )
{
	int cmp;

	cmp = I_stricmp( a->soundFile, b->soundFile );
	if ( cmp )
		return cmp;
	cmp = a->eType - b->eType;
	if ( cmp )
		return cmp;
	return I_stricmp( a->aliasName, b->aliasName );
}

static void Com_SetupStreamedSoundFile( char *fileName, SoundFile *soundFile )
{
	unsigned int hash;
	const char *baseName;
	const char *dir;

	soundFile->exists = 1;
	hash = SND_HashName( fileName );
	baseName = Com_GetFilenameSubString( fileName );
	if ( baseName == fileName )
	{
		dir = "";
	}
	else
	{
		( (char *)baseName )[-1] = '\0';
		dir = fileName;
	}
	soundFile->u.streamSnd.filename.dir = dir;
	soundFile->u.streamSnd.filename.fileIndex = hash;
	soundFile->u.streamSnd.filename.name = baseName;
}

/*
=============
Com_AllocMissingLoadedSound
=============
*/
// Dead-code reconstruction (not original source)
LoadedSound *Com_AllocMissingLoadedSound( const char *fileName )
{
	LoadedSound *snd = (LoadedSound *)Com_SoundAliasAlloc( sizeof( LoadedSound ), "_loaded", SA_ALLOC_TYPE_SOUND );
	snd->name = fileName;
	return snd;
}

void Com_LoadPrimedSoundFile( SoundFile *soundFile )
{
	char fullPath[256];
	PrimedSound *primed;
	unsigned int i;
	int f;
	int bytesRead;

	Com_sprintf( fullPath, sizeof( fullPath ), "sound/%s/%s", soundFile->u.streamSnd.filename.dir, soundFile->u.streamSnd.filename.name );
	soundFile->u.streamSnd.primed = NULL;
	primed = (PrimedSound *)Com_SoundAliasAlloc( sizeof( PrimedSound ), fullPath, SA_ALLOC_TYPE_SOUND );
	primed->size = MAX_SND_PRIMED_BUFFER;
	primed->buffer = (unsigned char *)Com_SoundAliasAlloc( MAX_SND_PRIMED_BUFFER, fullPath, SA_ALLOC_TYPE_SOUND );
	for ( i = 0; i < MAX_SND_PRIMED_BUFFER; i++ )
		primed->buffer[i] = 0;

	if ( FS_FOpenFileRead( fullPath, &f ) == -1 )
	{
		Com_PrintError( CON_CHANNEL_ERROR, "Sound file '%s' could not be opened.\n", fullPath );
		return;
	}

	bytesRead = FS_Read( primed->buffer, MAX_SND_PRIMED_BUFFER, f );
	primed->size = bytesRead;
	if ( !bytesRead )
	{
		Com_PrintError( CON_CHANNEL_ERROR, "Sound file '%s' could not be read.\n", fullPath );
		FS_FCloseFile( f );
		return;
	}

	FS_FCloseFile( f );
	soundFile->u.streamSnd.primed = primed;
}

/*
=============
Com_MakeSoundFilePermanent
=============
*/
static void Com_MakeSoundFilePermanent( char *fileName, SoundFile *soundFile, snd_alias_type_t type )
{
	soundFile->type = (unsigned char)type;
	if ( type == SAT_LOADED )
	{
		soundFile->u.loadSnd = Com_LoadSoundFile( fileName );
		if ( soundFile->u.loadSnd )
		{
			soundFile->exists = 1;
		}
		else
		{
			soundFile->exists = 0;
			soundFile->u.loadSnd = (LoadedSound *)Com_SoundAliasAlloc( sizeof( LoadedSound ), "_loaded", SA_ALLOC_TYPE_SOUND );
			soundFile->u.loadSnd->name = fileName;
		}
	}
	else if ( type == SAT_STREAMED )
	{
		Com_SetupStreamedSoundFile( fileName, soundFile );
		soundFile->u.streamSnd.primed = NULL;
	}
	else if ( type == SAT_PRIMED )
	{
		Com_SetupStreamedSoundFile( fileName, soundFile );
		Com_LoadPrimedSoundFile( soundFile );
	}
}

/*
=============
Com_AddSoundAlias
=============
*/
static void Com_AddSoundAlias( const snd_alias_build_s *build, SoundFile *soundFile, const char *subtitle, snd_alias_t *alias, const char *aliasName )
{
	alias->aliasName = aliasName;
	alias->id = SND_HashName( aliasName );

	if ( build->secondaryAliasName[0] )
	{
		alias->secondaryAliasName = (char *)Com_SoundAliasAlloc( strlen( build->secondaryAliasName ) + 1, "_secondary alias strings", SA_ALLOC_TYPE_SOUND );
		strcpy( (char *)alias->secondaryAliasName, build->secondaryAliasName );
	}
	else
	{
		alias->secondaryAliasName = NULL;
	}

	if ( build->chainAliasName[0] )
	{
		alias->chainAliasName = (char *)Com_SoundAliasAlloc( strlen( build->chainAliasName ) + 1, "_chain alias strings", SA_ALLOC_TYPE_SOUND );
		strcpy( (char *)alias->chainAliasName, build->chainAliasName );
	}
	else
	{
		alias->chainAliasName = NULL;
	}

	alias->soundFile = soundFile;
	alias->subtitle = subtitle;
	alias->sequence = 0;
	alias->volMin = build->fVolMin;
	alias->volMax = build->fVolMax;
	alias->pitchMin = build->fPitchMin;
	alias->pitchMax = build->fPitchMax;
	alias->distMin = build->fDistMin;
	alias->distMax = build->fDistMax;
	alias->distReverbMax = build->fDistReverbMax;
	alias->flags = ( alias->flags & SA_FLAG_BUS_MASK ) | ( build->iBus << SA_FLAG_BUS_SHIFT );
	alias->flags = ( alias->flags & SA_FLAG_PRIORITY_MASK ) | ( build->iPriority << SA_FLAG_PRIORITY_SHIFT );
	alias->flags = ( alias->flags & SA_FLAG_TYPE_MASK ) | ( build->eType << SA_FLAG_TYPE_SHIFT );
	alias->volumeFalloffCurve = build->volumeFalloffCurve;
	alias->reverbFalloffCurve = build->reverbFalloffCurve;
	alias->volumeMinFalloffCurve = build->volumeMinFalloffCurve;
	alias->reverbMinFalloffCurve = build->reverbMinFalloffCurve;
	alias->envelopMin = build->envelopMin;
	alias->envelopMax = build->envelopMax;
	alias->envelopPercentage = build->envelopPercentage;
	alias->speakerMap = build->speakerMap;

	if ( build->bLooping )
		alias->flags |= SA_FLAG_LOOPING;
	else
		alias->flags &= ~SA_FLAG_LOOPING;

	if ( build->bRandomLooping )
		alias->flags |= SA_FLAG_RANDOMLOOPING;
	else
		alias->flags &= ~SA_FLAG_RANDOMLOOPING;

	if ( build->bMaster )
		alias->flags |= SA_FLAG_MASTER;
	else
		alias->flags &= ~SA_FLAG_MASTER;

	if ( build->bSlave )
		alias->flags |= SA_FLAG_SLAVE;
	else
		alias->flags &= ~SA_FLAG_SLAVE;

	if ( build->bFullDryLevel )
		alias->flags |= SA_FLAG_FULLDRYLEVEL;
	else
		alias->flags &= ~SA_FLAG_FULLDRYLEVEL;

	if ( build->bNoWetLevel )
		alias->flags |= SA_FLAG_NOWETLEVEL;
	else
		alias->flags &= ~SA_FLAG_NOWETLEVEL;

	if ( build->bSpatialized )
		alias->flags |= SA_FLAG_SPATIALIZED;
	else
		alias->flags &= ~SA_FLAG_SPATIALIZED;

	if ( build->bRealDelay )
		alias->flags |= SA_FLAG_REALDELAY;
	else
		alias->flags &= ~SA_FLAG_REALDELAY;

	if ( build->bDistanceLpf )
		alias->flags |= SA_FLAG_DISTANCELPF;
	else
		alias->flags &= ~SA_FLAG_DISTANCELPF;

	switch ( build->mature )
	{
	case 0:
		alias->flags &= ~SA_FLAG_MATURE_MASK;
		break;
	case 1:
		alias->flags = ( alias->flags & ~SA_FLAG_MATURE_MASK ) | SA_FLAG_MATURE_ADULT;
		break;
	case 2:
		alias->flags = ( alias->flags & ~SA_FLAG_MATURE_MASK ) | SA_FLAG_MATURE_TEEN;
		break;
	default:
		break;
	}

	if ( build->bDoppler )
		alias->flags |= SA_FLAG_DOPPLER;
	else
		alias->flags &= ~SA_FLAG_DOPPLER;

	if ( build->bIsBig )
		alias->flags |= SA_FLAG_ISBIG;
	else
		alias->flags &= ~SA_FLAG_ISBIG;

	alias->slavePercentage = build->fSlavePercentage;
	alias->probability = build->fProbability;
	alias->lfePercentage = build->fLfePercentage;
	alias->centerPercentage = build->fCenterPercentage;
	alias->startDelay = build->startDelay;
	alias->minPriority = build->minPriority;
	alias->maxPriority = build->maxPriority;
	alias->minPriorityThreshold = build->minPriorityThreshold;
	alias->maxPriorityThreshold = build->maxPriorityThreshold;
	alias->cylInnerRadius = build->cylInnerRadius;
	alias->cylOuterRadius = build->cylOuterRadius;
	alias->cylOuterLevel = build->cylOuterLevel;
	alias->reverbSend = build->reverbSend;
	alias->limitCount = build->limitCount;
	alias->limitType = build->limitType;
	alias->entityLimitCount = build->entityLimitCount;
	alias->entityLimitType = build->entityLimitType;
	alias->teamVolMod = build->teamVolMod;
	alias->teamPitchMod = build->teamPitchMod;
	alias->randomizeType = build->randomizeType;
	alias->occlusionLevel = build->occlusionLevel;
	alias->occlusionWetDry = build->occlusionWetDry;
	alias->moveTime = build->moveTime;
	alias->flags = ( alias->flags & SA_FLAG_MOVETYPE_MASK ) | ( build->moveType << SA_FLAG_MOVETYPE_SHIFT );
}

/*
=============
Com_MakeSoundAliasesPermanent
=============
*/
void Com_MakeSoundAliasesPermanent( snd_alias_list_t *aliasList, SndAliasFileList *fileList )
{
	snd_alias_build_s *build;
	snd_alias_build_s *prevSameFile;
	const char *prevName;
	int stringBytes;
	int soundFileCount;
	int uniqueAliasCount;
	const char *prevAliasName;
	char *stringBuf;
	const char *permSubtitle;
	snd_alias_list_t *curList;
	snd_alias_t *permAlias;
	SoundFile *permSoundFile;

	fileList->count = 0;
	aliasList->count = 0;

	if ( !g_sa.buildCount )
		return;

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasByName, true );
	if ( !g_sa.buildList )
		return;

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasBySoundFile, false );
	if ( !g_sa.buildList )
		return;

	stringBytes = 0;
	prevName = NULL;
	soundFileCount = 0;
	prevSameFile = NULL;
	for ( build = g_sa.buildList; build; build = build->pNext )
	{
		size_t len = strlen( build->soundFile ) + 1;
		bool sameType = prevSameFile && build->eType == prevSameFile->eType;
		bool duplicate = prevName && !I_stricmp( prevName, build->soundFile ) && sameType;
		if ( prevName && duplicate )
		{
			build->pSameSoundFile = prevSameFile;
		}
		else
		{
			stringBytes += len;
			soundFileCount++;
			prevSameFile = build;
			prevName = build->soundFile;
			build->pSameSoundFile = NULL;
		}
	}

	g_sa.buildList = Com_SortTempSoundAliases_r( g_sa.buildList, &g_sa.buildCount, Com_CompareSoundAliasByName, true );
	if ( !g_sa.buildList )
		return;

	uniqueAliasCount = 0;
	prevAliasName = NULL;
	for ( build = g_sa.buildList; build; build = build->pNext )
	{
		size_t len = strlen( build->aliasName ) + 1;
		if ( !prevAliasName || I_stricmp( prevAliasName, build->aliasName ) )
		{
			uniqueAliasCount++;
			stringBytes += len;
			prevAliasName = build->aliasName;
		}
		if ( build->subtitle )
			stringBytes += strlen( build->subtitle ) + 1;
	}
	Com_ReserveSoundAliasHash( uniqueAliasCount );

	aliasList->head = (snd_alias_t *)Com_SoundAliasAlloc( g_sa.buildCount * sizeof( snd_alias_t ), "_aliases", SA_ALLOC_TYPE_SOUND );
	fileList->files = (SoundFile *)Com_SoundAliasAlloc( soundFileCount * sizeof( SoundFile ), "_sound files", SA_ALLOC_TYPE_SOUND );
	stringBuf = (char *)Com_SoundAliasAlloc( stringBytes, "_strings", SA_ALLOC_TYPE_SOUND );

	prevName = NULL;
	curList = NULL;
	for ( build = g_sa.buildList; build; build = build->pNext )
	{
		if ( !prevName || I_stricmp( prevName, build->aliasName ) )
		{
			prevName = stringBuf;
			strcpy( stringBuf, build->aliasName );
			stringBuf += strlen( stringBuf ) + 1;
		}

		if ( build->subtitle )
		{
			permSubtitle = stringBuf;
			strcpy( stringBuf, build->subtitle );
			stringBuf += strlen( stringBuf ) + 1;
		}
		else
		{
			permSubtitle = NULL;
		}

		permAlias = &aliasList->head[aliasList->count];
		if ( !curList || I_stricmp( curList->head->aliasName, prevName ) )
		{
			curList = (snd_alias_list_t *)Com_SoundAliasAlloc( sizeof( snd_alias_list_t ), "_alias list", SA_ALLOC_TYPE_SOUND );
			if ( !Com_AddSoundAliasList( prevName, curList ) )
			{
				curList = NULL;
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: alias '%s' already added - ignoring\n", prevName );
				continue;
			}
			curList->aliasName = prevName;
			curList->head = permAlias;
		}

		if ( build->pSameSoundFile )
		{
			permSoundFile = build->pSameSoundFile->permSoundFile;
		}
		else
		{
			char *permFileName = stringBuf;
			strcpy( permFileName, build->soundFile );
			stringBuf = permFileName + strlen( permFileName ) + 1;
			permSoundFile = &fileList->files[fileList->count];
			Com_MakeSoundFilePermanent( permFileName, permSoundFile, build->eType );
			fileList->count++;
		}

		build->permSoundFile = permSoundFile;
		Com_AddSoundAlias( build, permSoundFile, permSubtitle, permAlias, prevName );
		aliasList->count++;
		curList->count++;
	}
}

/*
=============
Com_LoadSoundAliasSounds
=============
*/
int Com_LoadSoundAliasSounds( SndAliasFileList *fileList )
{
	int i;
	int missingCount;
	SoundFile *soundFile;
	char fullPath[256];

	missingCount = 0;
	for ( i = 0; i < fileList->count; i++ )
	{
		soundFile = &fileList->files[i];
		if ( soundFile->type == SAT_LOADED )
		{
			if ( !soundFile->exists )
				missingCount++;
		}
		else
		{
			Com_sprintf( fullPath, sizeof( fullPath ), "sound/%s/%s", soundFile->u.streamSnd.filename.dir, soundFile->u.streamSnd.filename.name );
			if ( !FS_TouchFile( fullPath ) )
				Com_PrintError( CON_CHANNEL_ERROR, "Sound file '%s' not found\n", fullPath );
		}
	}
	return missingCount;
}

/*
=============
Com_IsStreamedSoundFile
=============
*/
// Dead-code reconstruction (not original source)
bool Com_IsStreamedSoundFile( const SoundFile *soundFile )
{
	if ( !soundFile || !soundFile->exists )
		return false;
	return soundFile->type == SAT_STREAMED || soundFile->type == SAT_PRIMED;
}

void Save_snd_alias_list_nameCustom( snd_alias_list_name *var, snd_alias_list_name *out )
{
	varXStringPtr = (XString **)var;
	outXStringPtr = (XString **)out;
	Save_XStringPtr( false );
}

void Mark_snd_alias_list_nameCustom( snd_alias_list_name *var )
{
	snd_alias_list_t *list = *var;

	if ( list )
	{
		varXStringPtr = (XString **)var;
		*varXStringPtr = DB_AddXString( list->aliasName );
		Mark_XStringPtr( false );
	}
}

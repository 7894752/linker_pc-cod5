/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "universal/q_shared.h"
#include "universal/com_memory.h"
#include "universal/com_files.h"
#include "universal/com_sndalias_load_obj.h"

extern void *Hunk_AllocInternal( int size );
extern void *DB_AllocStream( int size );

#include "snd_db_types.h"

#define SND_CSV_MAX_COLUMNS 128
#define SND_NAME_MAX_LEN 32
#define SND_CURVE_MAX_KNOTS 8
#define SND_CURVE_COL_COUNT 17
#define SND_SPEAKERMAP_COL_COUNT 10
#define SND_SPEAKERMAP_ROWS_PER_MAP 6
#define SND_MAX_REVERBS 64
#define SND_MAX_BUSES 64
#define SND_MAX_CURVES 32
#define SND_MAX_SPEAKERMAPS 32
#define SND_MAX_EFFECTS 16

enum SndCsvFieldType
{
	SND_FIELD_STRING = 0,
	SND_FIELD_FLOAT = 1,
	SND_FIELD_INT = 2,
	SND_FIELD_ENUM = 3
};

struct SndCsvField
{
	const char *name;
	unsigned int offset;
	bool required;
	SndCsvFieldType type;
	float minVal;
	float maxVal;
	unsigned int maxLen;
	const char **enumNames;
};

static const char *g_speakerMapColumnNames[10] =
{
	"name",
	"src_count",
	"dst_count",
	"src_channel",
	"left",
	"right",
	"center",
	"lfe",
	"leftsurround",
	"rightsurround"
};

static const SndCsvField g_reverbFields[] =
{
	{ "name",              0,  true,  SND_FIELD_STRING, 0.0f,      0.0f,     32, NULL },
	{ "room",              32, false, SND_FIELD_FLOAT,  -10000.0f, 0.0f,     0,  NULL },
	{ "roomHF",            36, false, SND_FIELD_FLOAT,  -10000.0f, 0.0f,     0,  NULL },
	{ "roomRolloffFactor", 40, false, SND_FIELD_FLOAT,  0.0f,      10.0f,    0,  NULL },
	{ "decayTime",         44, false, SND_FIELD_FLOAT,  0.1f,      20.0f,    0,  NULL },
	{ "decayHFRatio",      48, false, SND_FIELD_FLOAT,  0.1f,      2.0f,     0,  NULL },
	{ "reflections",       52, false, SND_FIELD_FLOAT,  -10000.0f, 1000.0f,  0,  NULL },
	{ "reflectionsDelay",  56, false, SND_FIELD_FLOAT,  0.0f,      0.3f,     0,  NULL },
	{ "reverb",            60, false, SND_FIELD_FLOAT,  -10000.0f, 2000.0f,  0,  NULL },
	{ "reverbDelay",       64, false, SND_FIELD_FLOAT,  0.0f,      0.1f,     0,  NULL },
	{ "diffusion",         68, false, SND_FIELD_FLOAT,  0.0f,      100.0f,   0,  NULL },
	{ "density",           72, false, SND_FIELD_FLOAT,  0.0f,      100.0f,   0,  NULL },
	{ "HFReference",       76, false, SND_FIELD_FLOAT,  20.0f,     20000.0f, 0,  NULL }
};

static const char *g_restrictedNames[] =
{
	"unrestricted",
	"restricted",
	NULL
};

static const char *g_pausableNames[] =
{
	"nopause",
	"pause",
	NULL
};

static const char *g_voiceLimitTypeNames[] =
{
	"none",
	"oldest",
	"reject",
	"softest",
	NULL
};

static const char *g_yesNoNames[] =
{
	"no",
	"yes",
	NULL
};

static const char *g_categoryNames[] =
{
	"sfx",
	"music",
	"voice",
	NULL
};

static const SndCsvField g_busFields[] =
{
	{ "name",           0,  true,  SND_FIELD_STRING, 0.0f, 0.0f,    32, NULL },
	{ "volumeMod",      32, false, SND_FIELD_FLOAT,  0.0f, 1.0f,    0,  NULL },
	{ "restricted",     40, false, SND_FIELD_ENUM,   0.0f, 0.0f,    0,  g_restrictedNames },
	{ "pausable",       44, false, SND_FIELD_ENUM,   0.0f, 10.0f,   0,  g_pausableNames },
	{ "maxVoices",      36, false, SND_FIELD_INT,    0.0f, 1024.0f, 0,  NULL },
	{ "voiceLimitType", 60, false, SND_FIELD_ENUM,   0.0f, 0.0f,    0,  g_voiceLimitTypeNames },
	{ "stopOnDeath",    48, false, SND_FIELD_ENUM,   0.0f, 0.0f,    0,  g_yesNoNames },
	{ "isMusic",        52, false, SND_FIELD_ENUM,   0.0f, 0.0f,    0,  g_yesNoNames },
	{ "category",       56, false, SND_FIELD_ENUM,   0.0f, 0.0f,    0,  g_categoryNames }
};

static const SndCsvField g_effectFields[] =
{
	{ "name",          0,  true,  SND_FIELD_STRING, 0.0f,  0.0f, 32, NULL },
	{ "masterRingmod", 32, false, SND_FIELD_FLOAT,  0.0f,  1.0f, 0,  NULL },
	{ "reverbRingmod", 36, false, SND_FIELD_FLOAT,  0.0f,  1.0f, 0,  NULL },
	{ "masterLPRatio", 40, false, SND_FIELD_FLOAT,  0.0f,  1.0f, 0,  NULL },
	{ "masterLPDB",    44, false, SND_FIELD_FLOAT,  -80.0f, 0.0f, 0,  NULL },
	{ "masterHPRatio", 48, false, SND_FIELD_FLOAT,  0.0f,  1.0f, 0,  NULL },
	{ "masterHPDB",    52, false, SND_FIELD_FLOAT,  -80.0f, 0.0f, 0,  NULL }
};

extern const SndCsvField g_aliasFields[34] =
{
	{ "aliasName",                0,   true,  SND_FIELD_STRING, 0.0f,  0.0f,      0, NULL },
	{ "vol_min",                  28,  false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "vol_max",                  32,  false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "pitch_min",                36,  false, SND_FIELD_FLOAT,  -2.0f, 2.0f,      0, NULL },
	{ "pitch_max",                40,  false, SND_FIELD_FLOAT,  -2.0f, 2.0f,      0, NULL },
	{ "dist_min",                 44,  false, SND_FIELD_FLOAT,  0.0f,  20000.0f,  0, NULL },
	{ "dist_max",                 48,  false, SND_FIELD_FLOAT,  0.0f,  20000.0f,  0, NULL },
	{ "dist_reverb_max",          52,  false, SND_FIELD_FLOAT,  0.0f,  20000.0f,  0, NULL },
	{ "probability",              60,  false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "envelop_min",              72,  false, SND_FIELD_FLOAT,  0.0f,  50000.0f,  0, NULL },
	{ "envelop_max",              76,  false, SND_FIELD_FLOAT,  0.0f,  50000.0f,  0, NULL },
	{ "reverb_send",              100, false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "min_priority",             84,  false, SND_FIELD_FLOAT,  0.0f,  127.0f,    0, NULL },
	{ "max_priority",             88,  false, SND_FIELD_FLOAT,  0.0f,  127.0f,    0, NULL },
	{ "min_priority_threshold",   92,  false, SND_FIELD_FLOAT,  0.0f,  500000.0f, 0, NULL },
	{ "max_priority_threshold",   96,  false, SND_FIELD_FLOAT,  0.0f,  500000.0f, 0, NULL },
	{ "occlusion_level",          112, false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "occlusion_wetdry",         116, false, SND_FIELD_FLOAT,  -1.0f, 1.0f,      0, NULL },
	{ "lfePercentage",            64,  false, SND_FIELD_FLOAT,  0.0f,  127.0f,    0, NULL },
	{ "centerPercentage",         68,  false, SND_FIELD_FLOAT,  0.0f,  127.0f,    0, NULL },
	{ "envelopPercentage",        80,  false, SND_FIELD_FLOAT,  0.0f,  127.0f,    0, NULL },
	{ "speakermap",               128, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "volume_falloff_curve",     136, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "reverb_falloff_curve",     140, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "volume_min_falloff_curve", 144, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "reverb_min_falloff_curve", 148, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "startdelay",               124, false, SND_FIELD_INT,    0.0f,  10000.0f,  0, NULL },
	{ "limit_count",              152, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "limit_type",               152, false, SND_FIELD_INT,    0.0f,  2.0f,      0, NULL },
	{ "entity_limit_count",       160, false, SND_FIELD_INT,    0.0f,  32.0f,     0, NULL },
	{ "entity_limit_type",        152, false, SND_FIELD_INT,    0.0f,  2.0f,      0, NULL },
	{ "randomize_type",           168, false, SND_FIELD_INT,    0.0f,  7.0f,      0, NULL },
	{ "slave_percentage",         56,  false, SND_FIELD_FLOAT,  0.0f,  1.0f,      0, NULL },
	{ "move_time",                120, false, SND_FIELD_FLOAT,  0.0f,  100.0f,    0, NULL }
};

/*
=============
SND_CsvCountDimensions
=============
*/
static void SND_CsvCountDimensions( const char *buf, unsigned int size, unsigned int *outCols, unsigned int *outRows )
{
	unsigned int i;
	unsigned int rows;
	unsigned int cols;
	bool inComment;

	inComment = false;
	*outCols = 0;
	*outRows = 0;
	cols = 1;
	rows = 0;

	for ( i = 0; i < size; i++ )
	{
		switch ( buf[i] )
		{
		case '\n':
		case '\r':
			rows++;
			if ( cols > *outCols )
				*outCols = cols;
			cols = 1;
			if ( i + 1 < size && ( buf[i + 1] == '\r' || buf[i + 1] == '\n' ) )
				i++;
			inComment = false;
			break;
		case '#':
			if ( cols == 1 )
				inComment = true;
			break;
		case ',':
			if ( !inComment )
				cols++;
			break;
		default:
			break;
		}
	}

	*outRows = rows;
}

/*
=============
SND_CsvPreprocess
=============
*/
void SND_CsvPreprocess( char *buf, unsigned int size )
{
	unsigned int i;
	bool inComment;
	bool lineStart;

	inComment = false;
	lineStart = true;

	for ( i = 0; i < size; i++ )
	{
		if ( buf[i] == '\r' )
			buf[i] = '\n';
	}

	for ( i = 0; i < size - 1; i++ )
	{
		if ( buf[i] == '\n' && buf[i + 1] == '\n' )
			buf[i] = ' ';
	}

	for ( i = 0; i < size; i++ )
	{
		if ( buf[i] != '\n' )
		{
			if ( buf[i] == '#' && lineStart )
				inComment = true;
			if ( inComment )
				buf[i] = ' ';
			lineStart = false;
		}
		else
		{
			if ( inComment )
				buf[i] = ' ';
			lineStart = true;
			inComment = false;
		}
	}
}

/*
=============
SND_CsvFindChar
=============
*/
char *SND_CsvFindChar( char *buf, unsigned int size, unsigned int start, const char *delims )
{
	unsigned int delimLen;
	unsigned int i;
	unsigned int j;

	delimLen = strlen( delims );
	for ( i = start; i < size; i++ )
	{
		for ( j = 0; j < delimLen; j++ )
		{
			if ( buf[i] == delims[j] )
				return &buf[i];
		}
	}
	return NULL;
}

/*
=============
SND_CsvSplitRows
=============
*/
bool SND_CsvSplitRows( const char *filename, char *buf, unsigned int size, unsigned int cols, unsigned int rows, char **cells )
{
	unsigned int r;
	char *nl;

	cells[0] = buf;
	for ( r = 1; r < rows; r++ )
	{
		nl = SND_CsvFindChar( buf, size, cells[( r - 1 ) * cols] - buf, "\n" );
		if ( !nl )
		{
			Com_PrintError( CON_CHANNEL_SOUND, "Parse error at end of %s\n", filename );
			return false;
		}
		cells[r * cols] = nl + 1;
	}
	return true;
}

/*
=============
SND_CsvSplitColumns
=============
*/
void SND_CsvSplitColumns( const char *filename, char *buf, unsigned int size, unsigned int cols, char **rowCells )
{
	unsigned int c;
	char *p;

	for ( c = 1; c < cols; c++ )
	{
		p = SND_CsvFindChar( buf, size, rowCells[c - 1] - buf, ",\n" );
		if ( !p )
			return;
		if ( *p == '\n' )
		{
			*p = '\0';
			return;
		}
		rowCells[c] = p + 1;
		*p = '\0';
	}

	p = SND_CsvFindChar( buf, size, rowCells[cols - 1] - buf, ",\n" );
	if ( !p )
		return;
	if ( *p == '\n' )
	{
		*p = '\0';
		return;
	}
	Com_PrintError( CON_CHANNEL_SOUND, "Parse error in %s too many columns \n", filename );
}

/*
=============
SND_CsvTrimCell
=============
*/
char *SND_CsvTrimCell( char *str )
{
	char c;
	int i;

	if ( !str )
		return NULL;

	for ( c = *str; c && isspace( c ); c = *++str )
		;

	for ( i = strlen( str ) - 1; i > 0; i-- )
	{
		if ( !isspace( str[i] ) )
			break;
		str[i] = '\0';
	}

	return str;
}

/*
=============
SND_CsvParse
=============
*/
static bool SND_CsvParse( const char *filename, char *src, unsigned int size, unsigned int *outCols, unsigned int *outRows, char ***outCells )
{
	unsigned int cellCount;
	char **cells;
	char *copy;
	unsigned int i;
	unsigned int r;

	SND_CsvPreprocess( src, size );
	SND_CsvCountDimensions( src, size, outCols, outRows );

	if ( !*outCols || !*outRows )
	{
		*outCells = NULL;
		return true;
	}

	cellCount = *outCols * *outRows * sizeof( char * );
	cells = (char **)Hunk_AllocInternal( cellCount + size + 1 );
	*outCells = cells;
	copy = (char *)cells + cellCount;
	memcpy( copy, src, size + 1 );

	for ( i = 0; i < *outCols * *outRows; i++ )
		cells[i] = NULL;

	if ( !SND_CsvSplitRows( filename, copy, size, *outCols, *outRows, cells ) )
	{
		*outCells = NULL;
		return false;
	}

	for ( r = 0; r < *outRows; r++ )
		SND_CsvSplitColumns( filename, copy, size, *outCols, &cells[r * *outCols] );

	for ( i = 0; i < *outCols * *outRows; i++ )
		cells[i] = SND_CsvTrimCell( cells[i] );

	return true;
}

/*
=============
SND_CsvLoadFile
=============
*/
static bool SND_CsvLoadFile( const char *filename, unsigned int *outCols, unsigned int *outRows, char ***outCells )
{
	void *fileBuf;
	int fileSize;

	fileSize = FS_ReadFile( filename, &fileBuf );
	if ( fileSize < 0 )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: unable to load file '%s'\n", filename );
		return false;
	}

	SND_CsvParse( filename, (char *)fileBuf, fileSize, outCols, outRows, outCells );
	FS_FreeFile( fileBuf );
	return true;
}

/*
=============
SND_CsvGetCell
=============
*/
static char *SND_CsvGetCell( char **table, unsigned int width, unsigned int height, unsigned int x, unsigned int y )
{
	(void)height;
	return table[y * width + x];
}

/*
=============
SND_CsvValidateCells
=============
*/
bool SND_CsvValidateCells( const char *filename, unsigned int cols, unsigned int rows, char **cells )
{
	unsigned int r;
	unsigned int c;

	for ( r = 0; r < rows; r++ )
	{
		for ( c = 0; c < cols; c++ )
		{
			if ( !cells[r * cols + c] )
			{
				Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Parse error row %d column %d of %s\n", r + 1, c + 1, filename );
				return false;
			}
		}
	}
	return true;
}

/*
=============
SND_CompareNamedEntry
=============
*/
static int __cdecl SND_CompareNamedEntry( const void *a, const void *b )
{
	const char *na = (const char *)a;
	const char *nb = (const char *)b;

	if ( na[0] )
	{
		if ( nb[0] )
			return I_strnicmp( na, nb, SND_NAME_MAX_LEN );
		return -1;
	}
	return 1;
}

/*
=============
SND_ParseCurveRow
=============
*/
static void SND_ParseCurveRow( const char *filename, char **row, SndCurveData *curve )
{
	int i;

	curve->name[0] = '\0';
	I_strncpyz( curve->name, row[0], sizeof( curve->name ) );

	for ( i = 0; i < SND_CURVE_MAX_KNOTS; i++ )
	{
		curve->knots[i][0] = (float)atof( row[2 * i + 1] );
		curve->knots[i][1] = (float)atof( row[2 * i + 2] );
		if ( i > 0 && curve->knots[i - 1][0] == curve->knots[i][0] )
		{
			curve->knotCount = i;
			break;
		}
	}

	for ( i = 1; i < curve->knotCount; i++ )
	{
		if ( curve->knots[i - 1][0] > curve->knots[i][0] )
		{
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: csv %s curve %s must have increasing x values\n", filename, curve->name );
			return;
		}
	}
}

/*
=============
SND_ParseEnumField
=============
*/
int SND_ParseEnumField( const char *token, const char *fieldName, const char **names, const char *filename )
{
	int i;

	for ( i = 0; names[i]; i++ )
	{
		if ( !I_stricmp( names[i], token ) )
			return i;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Sound alias file %s: Unknown %s '%s'; should be one of ", filename, fieldName, token );
	for ( i = 0; names[i]; i++ )
		Com_PrintError( CON_CHANNEL_SOUND, "%s%s", i ? "," : "", names[i] );
	Com_PrintError( CON_CHANNEL_SOUND, "\n" );
	return -1;
}

/*
=============
SND_ParseTableField
=============
*/
int SND_ParseTableField( const char *filename, unsigned int fieldCount, const SndCsvField *fields, const char *colName, const char *value, int rowIndex, void *outStruct )
{
	unsigned int i;
	float fval;
	int ival;
	int eval;

	for ( i = 0; i < fieldCount; i++ )
	{
		if ( !I_stricmp( fields[i].name, colName ) )
		{
			if ( !value || !value[0] )
			{
				if ( fields[i].required )
				{
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s row %d had empty required column %s", filename, rowIndex, fields[i].name );
					return -1;
				}
				return i;
			}
			switch ( fields[i].type )
			{
			case SND_FIELD_STRING:
				if ( strlen( value ) > fields[i].maxLen - 1 )
				{
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s string too long: %s (max %d) col '%s' row %d\n", filename, value, fields[i].maxLen, fields[i].name, rowIndex );
					return -1;
				}
				I_strncpyz( (char *)outStruct + fields[i].offset, value, fields[i].maxLen );
				break;

			case SND_FIELD_FLOAT:
				if ( sscanf( value, "%f", &fval ) != 1 || fval < fields[i].minVal || fval > fields[i].maxVal )
				{
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s invalid value %s [%f, %f] col '%s' row %d\n", filename, value, fields[i].minVal, fields[i].maxVal, fields[i].name, rowIndex );
					return -1;
				}
				*(float *)( (char *)outStruct + fields[i].offset ) = fval;
				break;

			case SND_FIELD_INT:
				if ( sscanf( value, "%d", &ival ) != 1 || ival < (int)fields[i].minVal || ival > (int)fields[i].maxVal )
				{
					Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s invalid value %s [%d, %d] col '%s' row %d\n", filename, value, (int)fields[i].minVal, (int)fields[i].maxVal, fields[i].name, rowIndex );
					return -1;
				}
				*(int *)( (char *)outStruct + fields[i].offset ) = ival;
				break;

			case SND_FIELD_ENUM:
				eval = SND_ParseEnumField( value, fields[i].name, fields[i].enumNames, filename );
				if ( eval < 0 )
					return -1;
				*(int *)( (char *)outStruct + fields[i].offset ) = eval;
				break;
			}
			return i;
		}
	}

	return -1;
}

/*
=============
SND_InitDefaultReverb
=============
*/
// Dead-code reconstruction (not original source)
void SND_InitDefaultReverb( SndGlobalFloatTable *reverb )
{
	reverb->name[0] = '\0';
	reverb->values[0] = -10000.0f;
	reverb->values[6] = 0.02f;
	reverb->values[8] = 0.04f;
	reverb->values[11] = 5000.0f;
}

/*
=============
SND_InitDefaultCurve
=============
*/
void SND_InitDefaultCurve( SndCurveData *curve )
{
	int i;

	curve->name[0] = '\0';
	curve->knotCount = SND_CURVE_MAX_KNOTS;
	for ( i = 0; i < SND_CURVE_MAX_KNOTS; i++ )
	{
		float x = (float)( i / 7.0 );
		curve->knots[i][0] = x;
		curve->knots[i][1] = 1.0f - x * x;
	}
}

/*
=============
SND_FindChannelMap
=============
*/
SndGlobalChannelMap *SND_FindChannelMap( SndGlobalSpeakerMap *map, int srcCount, int dstCount )
{
	int i;

	for ( i = 0; i < 4; i++ )
	{
		if ( map->channelMaps[0][i].inputChannelCount == srcCount && map->channelMaps[0][i].outputChannelCount == dstCount )
			return &map->channelMaps[0][i];
	}
	return NULL;
}

/*
=============
PackIndex_LoadObject
=============
*/
void PackIndex_LoadObject( const char *name, PackIndex *packIndex )
{
	int f;
	unsigned int len;

	FS_FOpenFileRead( name, &f );
	if ( !f )
	{
		Com_Error( ERR_DROP, "Could not open file %s", name );
		return;
	}

	len = strlen( name ) + 1;
	packIndex->name = (const char *)DB_AllocStream( len );
	I_strncpyz( (char *)packIndex->name, name, len );
	FS_Read( &packIndex->header, sizeof( PackIndexHeader ), f );
	if ( I_strncmp( (const char *)&packIndex->header, "PAK0", 4 ) )
	{
		Com_Error( ERR_DROP, "Invalid pack file %s", name );
		FS_FCloseFile( f );
		return;
	}

	packIndex->entries = (PackIndexEntry *)DB_AllocStream( packIndex->header.count * sizeof( PackIndexEntry ) );
	FS_Read( packIndex->entries, packIndex->header.count * sizeof( PackIndexEntry ), f );
	FS_FCloseFile( f );
}

/*
=============
SND_ParseTableRow
=============
*/
static void SND_ParseTableRow( const char *filename, unsigned int fieldCount, const SndCsvField *fields, unsigned int colCount, char **headerRow, int rowIndex, char **rowValues, void *outStruct, bool exactColumns )
{
	bool seen[SND_CSV_MAX_COLUMNS] = { false };
	unsigned int i;

	if ( exactColumns && colCount != fieldCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: in %s row %d has %d columns, expected %d\n", filename, rowIndex, colCount, fieldCount );
		return;
	}

	for ( i = 0; i < colCount; i++ )
	{
		const char *colName = headerRow[i];
		const char *val = rowValues[i];
		int idx = SND_ParseTableField( filename, fieldCount, fields, colName, val, rowIndex, outStruct );
		if ( idx == -1 )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s has unknown column '%s'\n", filename, colName );
		else
			seen[idx] = true;
	}

	for ( i = 0; i < fieldCount; i++ )
	{
		if ( !seen[i] && fields[i].required )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s is missing column '%s'\n", filename, fields[i].name );
	}
}

/*
=============
SND_LoadReverbs
=============
*/
bool SND_LoadReverbs( const char *filename, unsigned int maxCount, SndGlobalFloatTable *reverbs )
{
	unsigned int i;
	unsigned int cols;
	unsigned int rows;
	char **cells;

	for ( i = 0; i < maxCount; i++ )
	{
		reverbs[i].name[0] = '\0';
		reverbs[i].values[0] = -10000.0f;
		reverbs[i].values[1] = 0.0f;
		reverbs[i].values[2] = 0.0f;
		reverbs[i].values[3] = 1.0f;
		reverbs[i].values[4] = 0.5f;
		reverbs[i].values[5] = -10000.0f;
		reverbs[i].values[6] = 0.02f;
		reverbs[i].values[7] = -10000.0f;
		reverbs[i].values[8] = 0.04f;
		reverbs[i].values[9] = 100.0f;
		reverbs[i].values[10] = 100.0f;
		reverbs[i].values[11] = 5000.0f;
	}

	if ( !SND_CsvLoadFile( filename, &cols, &rows, &cells ) )
		return false;

	if ( !cols || !rows )
		return false;

	if ( !SND_CsvValidateCells( filename, cols, rows, cells ) )
		return false;

	if ( rows - 1 > maxCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Too many rooms in %s. found %d, maximum is %d\n", filename, rows - 1, maxCount );
		rows = maxCount;
	}

	for ( i = 1; i < rows; i++ )
		SND_ParseTableRow( filename, ARRAY_COUNT( g_reverbFields ), g_reverbFields, cols, cells, i, &cells[i * cols], &reverbs[i - 1], true );

	qsort( reverbs, maxCount, sizeof( SndGlobalFloatTable ), SND_CompareNamedEntry );

	for ( i = 0; i < maxCount; i++ )
	{
		if ( !I_strnicmp( "default", reverbs[i].name, sizeof( reverbs[i].name ) ) )
			return true;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s does not have a patch called 'default'\n", filename );
	return false;
}

/*
=============
SND_ParseBusRow
=============
*/
static void SND_ParseBusRow( const char *filename, unsigned int colCount, char **headerRow, int rowIndex, char **rowValues, SndGlobalIntTable *bus )
{
	bool seen[SND_CSV_MAX_COLUMNS] = { false };
	unsigned int i;

	for ( i = 0; i < colCount; i++ )
	{
		const char *colName = headerRow[i];
		const char *val = rowValues[i];
		int idx = SND_ParseTableField( filename, ARRAY_COUNT( g_busFields ), g_busFields, colName, val, rowIndex, bus );
		if ( idx == -1 )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s has unknown column '%s'\n", filename, colName );
		else
			seen[idx] = true;
	}

	for ( i = 0; i < ARRAY_COUNT( g_busFields ); i++ )
	{
		if ( !seen[i] && g_busFields[i].required )
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s is missing column '%s'\n", filename, g_busFields[i].name );
	}
}

/*
=============
SND_LoadBuses
=============
*/
static bool SND_LoadBuses( const char *filename, unsigned int maxCount, SndGlobalIntTable *buses )
{
	unsigned int i;
	unsigned int cols;
	unsigned int rows;
	char **cells;
	unsigned int validCols;

	for ( i = 0; i < maxCount; i++ )
	{
		buses[i].name[0] = '\0';
		buses[i].primaryValue = 1.0f;
		buses[i].values[0] = 70;
		buses[i].values[1] = 0;
		buses[i].values[2] = 1;
		buses[i].values[6] = 0;
		buses[i].values[3] = 0;
	}

	if ( !SND_CsvLoadFile( filename, &cols, &rows, &cells ) )
		return false;

	if ( !cols || !rows )
		return false;

	if ( rows - 1 > maxCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Too many busses in %s. found %d, maximum is %d\n", filename, rows - 1, maxCount );
		rows = maxCount;
	}

	validCols = 0;
	for ( unsigned int j = 0; j < cols && cells[j]; j++ )
		validCols++;

	for ( i = 1; i < rows; i++ )
		SND_ParseBusRow( filename, validCols, cells, i, &cells[i * cols], &buses[i - 1] );

	return true;
}

/*
=============
SND_LoadCurves
=============
*/
bool SND_LoadCurves( const char *filename, unsigned int maxCount, SndCurveData *curves )
{
	unsigned int i;
	unsigned int cols;
	unsigned int rows;
	char **cells;
	bool foundDefault;
	bool foundDefaultMin;

	for ( i = 0; i < maxCount; i++ )
		SND_InitDefaultCurve( &curves[i] );

	if ( !SND_CsvLoadFile( filename, &cols, &rows, &cells ) )
		return false;

	if ( !cols || !rows )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: empty csv %s.\n", filename );
		return false;
	}

	if ( cols != SND_CURVE_COL_COUNT )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: curve csv %s should have %d cols had %d.\n", filename, SND_CURVE_COL_COUNT, cols );
		return false;
	}

	if ( rows > maxCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Too many curves in %s. found %d, maximum is %d\n", filename, rows, maxCount );
		rows = maxCount;
	}

	if ( !SND_CsvValidateCells( filename, cols, rows, cells ) )
		return false;

	for ( i = 0; i < rows; i++ )
		SND_ParseCurveRow( filename, &cells[i * cols], &curves[i] );

	qsort( curves, maxCount, sizeof( SndCurveData ), SND_CompareNamedEntry );

	foundDefault = false;
	foundDefaultMin = false;
	for ( i = 0; i < maxCount; i++ )
	{
		if ( !I_strnicmp( "default", curves[i].name, sizeof( curves[i].name ) ) )
			foundDefault = true;
		if ( !I_strnicmp( "defaultmin", curves[i].name, sizeof( curves[i].name ) ) )
			foundDefaultMin = true;
	}

	if ( !foundDefault )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s does not have a curve called 'default'\n", filename );
		return false;
	}
	if ( !foundDefaultMin )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s does not have a curve called 'defaultmin' (default min curve)\n", filename );
		return false;
	}
	return true;
}

/*
=============
SND_LoadEffects
=============
*/
bool SND_LoadEffects( const char *filename, unsigned int maxCount, SndGlobalPan *effects )
{
	unsigned int i;
	unsigned int cols;
	unsigned int rows;
	char **cells;

	for ( i = 0; i < maxCount; i++ )
	{
		effects[i].name[0] = '\0';
		effects[i].levels[0] = 0.0f;
		effects[i].levels[1] = 0.0f;
	}

	if ( !SND_CsvLoadFile( filename, &cols, &rows, &cells ) )
		return false;

	if ( !cols || !rows )
		return false;

	if ( !SND_CsvValidateCells( filename, cols, rows, cells ) )
		return false;

	if ( rows - 1 > maxCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Too many effects in %s. found %d, maximum is %d\n", filename, rows - 1, maxCount );
		rows = maxCount;
	}

	for ( i = 1; i < rows; i++ )
		SND_ParseTableRow( filename, ARRAY_COUNT( g_effectFields ), g_effectFields, cols, cells, i, &cells[i * cols], &effects[i - 1], true );

	qsort( effects, maxCount, sizeof( SndGlobalPan ), SND_CompareNamedEntry );

	for ( i = 0; i < maxCount; i++ )
	{
		if ( !I_strnicmp( "default", effects[i].name, sizeof( effects[i].name ) ) )
			return true;
	}

	Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s does not have a patch called 'default'\n", filename );
	return false;
}

/*
=============
SND_SetMapGain
=============
*/
static void SND_SetMapGain( SndGlobalChannelMap *cm, int inCh, int outCh, float gain )
{
	cm->matrix[inCh * cm->outputChannelCount + outCh] = gain;
}

/*
=============
SND_ParseSpeakerMapEntry
=============
*/
static void SND_ParseSpeakerMapEntry( const char *filename, SndGlobalSpeakerMap *set, const char *name, unsigned int width, unsigned int height, char **table )
{
	unsigned int r;
	unsigned int d;

	(void)filename;

	set->channelMaps[0][0].inputChannelCount = 1;
	set->channelMaps[0][0].outputChannelCount = 2;
	set->channelMaps[0][1].inputChannelCount = 2;
	set->channelMaps[0][1].outputChannelCount = 2;
	set->channelMaps[1][0].inputChannelCount = 1;
	set->channelMaps[1][0].outputChannelCount = 6;
	set->channelMaps[1][1].inputChannelCount = 2;
	set->channelMaps[1][1].outputChannelCount = 6;

	for ( r = 1; r < height; r++ )
	{
		if ( !I_stricmp( name, SND_CsvGetCell( table, width, height, 0, r ) ) )
		{
			int srcCount = atoi( SND_CsvGetCell( table, width, height, 1, r ) );
			unsigned int dstCount = atoi( SND_CsvGetCell( table, width, height, 2, r ) );
			int srcChannel = atoi( SND_CsvGetCell( table, width, height, 3, r ) );
			for ( d = 0; d < dstCount; d++ )
			{
				float val = (float)atof( SND_CsvGetCell( table, width, height, 4 + d, r ) );
				SndGlobalChannelMap *cm = SND_FindChannelMap( set, srcCount, dstCount );
				SND_SetMapGain( cm, srcChannel, d, val );
			}
		}
	}
}

/*
=============
SND_InitDefaultSpeakerMap
=============
*/
void SND_InitDefaultSpeakerMap( SndGlobalSpeakerMap *map )
{
	map->name[0] = '\0';

	map->channelMaps[0][0].inputChannelCount = 1;
	map->channelMaps[0][0].outputChannelCount = 2;
	SND_SetMapGain( &map->channelMaps[0][0], 0, 0, 1.0f );
	SND_SetMapGain( &map->channelMaps[0][0], 0, 1, 1.0f );

	map->channelMaps[0][1].inputChannelCount = 2;
	map->channelMaps[0][1].outputChannelCount = 2;
	SND_SetMapGain( &map->channelMaps[0][1], 0, 0, 1.0f );
	SND_SetMapGain( &map->channelMaps[0][1], 0, 1, 0.0f );
	SND_SetMapGain( &map->channelMaps[0][1], 1, 0, 0.0f );
	SND_SetMapGain( &map->channelMaps[0][1], 1, 1, 1.0f );

	map->channelMaps[1][0].inputChannelCount = 1;
	map->channelMaps[1][0].outputChannelCount = 6;
	SND_SetMapGain( &map->channelMaps[1][0], 0, 0, 1.0f );
	SND_SetMapGain( &map->channelMaps[1][0], 0, 1, 1.0f );
	SND_SetMapGain( &map->channelMaps[1][0], 0, 2, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][0], 0, 3, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][0], 0, 4, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][0], 0, 5, 0.0f );

	map->channelMaps[1][1].inputChannelCount = 2;
	map->channelMaps[1][1].outputChannelCount = 6;
	SND_SetMapGain( &map->channelMaps[1][1], 0, 0, 1.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 0, 1, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 0, 2, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 0, 3, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 0, 4, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 0, 5, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 0, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 1, 1.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 2, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 3, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 4, 0.0f );
	SND_SetMapGain( &map->channelMaps[1][1], 1, 5, 0.0f );
}

/*
=============
SND_LoadSpeakerMaps
=============
*/
bool SND_LoadSpeakerMaps( const char *filename, unsigned int maxCount, SndGlobalSpeakerMap *maps )
{
	unsigned int i;
	unsigned int cols;
	unsigned int rows;
	char **cells;
	bool foundDefault;
	unsigned int r;

	for ( i = 0; i < maxCount; i++ )
		SND_InitDefaultSpeakerMap( &maps[i] );

	if ( !SND_CsvLoadFile( filename, &cols, &rows, &cells ) )
		return false;

	if ( !cols || !rows )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: empty csv %s.\n", filename );
		return false;
	}

	if ( cols != SND_SPEAKERMAP_COL_COUNT )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: csv %s should have %d cols had %d.\n", filename, SND_SPEAKERMAP_COL_COUNT, cols );
		return false;
	}

	for ( i = 0; i < SND_SPEAKERMAP_COL_COUNT; i++ )
	{
		if ( !cells[i] || I_stricmp( g_speakerMapColumnNames[i], cells[i] ) )
		{
			Com_PrintError( CON_CHANNEL_SOUND, "ERROR: csv %s col %d must be %s not %s\n", filename, i, g_speakerMapColumnNames[i], cells[i] ? cells[i] : "null" );
			return false;
		}
	}

	if ( rows > SND_SPEAKERMAP_ROWS_PER_MAP * maxCount )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: Too many maps in %s. found %d, maximum is %d\n", filename, rows, maxCount );
		rows = SND_SPEAKERMAP_ROWS_PER_MAP * maxCount;
	}

	if ( !SND_CsvValidateCells( filename, SND_SPEAKERMAP_COL_COUNT, rows, cells ) )
		return false;

	foundDefault = false;
	for ( r = 1; r < rows; r++ )
	{
		const char *mapName = cells[r * SND_SPEAKERMAP_COL_COUNT];
		bool alreadyLoaded = false;

		for ( i = 0; i < maxCount; i++ )
		{
			if ( !I_stricmp( maps[i].name, mapName ) )
			{
				alreadyLoaded = true;
				break;
			}
		}

		if ( !alreadyLoaded )
		{
			for ( i = 0; i < maxCount; i++ )
			{
				if ( !maps[i].name[0] )
				{
					strcpy( maps[i].name, mapName );
					SND_ParseSpeakerMapEntry( filename, &maps[i], mapName, SND_SPEAKERMAP_COL_COUNT, rows, cells );
					if ( !I_stricmp( mapName, "default" ) )
						foundDefault = true;
					break;
				}
			}
		}
	}

	if ( !foundDefault )
	{
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: %s must have a default entry\n", filename );
		return false;
	}

	qsort( maps, maxCount, sizeof( SndGlobalSpeakerMap ), SND_CompareNamedEntry );
	return true;
}

/*
=============
SND_LoadDriverGlobals
=============
*/
void SND_LoadDriverGlobals( SndDriverGlobals *globals )
{
	memset( globals, 0, sizeof( SndDriverGlobals ) );
	globals->name = "singleton";

	if ( !SND_LoadReverbs( "soundaliases/globals/reverb.csv", SND_MAX_REVERBS, globals->volumes ) )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: reverb failed to load\n" );
	if ( !SND_LoadBuses( "soundaliases/globals/bus.csv", SND_MAX_BUSES, globals->groups ) )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: buses failed to load\n" );
	if ( !SND_LoadCurves( "soundaliases/globals/curves.csv", SND_MAX_CURVES, globals->curves ) )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: curves failed to load\n" );
	if ( !SND_LoadSpeakerMaps( "soundaliases/globals/speakermap.csv", SND_MAX_SPEAKERMAPS, globals->speakerMaps ) )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: speaker maps failed to load\n" );
	if ( !SND_LoadEffects( "soundaliases/globals/effects.csv", SND_MAX_EFFECTS, globals->pans ) )
		Com_PrintError( CON_CHANNEL_SOUND, "ERROR: effects failed to load\n" );
}

// Dead-code reconstruction (not original source)
struct SndCurveKnotGuard
{
	SndCurveData *curve;
	int savedKnotCount;

	explicit SndCurveKnotGuard( SndCurveData *target, int tempKnotCount )
		: curve( target ), savedKnotCount( target ? target->knotCount : 0 )
	{
		if ( curve )
			curve->knotCount = tempKnotCount;
	}

	~SndCurveKnotGuard()
	{
		if ( curve )
			curve->knotCount = savedKnotCount;
	}
};

// Dead-code reconstruction (not original source)
struct SndPackHeaderFlagGuard
{
	PackIndexHeader *header;
	unsigned int flagBits;

	explicit SndPackHeaderFlagGuard( PackIndexHeader *target, unsigned int mask )
		: header( target ), flagBits( mask )
	{
		if ( header )
			header->flags |= mask;
	}

	~SndPackHeaderFlagGuard()
	{
		if ( header )
			header->flags &= ~flagBits;
	}
};

/*
=============
SND_ValidateCurveWithPackFlags
=============
*/
// Dead-code reconstruction (not original source)
int SND_ValidateCurveWithPackFlags( SndCurveData *curve, PackIndexHeader *header, int tempKnots, int (*validateFn)( SndCurveData *, PackIndexHeader * ) )
{
	SndCurveKnotGuard knotGuard( curve, tempKnots );
	int check0 = validateFn( curve, header );
	if ( check0 < 0 )
		return -1;
	SndPackHeaderFlagGuard flagGuard( header, 0x8u );
	int check1 = validateFn( curve, header );
	return check1 + ( curve ? curve->knotCount : 0 );
}

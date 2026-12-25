/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef Q_SHARED_H
#define Q_SHARED_H
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "../../common/q_shared.h"
enum errorParm_t
{
	ERR_FATAL = 0,
	ERR_DROP = 1,
	ERR_SERVERDISCONNECT = 2,
	ERR_DISCONNECT = 3,
	ERR_SCRIPT = 4,
	ERR_SCRIPT_DROP = 5,
	ERR_LOCALIZATION = 6,
	ERR_MAPLOADERRORSUMMARY = 7
};
enum
{
	CON_CHANNEL_DONT_FILTER = 0,
	CON_CHANNEL_ERROR = 1,
	CON_CHANNEL_GAMENOTIFY = 2,
	CON_CHANNEL_BOLDGAME = 3,
	CON_CHANNEL_SUBTITLE = 4,
	CON_CHANNEL_OBITUARY = 5,
	CON_CHANNEL_LOGFILEONLY = 6,
	CON_CHANNEL_CONSOLEONLY = 7,
	CON_CHANNEL_GFX = 8,
	CON_CHANNEL_SOUND = 9,
	CON_CHANNEL_FILES = 10,
	CON_CHANNEL_DEVGUI = 11,
	CON_CHANNEL_PROFILE = 12,
	CON_CHANNEL_UI = 13,
	CON_CHANNEL_CLIENT = 14,
	CON_CHANNEL_SERVER = 15,
	CON_CHANNEL_SYSTEM = 16,
	CON_CHANNEL_PLAYERWEAP = 17,
	CON_CHANNEL_AI = 18,
	CON_CHANNEL_ANIM = 19,
	CON_CHANNEL_PHYS = 20,
	CON_CHANNEL_FX = 21,
	CON_CHANNEL_LEADERBOARDS = 22,
	CON_CHANNEL_PARSERSCRIPT = 23,
	CON_CHANNEL_SCRIPT = 24,
	CON_CHANNEL_NETWORK = 25,
	CON_BUILTIN_CHANNEL_COUNT = 26
};
#define MAX_INFO_STRING 1536
#define MAX_TOKEN_CHARS 1024
#define MAX_QPATH 64

#define DEG2RAD( a ) ( (a) * (M_PI / 180.0f) )
#define Q_IsColorString( s ) ( (s) && (s)[0] == '^' && (s)[1] && (s)[1] != '^' && (s)[1] >= '0' && (s)[1] <= '9' )
#define ARRAY_COUNT( array ) (sizeof( array ) / (sizeof( array[0] ) * (sizeof( array ) != 4 || sizeof( array[0] ) <= 4)))

struct orientation_t
{
	vec3_t origin;
	vec3_t axis[3];
};

extern const vec4_t colorBlack;
extern const vec4_t colorRed;
extern const vec4_t colorGreen;
extern const vec4_t colorLtGreen;
extern const vec4_t colorBlue;
extern const vec4_t colorLtBlue;
extern const vec4_t colorYellow;
extern const vec4_t colorLtYellow;
extern const vec4_t colorMdYellow;
extern const vec4_t colorMagenta;
extern const vec4_t colorCyan;
extern const vec4_t colorLtCyan;
extern const vec4_t colorMdCyan;
extern const vec4_t colorDkCyan;
extern const vec4_t colorWhite;
extern const vec4_t colorLtGrey;
extern const vec4_t colorMdGrey;
extern const vec4_t colorDkGrey;
extern const vec4_t colorOrange;
extern const vec4_t colorLtOrange;
extern const vec4_t colorWhiteFaded;
extern const vec4_t colorGreenFaded;
extern const vec4_t colorRedFaded;
extern const orientation_t orIdentity;

void Com_PrintWarning( int channel, const char *fmt, ... );
void Com_PrintError( int channel, const char *fmt, ... );
void Com_Printf( int channel, const char *fmt, ... );
void Com_Error( errorParm_t code, const char *fmt, ... );
int Com_sprintf( char *dest, int size, const char *fmt, ... );
void I_strncpyz( char *dest, const char *src, int destsize );
void I_strncat( char *dest, int size, const char *src );
int I_strnicmp( const char *s0, const char *s1, int n );
int I_strncmp( const char *s0, const char *s1, int n );
int I_stricmp( const char *s0, const char *s1 );
int I_strcmp( const char *s0, const char *s1 );
char *va( const char *format, ... );
const char *I_stristr( const char *s0, const char *substr );
void Com_Memset( void *dest, int val, int count );

typedef enum
{
	CSPFT_STRING,
	CSPFT_STRING_MAX_STRING_CHARS,
	CSPFT_STRING_MAX_QPATH,
	CSPFT_STRING_MAX_OSPATH,
	CSPFT_INT,
	CSPFT_QBOOLEAN,
	CSPFT_FLOAT,
	CSPFT_MILLISECONDS,
	CSPFT_NUM_BASE_FIELD_TYPES
} csParseFieldType_t;

typedef struct cspField_t
{
	const char *szName;
	int iOffset;
	int iFieldType;
} cspField_t;

int Info_Validate( const char *s );
int ParseConfigStringToStruct( unsigned char *pStruct, const cspField_t *pFieldList, const int iNumFields, const char *pszBuffer,
		const int iMaxFieldTypes, int ( *parseSpecialFieldType )( unsigned char *, const char *, const int, const int ),
		void ( *parseStrcpy )( unsigned char *, const char * ) );

typedef enum
{
	PRE_READ,			// prefetch assuming that buffer is used for reading only
	PRE_WRITE,			// prefetch assuming that buffer is used for writing only
	PRE_READ_WRITE		// prefetch assuming that buffer is used for both reading and writing
} e_prefetch;

void Com_Prefetch( const void *s, const unsigned int bytes, e_prefetch type );

/*
=============
I_strlen
=============
*/
inline unsigned int I_strlen( const char *s )
{
	return strlen( s );
}

int LittleLong_Util( int value );
int CanKeepStringPointer( const char *string );
void Com_InitThreadData( int threadContext );
void OrientationConcatenate( const orientation_t *orFirst, const orientation_t *orSecond, orientation_t *out );
void ScaledOrientationPosToWorldPos( const orientation_t *orient, float scale, const vec3_t pos, vec3_t out );
void ScaledOrientationPlaneToWorldPlane( const orientation_t *orient, float scale, const vec4_t plane, vec4_t out );

__inline void Byte4SetNativeColor( unsigned char color[4], unsigned char r, unsigned char g, unsigned char b, unsigned char a ) {
	unsigned int packed = ( r << 16 ) | ( g << 8 ) | b | ( a << 24 );
	*(unsigned int *)color = packed;
}

#endif

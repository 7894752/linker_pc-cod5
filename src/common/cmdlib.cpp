/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#ifdef WIN32
#include <direct.h>
#endif
#include "cmdlib.h"
#include "../src/universal/assertive.h"
#include "../src/universal/q_shared.h"

#define PATHSEPERATOR   '/'
#define MEM_BLOCKSIZE   4096
#define BASEDIRNAME     "maps"

typedef void (PFN_ERR)( const char *pFormat, va_list args );
typedef void (PFN_PRINTF)( const char *pFormat, va_list args );
typedef void (PFN_ERR_NUM)( int nErr, const char *pFormat, va_list args );
typedef void (PFN_PRINTF_NUM)( int nErr, const char *pFormat, va_list args );

PFN_ERR *g_pfnError = NULL;
PFN_PRINTF *g_pfnPrintf = NULL;
PFN_ERR_NUM *g_pfnErrorNum = NULL;
PFN_PRINTF_NUM *g_pfnPrintfNum = NULL;

void Printf( const char *pFormat, ... )
{
	if ( g_pfnPrintf )
	{
		va_list arg_ptr;
		va_start( arg_ptr, pFormat );
		g_pfnPrintf( pFormat, arg_ptr );
		va_end( arg_ptr );
	}
}

void ErrorNum( int nErr, const char *pFormat, ... )
{
	if ( g_pfnErrorNum )
	{
		va_list arg_ptr;
		va_start( arg_ptr, pFormat );
		g_pfnErrorNum( nErr, pFormat, arg_ptr );
		va_end( arg_ptr );
	}
}

void PrintfNum( int nErr, const char *pFormat, ... )
{
	if ( g_pfnPrintfNum )
	{
		va_list arg_ptr;
		va_start( arg_ptr, pFormat );
		g_pfnPrintfNum( nErr, pFormat, arg_ptr );
		va_end( arg_ptr );
	}
}

void SetErrorHandler( PFN_ERR pe )
{
	g_pfnError = pe;
}

void SetPrintfHandler( PFN_PRINTF pe )
{
	g_pfnPrintf = pe;
}

void SetErrorHandlerNum( PFN_ERR_NUM pe )
{
	g_pfnErrorNum = pe;
}

void SetPrintfHandler( PFN_PRINTF_NUM pe )
{
	g_pfnPrintfNum = pe;
}

static void *qblockmalloc( int nSize )
{
	void *b;
	int nAllocSize = nSize % MEM_BLOCKSIZE;
	if ( nAllocSize > 0 )
		nSize += MEM_BLOCKSIZE - nAllocSize;
	b = malloc( nSize );
	memset( b, 0, nSize );
	return b;
}

void *qmalloc( size_t nSize )
{
	void *b;
	b = malloc( nSize + 1 );
	memset( b, 0, nSize );
	return b;
}

int Q_filelength( FILE *f )
{
	int pos;
	int end;

	pos = ftell( f );
	fseek( f, 0, SEEK_END );
	end = ftell( f );
	fseek( f, pos, SEEK_SET );

	return end;
}

FILE *SafeOpenWrite( const char *filename )
{
	FILE *f = fopen( filename, "wb" );
	if ( !f )
		Error( "Error opening %s: %s", filename, strerror( errno ) );
	return f;
}

FILE *SafeOpenRead( const char *filename )
{
	FILE *f = fopen( filename, "rb" );
	if ( !f )
		Error( "Error opening %s: %s", filename, strerror( errno ) );
	return f;
}

void SafeRead( FILE *f, void *buffer, int count )
{
	int countRead;

	assertWithInt( count > 0, count );
	countRead = (int)fread( buffer, 1, count, f );
	if ( countRead != count )
		Error( "File read failure - read %i of %i bytes", countRead, count );
}

void SafeWrite( FILE *f, const void *buffer, int count )
{
	int countWritten;

	assertWithInt( count >= 0, count );
	countWritten = (int)fwrite( buffer, 1, count, f );
	if ( countWritten != count )
		Error( "File write failure - wrote %i of %i bytes", countWritten, count );
}

int LoadFile( const char *filename, void **bufferptr )
{
	FILE *f;
	int length;
	void *buffer;

	*bufferptr = NULL;
	if ( filename == NULL || strlen( filename ) == 0 )
		return -1;

	f = fopen( filename, "rb" );
	if ( !f )
		return -1;

	length = Q_filelength( f );
	buffer = qblockmalloc( length + 1 );
	((char *)buffer)[length] = 0;
	if ( length )
		SafeRead( f, buffer, length );
	fclose( f );

	*bufferptr = buffer;
	return length;
}

int LoadFileNoCrash( const char *filename, void **bufferptr )
{
	FILE *f;
	int length;
	void *buffer;

	f = fopen( filename, "rb" );
	if ( !f )
		return -1;
	length = Q_filelength( f );
	buffer = qmalloc( length + 1 );
	((char *)buffer)[length] = 0;
	SafeRead( f, buffer, length );
	fclose( f );

	*bufferptr = buffer;
	return length;
}

void SaveFile( const char *filename, void *buffer, int count )
{
	FILE *f;

	f = SafeOpenWrite( filename );
	SafeWrite( f, buffer, count );
	fclose( f );
}

void DefaultExtension( char *path, const char *extension )
{
	char *src;

	src = path + strlen( path ) - 1;
	while ( *src != PATHSEPERATOR && src != path )
	{
		if ( *src == '.' )
			return;
		src--;
	}
	strcat( path, extension );
}

void DefaultPath( char *path, char *basepath )
{
	char temp[128];

	if ( path[0] == PATHSEPERATOR )
		return;
	strcpy( temp, path );
	strcpy( path, basepath );
	strcat( path, temp );
}

void StripFilename( char *path )
{
	int length;

	length = I_strlen( path ) - 1;
	while ( length > 0 && path[length] != PATHSEPERATOR )
		length--;
	path[length] = 0;
}

void StripExtension( char *path )
{
	int length;

	length = I_strlen( path ) - 1;
	while ( length > 0 && path[length] != '.' )
	{
		length--;
		if ( path[length] == '/' )
			return;
	}
	if ( length )
		path[length] = 0;
}

void ExtractFilePath( const char *path, char *dest )
{
	const char *src;

	src = path + strlen( path ) - 1;
	while ( src != path && *(src - 1) != PATHSEPERATOR )
		src--;
	memcpy( dest, path, src - path );
	dest[src - path] = 0;
}

void ExtractFileName( const char *path, char *dest )
{
	const char *src;

	src = path + strlen( path ) - 1;
	while ( src != path && *(src - 1) != '/' && *(src - 1) != '\\' )
		src--;
	while ( *src )
		*dest++ = *src++;
	*dest = 0;
}

void ExtractFileBase( const char *path, char *dest )
{
	const char *src;

	src = path + strlen( path ) - 1;
	while ( src != path && *(src - 1) != '/' && *(src - 1) != '\\' )
		src--;
	while ( *src && *src != '.' )
		*dest++ = *src++;
	*dest = 0;
}

void ExtractFileExtension( const char *path, char *dest )
{
	const char *src;

	src = path + strlen( path ) - 1;
	while ( src != path && *(src - 1) != '.' )
		src--;
	if ( src == path )
	{
		*dest = 0;
		return;
	}
	strcpy( dest, src );
}

void ConvertDOSToUnixName( char *dst, const char *src )
{
	while ( *src )
	{
		*dst = ( *src == '\\' ) ? '/' : *src;
		dst++;
		src++;
	}
	*dst = 0;
}

void ConvertUnixToDOSName( char *dst, const char *src )
{
	while ( *src )
	{
		*dst = ( *src == '/' ) ? '\\' : *src;
		dst++;
		src++;
	}
	*dst = 0;
}

char *StrDup( char *pStr )
{
	if ( pStr )
		return strcpy( new char[strlen( pStr ) + 1], pStr );
	return NULL;
}

char *StrDup( const char *pStr )
{
	if ( pStr )
		return strcpy( new char[strlen( pStr ) + 1], pStr );
	return NULL;
}

extern "C" {
void Q_getwd( char *out );
qboolean verbose = qfalse;
char installDir[1024];
// Dead-code reconstruction (not original source)
int myargc;
char **myargv;
}

void qprintf( const char *format, ... )
{
	va_list argptr;

	if ( !verbose )
		return;

	va_start( argptr, format );
	vprintf( format, argptr );
	va_end( argptr );
}

void _printf( const char *format, ... )
{
	va_list argptr;
	char text[4096];

	va_start( argptr, format );
	vsprintf( text, format, argptr );
	va_end( argptr );
	printf( text );
	fflush( stdout );
}

static const char *PreviousFolder( const char *path, const char *pos )
{
	assert( path );
	if ( !pos )
		return NULL;
	assert( pos >= path );
	assert( *pos == '\0' || pos == path || pos[-1] == '/' );
	if ( pos == path )
		return NULL;
	do
	{
		pos--;
	} while ( pos != path && pos[-1] != '/' );
	return pos;
}

void ReplaceDirectoryInPath( char *path, const char *find, const char *replace )
{
	char temp[1024];
	int subLen;
	int pos;
	char *c;
	char *end;

	subLen = I_strlen( find );
	for ( c = path + strlen( path ) - 1; c != path; c-- )
	{
		if ( !I_strnicmp( c, find, subLen ) )
		{
			end = c + subLen;
			while ( *end && *end != '/' && *end != '\\' )
				end++;
			memset( temp, 0, sizeof( temp ) );
			strncpy( temp, path, c - path );
			strcat( temp, replace );
			strcat( temp, end );
			for ( pos = 0; pos < (int)strlen( installDir ); pos++ )
			{
				if ( temp[pos] == '\\' )
					temp[pos] = '/';
			}
			strcpy( path, temp );
		}
	}
}

char *ExpandArg( const char *path )
{
	static char full[1024];

	if ( path[0] != '/' && path[0] != '\\' && path[1] != ':' )
	{
		Q_getwd( full );
		strcat( full, path );
	}
	else
		strcpy( full, path );
	return full;
}

char *ExpandPath( const char *path )
{
	static char full[1024];

	if ( !installDir[0] )
		Error( "ExpandPath called without install dir set" );
	if ( path[0] == '/' || path[0] == '\\' || path[1] != ':' )
	{
		sprintf( full, "%s%s", installDir, path );
		return full;
	}
	strcpy( full, path );
	return full;
}

double I_FloatTime( void )
{
	static unsigned long sys_timeBase;
	unsigned long t;

	if ( !sys_timeBase )
		sys_timeBase = timeGetTime();
	t = timeGetTime() - sys_timeBase;
	return t * 0.001;
}

void Q_getwd( char *out )
{
	int i = 0;

#ifdef WIN32
	_getcwd( out, 256 );
	strcat( out, "\\" );
#else
	getcwd( out, 256 );
	strcat( out, "/" );
#endif
	while ( out[i] != 0 )
	{
		if ( out[i] == '\\' )
			out[i] = '/';
		i++;
	}
}

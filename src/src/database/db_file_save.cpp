/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include <stdio.h>
#include <string.h>
#include "../../third_party/zlib-1.1.4/zlib.h"
#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "db_file.h"

#define DB_DEFLATE_BUF_SIZE 4096
#define DB_FASTFILE_VERSION 387
#define DB_FASTFILE_ALIGN 32

extern bool g_compress;

void Sys_Mkdir( const char *path );
void Com_Printf( int channel, const char *fmt, ... );
void Com_PrintError( int channel, const char *fmt, ... );
void DB_AuthSave_Init( FILE *f, bool isSecure, const char *fastfileName );
void DB_AuthSave_WriteData( const unsigned char *data, unsigned int size );
void DB_AuthSave_Finish();
void Save_uintEndian( unsigned int *var, unsigned int *out );

/*
=============
DB_Deflate
=============
*/
static void DB_Deflate( z_stream *stream, int flush )
{
	unsigned char outBuf[DB_DEFLATE_BUF_SIZE];
	int err;

	for ( ;; )
	{
		stream->next_out = outBuf;
		stream->avail_out = sizeof( outBuf );
		err = deflate( stream, flush );
		assert( (err == Z_OK) || (err == Z_STREAM_END) );
		DB_AuthSave_WriteData( outBuf, sizeof( outBuf ) - stream->avail_out );
		if ( flush == Z_NO_FLUSH )
		{
			if ( !stream->avail_in )
				break;
		}
		else if ( flush == Z_FINISH )
		{
			if ( err == Z_STREAM_END )
				break;
			assert( !stream->avail_out );
		}
		else
		{
			assertFail( "not handled" );
		}
	}
}

/*
=============
DB_SaveCompressed
=============
*/
static void DB_SaveCompressed( FILE *f, const XFile *file, const unsigned char *buf, int size, int level )
{
	z_stream stream;
	int err;

	stream.zalloc = NULL;
	stream.zfree = NULL;
	stream.opaque = NULL;
	err = deflateInit( &stream, level );
	assert( err == Z_OK );
	stream.next_in = (Bytef *)file;
	stream.avail_in = sizeof( *file );
	DB_Deflate( &stream, Z_NO_FLUSH );
	stream.next_in = (Bytef *)buf;
	stream.avail_in = size;
	DB_Deflate( &stream, Z_FINISH );
	err = deflateEnd( &stream );
	assert( err == Z_OK );
}

/*
=============
DB_SaveXFile
=============
*/
void DB_SaveXFile( const char *filename, const XBlock *blocks, const unsigned char *buf, int size, int externalSize, bool isSigned )
{
	const char *src;
	char *dst;
	char name[1024];
	char path[1024];
	FILE *f;
	XFile file;
	unsigned int version;
	int i;
	int curPos;
	int pad;

	src = filename + strlen( filename ) - 1;
	while ( src != filename && src[-1] != '\\' && src[-1] != '/' )
		--src;
	I_strncpyz( name, src, sizeof( name ) );
	for ( dst = name; *dst && *dst != '.'; ++dst )
		;
	*dst = '\0';
	assert( src - filename <= sizeof( path ) );
	I_strncpyz( path, filename, src - filename );
	Sys_Mkdir( path );
	f = fopen( filename, "wb" );
	if ( !f )
	{
		Com_PrintError( CON_CHANNEL_SYSTEM, "ERROR: Failed to open '%s' for write.\n", filename );
		return;
	}

	memset( &file, 0, sizeof( file ) );
	file.size = size;
	Save_uintEndian( NULL, &file.size );
	file.externalSize = externalSize;
	Save_uintEndian( NULL, &file.externalSize );
	for ( i = 0; i < MAX_XFILE_COUNT; ++i )
	{
		file.blockSize[i] = blocks[i].size;
		Save_uintEndian( NULL, &file.blockSize[i] );
	}

	fwrite( isSigned ? "IWff0100" : "IWffu100", 8, 1, f );
	version = DB_FASTFILE_VERSION;
	Save_uintEndian( NULL, &version );
	fwrite( &version, 4, 1, f );

	DB_AuthSave_Init( f, isSigned, name );
	Com_Printf( CON_CHANNEL_FILES, "size=%d %s", size, g_compress ? "(best compression)\n" : "(fast compression)\n" );
	DB_SaveCompressed( f, &file, buf, size, g_compress ? Z_BEST_COMPRESSION : Z_BEST_SPEED );
	DB_AuthSave_Finish();

	fseek( f, 0, SEEK_END );
	curPos = ftell( f );
	pad = ((curPos + (DB_FASTFILE_ALIGN - 1)) & ~(DB_FASTFILE_ALIGN - 1)) - curPos;
	while ( pad-- )
		fputc( 0, f );
	fclose( f );
}

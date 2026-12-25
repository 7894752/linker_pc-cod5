/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/universal/q_shared.h"
#include "db_auth.h"
#include "tomcrypt.h"

#define DB_AUTH_CHUNKSIZE 0x2000
#define DB_AUTH_CHUNKS_PER_GROUP 256
#define DB_AUTH_MAX_GROUPS 244
#define DB_AUTH_SALT_LEN 8
#define DB_AUTH_INIT_CHUNK_CAPACITY 4096
#define DB_AUTH_RAND_SEED 0x23A70FB4u

struct DB_AuthHash
{
	unsigned char bytes[32];
};

struct DB_AuthSubHeader
{
	char fastfileName[32];
	unsigned int reserved;
	DB_AuthHash masterBlockHashes[DB_AUTH_MAX_GROUPS];
};

struct DB_AuthHeader
{
	char magic[8];
	unsigned int reserved;
	DB_AuthHash subheaderHash;
	unsigned char signature[256];
	DB_AuthSubHeader subheader;
};

struct DB_AuthSaveState
{
	FILE *f;
	bool enabled;
	long headerFilePos;
	unsigned int chunksInGroup;
	DB_AuthHash *chunkHashes;
	unsigned int chunkHashCapacity;
	unsigned int chunkHashCount;
	char fastfileName[32];
	unsigned int copyBufferEnd;
	unsigned char copyBuffer[DB_AUTH_CHUNKSIZE];
};

static DB_AuthSaveState g_authSave;

/*
=============
DB_AuthLoad_HashChunk
=============
*/
// Dead-code reconstruction (not original source)
void DB_AuthLoad_HashChunk( const unsigned char *chunkData, unsigned int chunkSize, DB_AuthHash *outHash )
{
	hash_state md;

	sha256_init( &md );
	sha256_process( &md, chunkData, chunkSize );
	sha256_done( &md, outHash->bytes );
}

/*
=============
DB_AuthLoadPrivateKey
=============
*/
static bool DB_AuthLoadPrivateKey( rsa_key *key )
{
	FILE *f;
	unsigned int keySize;
	unsigned char *keyData;
	size_t freadResult;
	int result;

	f = fopen( "linker_key.dat", "rb" );
	if ( !f )
		return false;
	fseek( f, 0, SEEK_END );
	keySize = ftell( f );
	fseek( f, 0, SEEK_SET );
	keyData = (unsigned char *)malloc( keySize );
#line 649
	assert( keyData );
	freadResult = fread( keyData, keySize, 1, f );
	assert( freadResult == 1 );
	fclose( f );
	result = rsa_import( keyData, keySize, key );
	assert( result == CRYPT_OK );
	free( keyData );
	return true;
}

/*
=============
DB_AuthSignHash
=============
*/
static void DB_AuthSignHash( const DB_AuthHash *hash, unsigned char *signature )
{
	int prngIndex;
	int hashIndex;
	rsa_key key;
	unsigned long sigLen;
	prng_state prng;
	int result;

	prngIndex = find_prng( "sprng" );
#line 673
	assert( prngIndex != -1 );
	hashIndex = find_hash( "sha256" );
#line 676
	assert( hashIndex != -1 );
	if ( !DB_AuthLoadPrivateKey( &key ) )
	{
		Com_Printf( CON_CHANNEL_SYSTEM, "ERROR! No key file; get one.\n" );
		exit( -1 );
	}
	sigLen = 256;
	result = rsa_sign_hash_ex( hash->bytes, sizeof( hash->bytes ), signature, &sigLen, LTC_LTC_PKCS_1_PSS, &prng, prngIndex, hashIndex, DB_AUTH_SALT_LEN, &key );
#line 702
	assert( result == CRYPT_OK );
	rsa_free( &key );
}

/*
=============
DB_AuthWriteChunk
=============
*/
static void DB_AuthWriteChunk( const void *src, unsigned int size, DB_AuthHash *outHash )
{
	unsigned char buf[DB_AUTH_CHUNKSIZE];
	unsigned int i;

	for ( i = size; i != DB_AUTH_CHUNKSIZE; ++i )
		buf[i] = (unsigned char)(rand() >> 8);
	memcpy( buf, src, size );
	fwrite( buf, DB_AUTH_CHUNKSIZE, 1, g_authSave.f );
	if ( outHash )
	{
		hash_state md;

		sha256_init( &md );
		sha256_process( &md, buf, DB_AUTH_CHUNKSIZE );
		sha256_done( &md, outHash->bytes );
	}
}

/*
=============
DB_AuthFlushChunk
=============
*/
static void DB_AuthFlushChunk( void )
{
#line 726
	assert( g_authSave.f );
	if ( !g_authSave.chunksInGroup )
		fseek( g_authSave.f, DB_AUTH_CHUNKSIZE, SEEK_CUR );
	g_authSave.chunksInGroup = (g_authSave.chunksInGroup + 1) % DB_AUTH_CHUNKS_PER_GROUP;
	if ( g_authSave.chunkHashCount == g_authSave.chunkHashCapacity )
	{
		g_authSave.chunkHashCapacity *= 2;
		g_authSave.chunkHashes = (DB_AuthHash *)realloc( g_authSave.chunkHashes, g_authSave.chunkHashCapacity * sizeof( DB_AuthHash ) );
#line 737
		assert( g_authSave.chunkHashes );
	}
	DB_AuthWriteChunk( g_authSave.copyBuffer, g_authSave.copyBufferEnd, &g_authSave.chunkHashes[g_authSave.chunkHashCount] );
	++g_authSave.chunkHashCount;
	g_authSave.copyBufferEnd = 0;
}

/*
=============
DB_AuthSave_Init
=============
*/
void DB_AuthSave_Init( FILE *f, bool enabled, const char *fastfileName )
{
	memset( &g_authSave, 0, sizeof( g_authSave ) );
	g_authSave.enabled = enabled;
	g_authSave.f = f;
	if ( enabled )
	{
		srand( DB_AUTH_RAND_SEED );
		g_authSave.headerFilePos = ftell( g_authSave.f );
#line 760
		assert( g_authSave.chunksInGroup == 0 );
		assert( g_authSave.copyBufferEnd == 0 );
		assert( g_authSave.chunkHashCount == 0 );
		g_authSave.chunkHashCapacity = DB_AUTH_INIT_CHUNK_CAPACITY;
		g_authSave.chunkHashes = (DB_AuthHash *)malloc( g_authSave.chunkHashCapacity * sizeof( DB_AuthHash ) );
		fseek( g_authSave.f, DB_AUTH_CHUNKSIZE, SEEK_CUR );
		I_strncpyz( g_authSave.fastfileName, fastfileName, sizeof( g_authSave.fastfileName ) );
		ltc_mp = ltm_desc;
		register_hash( &sha256_desc );
		register_prng( &sprng_desc );
	}
}

/*
=============
DB_AuthSave_WriteData
=============
*/
void DB_AuthSave_WriteData( const unsigned char *src, unsigned int size )
{
	unsigned int toCopy;

	if ( !g_authSave.enabled )
	{
		fwrite( src, size, 1, g_authSave.f );
		return;
	}
	while ( size > 0 )
	{
#line 790
		assert( g_authSave.copyBufferEnd < DB_AUTH_CHUNKSIZE );
		toCopy = DB_AUTH_CHUNKSIZE - g_authSave.copyBufferEnd;
		if ( (int)size < (int)toCopy )
			toCopy = size;
		memcpy( &g_authSave.copyBuffer[g_authSave.copyBufferEnd], src, toCopy );
		size -= toCopy;
		src += toCopy;
		g_authSave.copyBufferEnd += toCopy;
		if ( g_authSave.copyBufferEnd == DB_AUTH_CHUNKSIZE )
		{
			DB_AuthFlushChunk();
#line 802
			assert( g_authSave.copyBufferEnd == 0 );
		}
	}
}

/*
=============
DB_AuthSave_Finish
=============
*/
void DB_AuthSave_Finish( void )
{
	DB_AuthHeader header;
	unsigned int groupCount;
	unsigned int groupIter;
	unsigned int chunksInGroup;
	unsigned int i;
	hash_state md;
	long endFilePos;

#line 818
	assert( g_authSave.f );
	if ( !g_authSave.enabled )
	{
		memset( &g_authSave, 0, sizeof( g_authSave ) );
		return;
	}
	DB_AuthFlushChunk();
#line 828
	assert( g_authSave.copyBufferEnd == 0 );
	memset( &header, 0, sizeof( header ) );
	memcpy( header.magic, "IWffs100", 8 );
	header.subheader.reserved = 0;
	I_strncpyz( header.subheader.fastfileName, g_authSave.fastfileName, sizeof( header.subheader.fastfileName ) );
	groupCount = (g_authSave.chunkHashCount + DB_AUTH_CHUNKS_PER_GROUP - 1) / DB_AUTH_CHUNKS_PER_GROUP;
#line 840
	assert( groupCount <= DB_AUTH_MAX_GROUPS );
	assert( groupCount <= ARRAY_COUNT(header.subheader.masterBlockHashes) );
	for ( groupIter = 0; groupIter != groupCount; ++groupIter )
	{
		if ( groupIter == groupCount - 1 )
			chunksInGroup = g_authSave.chunkHashCount - groupIter * DB_AUTH_CHUNKS_PER_GROUP;
		else
			chunksInGroup = DB_AUTH_CHUNKS_PER_GROUP;
#line 855
		assert( groupIter * DB_AUTH_CHUNKS_PER_GROUP + chunksInGroup <= g_authSave.chunkHashCount );
		DB_AuthHash *hashes = &g_authSave.chunkHashes[groupIter * DB_AUTH_CHUNKS_PER_GROUP];
		fseek( g_authSave.f, g_authSave.headerFilePos + DB_AUTH_CHUNKSIZE + groupIter * (DB_AUTH_CHUNKS_PER_GROUP + 1) * DB_AUTH_CHUNKSIZE, SEEK_SET );
		DB_AuthWriteChunk( hashes, chunksInGroup * sizeof( DB_AuthHash ), &header.subheader.masterBlockHashes[groupIter] );
	}
	for ( ; groupIter != DB_AUTH_MAX_GROUPS; ++groupIter )
	{
		for ( i = 0; i != sizeof( DB_AuthHash ); ++i )
			header.subheader.masterBlockHashes[groupIter].bytes[i] = (unsigned char)(rand() >> 8);
	}
	sha256_init( &md );
	sha256_process( &md, (const unsigned char *)&header.subheader, sizeof( header.subheader ) );
	sha256_done( &md, header.subheaderHash.bytes );
	DB_AuthSignHash( &header.subheaderHash, header.signature );
	endFilePos = ftell( g_authSave.f );
	fseek( g_authSave.f, g_authSave.headerFilePos, SEEK_SET );
	DB_AuthWriteChunk( &header, sizeof( header ), NULL );
	fseek( g_authSave.f, endFilePos, SEEK_SET );
	free( g_authSave.chunkHashes );
	memset( &g_authSave, 0, sizeof( g_authSave ) );
	ltc_mp = ltm_desc;
	unregister_hash( &sha256_desc );
	unregister_prng( &sprng_desc );
}

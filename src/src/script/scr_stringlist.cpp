/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <ctype.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "scr_stringlist.h"
#include "../universal/assertive.h"

enum { HASH_TABLE_SIZE = STRINGLIST_SIZE, SL_FORMAT_BUFFER_CAPACITY = 128, MAX_LOWERCASE_STRING = 8192, SCR_SYS_GAME = 1 };
enum { SL_USER_GAME = 1, SL_USER_TEMP = 2, SL_USER_XZONE = 4 };
#define MT_TYPE_TEMP 7
#define SL_ADJUST_REF_COUNT(refString, delta) (int)((refString)->data += (delta))

static scrStringGlob_t scrStringGlob = { 0 };
int marker_scr_stringlist = 0;
bool Sys_IsMainThread( void );
void SL_RemoveRefToString( unsigned int stringValue );

static RefString *GetRefString( unsigned int stringValue )
{
	iassert( stringValue );
	iassert( stringValue * MT_NODE_SIZE < MT_SIZE );
	return (RefString *)( scrMemTreePub.mt_buffer + MT_NODE_SIZE * stringValue );
}

static RefString *GetRefString( const char *str )
{
	iassert( str >= scrMemTreePub.mt_buffer && str < scrMemTreePub.mt_buffer + MT_SIZE );
	return (RefString *)( str - offsetof(RefString, str) );
}

const char *SL_ConvertToString( unsigned int stringValue )
{
	return stringValue ? GetRefString( stringValue )->str : NULL;
}

const char *SL_ConvertToStringSafe( unsigned int stringValue )
{
	return stringValue ? GetRefString( stringValue )->str : "(NULL)";
}

const char *SL_DebugConvertToString( unsigned int stringValue )
{
	RefString *refStr;
	const char *str;
	int len;
	int i;

	if ( !stringValue )
		return "<NULL>";
	refStr = GetRefString( stringValue );
	len = ( refStr->byteLen - 1 ) & 0xFF;
	str = refStr->str;
	if ( str[len] )
		goto fail;
	for ( i = 0; i < len; ++i )
	{
		if ( !isprint( (unsigned char)str[i] ) )
			goto fail;
	}
	return str;
fail:
	return "<BINARY>";
}

static int SL_GetRefStringLen( RefString *refString )
{
	int len;

	for ( len = ( refString->byteLen - 1 ) & 0xFF; refString->str[len]; len += 256 )
		;
	return len;
}

int SL_GetStringLen( unsigned int stringValue )
{
	iassert( stringValue );
	return SL_GetRefStringLen( GetRefString( stringValue ) );
}

static unsigned int SL_ConvertFromRefString( RefString *refString )
{
	return ( (char *)refString - scrMemTreePub.mt_buffer ) / MT_NODE_SIZE;
}

static unsigned int GetHashCode( const char *str, unsigned int len )
{
	unsigned int hash;

	if ( len < 256 )
	{
		hash = 0;
		while ( len )
		{
			hash = 31 * hash + *str++;
			--len;
		}
		return hash % ( HASH_TABLE_SIZE - 1 ) + 1;
	}
	return (len >> 2) % ( HASH_TABLE_SIZE - 1 ) + 1;
}

/*
=============
SL_Init
=============
*/
void SL_Init( void )
{
	unsigned int hash;
	unsigned int prev;
	HashEntry *entry;

	iassert( !scrStringGlob.inited );
	MT_Init();
	iassert( Sys_IsMainThread() );
	scrStringGlob.hashTable[0].status_next = 0;
	prev = 0;
	for ( hash = 1; hash < HASH_TABLE_SIZE; hash++ )
	{
		iassert( !(hash & HASH_STAT_MASK) );
		entry = &scrStringGlob.hashTable[hash];
		entry->status_next = 0;
		scrStringGlob.hashTable[prev].status_next |= hash;
		entry->u.prev = prev;
		prev = hash;
	}
	iassert( !(scrStringGlob.hashTable[prev].status_next & HASH_NEXT_MASK) );
	scrStringGlob.hashTable[0].u.prev = prev;
	scrStringGlob.inited = true;
}

/*
=============
SL_TransferSystem
=============
*/
void SL_TransferSystem( unsigned int from, unsigned int to )
{
	unsigned int hash;
	HashEntry *entry;
	RefString *refStr;

	iassert( from );
	iassert( to );
	iassert( Sys_IsMainThread() );
	for ( hash = 1; hash < HASH_TABLE_SIZE; hash++ )
	{
		entry = &scrStringGlob.hashTable[hash];
		if ( entry->status_next & HASH_STAT_MASK )
		{
			refStr = GetRefString( entry->u.str );
			if ( refStr->user & from )
				refStr->user = (refStr->user & ~from) | to;
		}
	}
}

extern "C" unsigned int SL_GetUser( unsigned int stringValue )
{
	return GetRefString( stringValue )->user;
}

void SL_Shutdown( void )
{
	if ( scrStringGlob.inited )
		scrStringGlob.inited = false;
}

/*
=============
FindStringOfSize
=============
*/
static unsigned int FindStringOfSize( const char *str, unsigned int len )
{
	unsigned int hash;
	HashEntry *entry;
	RefString *refStr;
	unsigned int stringValue;
	unsigned int prev;
	unsigned int index;
	HashEntry *newEntry;
	unsigned int byteLen;

	iassert( str );
	hash = GetHashCode( str, len );
	entry = &scrStringGlob.hashTable[hash];
	iassert( Sys_IsMainThread() );
	if ( (entry->status_next & HASH_STAT_MASK) == HASH_STAT_HEAD )
	{
		byteLen = (unsigned char)len;
		refStr = GetRefString( entry->u.str );
		if ( refStr->byteLen == byteLen && !memcmp( refStr->str, str, len ) )
		{
			iassert( (entry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
			stringValue = entry->u.str;
			iassert( refStr->str == SL_ConvertToString( stringValue ) );
			return stringValue;
		}
		prev = hash;
		index = entry->status_next & HASH_NEXT_MASK;
		for ( newEntry = &scrStringGlob.hashTable[index]; newEntry != entry; newEntry = &scrStringGlob.hashTable[index] )
		{
			iassert( (newEntry->status_next & HASH_STAT_MASK) == HASH_STAT_MOVABLE );
			refStr = GetRefString( newEntry->u.str );
			if ( refStr->byteLen == byteLen && !memcmp( refStr->str, str, len ) )
			{
				scrStringGlob.hashTable[prev].status_next = (scrStringGlob.hashTable[prev].status_next & HASH_STAT_MASK) | (newEntry->status_next & HASH_NEXT_MASK);
				newEntry->status_next = (newEntry->status_next & HASH_STAT_MASK) | (entry->status_next & HASH_NEXT_MASK);
				entry->status_next = (entry->status_next & HASH_STAT_MASK) | index;
				stringValue = newEntry->u.str;
				newEntry->u.str = entry->u.str;
				entry->u.str = stringValue;
				iassert( (newEntry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
				iassert( (entry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
				iassert( refStr->str == SL_ConvertToString( stringValue ) );
				return stringValue;
			}
			prev = index;
			index = newEntry->status_next & HASH_NEXT_MASK;
		}
	}
	return 0;
}

unsigned int SL_FindLowercaseString( const char *str )
{
	char lowercase[MAX_LOWERCASE_STRING];
	int len;
	int i;

	len = strlen( str ) + 1;
	if ( len > MAX_LOWERCASE_STRING )
		return 0;
	for ( i = 0; i < len; ++i )
		lowercase[i] = tolower( str[i] );
	return FindStringOfSize( lowercase, len );
}

static void SL_AddUserInternal( RefString *refStr, unsigned int user )
{
	if ( !(refStr->user & user) )
	{
		refStr->data |= user << 16;
		SL_ADJUST_REF_COUNT( refStr, 1 );
	}
}

/*
=============
SL_GetStringOfSize
=============
*/
extern "C" unsigned int SL_GetStringOfSize( const char *str, unsigned int user, unsigned int len, int type )
{
	unsigned int hash;
	HashEntry *entry;
	RefString *refStr;
	unsigned int stringValue;
	unsigned int prev;
	unsigned int index;
	HashEntry *newEntry;
	unsigned int newIndex;
	unsigned int next;
	unsigned int newNext;
	unsigned int byteLen;

	iassert( str );
	hash = GetHashCode( str, len );
	entry = &scrStringGlob.hashTable[hash];
	byteLen = (unsigned char)len;
	iassert( Sys_IsMainThread() );
	if ( (entry->status_next & HASH_STAT_MASK) == HASH_STAT_HEAD )
	{
		refStr = GetRefString( entry->u.str );
		if ( refStr->byteLen == byteLen && !memcmp( &refStr->str[0], str, len ) )
		{
			SL_AddUserInternal( refStr, user );
			iassert( (entry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
			stringValue = entry->u.str;
			iassert( refStr->str == SL_ConvertToString( stringValue ) );
			return stringValue;
		}
		prev = hash;
		index = entry->status_next & HASH_NEXT_MASK;
		for ( newEntry = &scrStringGlob.hashTable[index]; newEntry != entry; newEntry = &scrStringGlob.hashTable[index] )
		{
			iassert( (newEntry->status_next & HASH_STAT_MASK) == HASH_STAT_MOVABLE );
			refStr = GetRefString( newEntry->u.str );
			if ( refStr->byteLen == byteLen && !memcmp( &refStr->str[0], str, len ) )
			{
				scrStringGlob.hashTable[prev].status_next = (scrStringGlob.hashTable[prev].status_next & HASH_STAT_MASK) | (newEntry->status_next & HASH_NEXT_MASK);
				newEntry->status_next = (newEntry->status_next & HASH_STAT_MASK) | (entry->status_next & HASH_NEXT_MASK);
				entry->status_next = (entry->status_next & HASH_STAT_MASK) | index;
				stringValue = newEntry->u.str;
				newEntry->u.str = entry->u.str;
				entry->u.str = stringValue;
				SL_AddUserInternal( refStr, user );
				iassert( (newEntry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
				iassert( (entry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
				iassert( refStr->str == SL_ConvertToString( stringValue ) );
				return stringValue;
			}
			prev = index;
			index = newEntry->status_next & HASH_NEXT_MASK;
		}
		newIndex = scrStringGlob.hashTable[0].status_next;
		if ( !newIndex )
			Com_Error( ERR_DROP, "exceeded maximum number of script strings (increase STRINGLIST_SIZE)\n" );
		stringValue = MT_AllocIndex( len + offsetof(RefString, str), type );
		newEntry = &scrStringGlob.hashTable[newIndex];
		iassert( (newEntry->status_next & HASH_STAT_MASK) == HASH_STAT_FREE );
		next = newEntry->status_next & HASH_NEXT_MASK;
		scrStringGlob.hashTable[0].status_next = next;
		scrStringGlob.hashTable[next].u.prev = 0;
		newEntry->status_next = (entry->status_next & HASH_NEXT_MASK) | HASH_STAT_MOVABLE;
		entry->status_next = (entry->status_next & HASH_STAT_MASK) | (newIndex & HASH_NEXT_MASK);
		newEntry->u.str = entry->u.str;
	}
	else
	{
		if ( (entry->status_next & HASH_STAT_MASK) == HASH_STAT_FREE )
		{
			stringValue = MT_AllocIndex( len + offsetof(RefString, str), type );
			prev = entry->u.prev;
			next = entry->status_next & HASH_NEXT_MASK;
			scrStringGlob.hashTable[prev].status_next = (scrStringGlob.hashTable[prev].status_next & HASH_STAT_MASK) | next;
			scrStringGlob.hashTable[next].u.prev = prev;
		}
		else
		{
			iassert( (entry->status_next & HASH_STAT_MASK) == HASH_STAT_MOVABLE );
			next = entry->status_next & HASH_NEXT_MASK;
			for ( prev = next; (scrStringGlob.hashTable[prev].status_next & HASH_NEXT_MASK) != hash;
				  prev = scrStringGlob.hashTable[prev].status_next & HASH_NEXT_MASK )
				;
			iassert( prev );
			newIndex = scrStringGlob.hashTable[0].status_next;
			if ( !newIndex )
				Com_Error( ERR_DROP, "exceeded maximum number of script strings\n" );
			stringValue = MT_AllocIndex( len + offsetof(RefString, str), type );
			newEntry = &scrStringGlob.hashTable[newIndex];
			iassert( (newEntry->status_next & HASH_STAT_MASK) == HASH_STAT_FREE );
			newNext = newEntry->status_next & HASH_NEXT_MASK;
			scrStringGlob.hashTable[0].status_next = newNext;
			scrStringGlob.hashTable[newNext].u.prev = 0;
			scrStringGlob.hashTable[prev].status_next = (scrStringGlob.hashTable[prev].status_next & HASH_STAT_MASK) | newIndex;
			newEntry->status_next = next | HASH_STAT_MOVABLE;
			newEntry->u.str = entry->u.str;
		}
		iassert( !(hash & HASH_STAT_MASK) );
		entry->status_next = hash | HASH_STAT_HEAD;
	}

	iassert( stringValue );
	entry->u.str = stringValue;
	refStr = GetRefString( stringValue );
	memcpy( refStr->str, str, len );
	refStr->user = user;
	iassert( refStr->user == user );
	refStr->refCount = 1;
	refStr->byteLen = byteLen;
	iassert( (entry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
	iassert( refStr->str == SL_ConvertToString( stringValue ) );
	return stringValue;
}

extern "C" unsigned int SL_GetString_( const char *str, unsigned int user, int type )
{
	return SL_GetStringOfSize( str, user, strlen( str ) + 1, type );
}

unsigned int SL_GetString( const char *str, unsigned int user )
{
	return SL_GetString_( str, user, MT_TYPE_EXTERNAL );
}

static unsigned int GetLowercaseStringOfSize( const char *str, unsigned int user, unsigned int len, int type )
{
	char newStr[MAX_LOWERCASE_STRING];
	unsigned int i;

	if ( len > sizeof(newStr) )
	{
		Com_Error( ERR_DROP, "max string length exceeded: \"%s\"", str );
		return 0;
	}
	for ( i = 0; i < len; i++ )
		newStr[i] = tolower( str[i] );
	return SL_GetStringOfSize( newStr, user, len, type );
}

unsigned int SL_GetLowercaseString_( const char *str, unsigned int user, int type )
{
	return GetLowercaseStringOfSize( str, user, strlen( str ) + 1, type );
}

unsigned int SL_GetLowercaseString( const char *str, unsigned int user )
{
	return SL_GetLowercaseString_( str, user, MT_TYPE_EXTERNAL );
}

void SL_AddRefToString( unsigned int stringValue )
{
	RefString *refStr;

	refStr = GetRefString( stringValue );
	SL_ADJUST_REF_COUNT( refStr, 1 );
}

extern "C" void SL_TransferRefToUser( unsigned int stringValue, unsigned int user )
{
	RefString *refStr;

	refStr = GetRefString( stringValue );
	if ( refStr->user & user )
	{
		SL_ADJUST_REF_COUNT( refStr, -1 );
	}
	else
	{
		refStr->data |= user << 16;
	}
}

/*
=============
SL_FreeString
=============
*/
static void SL_FreeString( unsigned int stringValue, RefString *refStr, unsigned int len )
{
	HashEntry *entry;
	HashEntry *newEntry;
	unsigned int index;
	unsigned int newIndex;
	unsigned int newNext;
	unsigned int prev;
	char *str;

	str = refStr->str;
	index = GetHashCode( str, len );
	entry = &scrStringGlob.hashTable[index];
	iassert( Sys_IsMainThread() );
	iassert( !refStr->refCount );
	MT_FreeIndex( stringValue, len + offsetof(RefString, str) );
	newIndex = entry->status_next & HASH_NEXT_MASK;
	newEntry = &scrStringGlob.hashTable[newIndex];
	if ( entry->u.str == stringValue )
	{
		if ( newEntry != entry )
		{
			entry->status_next = (newEntry->status_next & HASH_NEXT_MASK) | HASH_STAT_HEAD;
			entry->u.str = newEntry->u.str;
			scrStringGlob.nextFreeEntry = entry;
		}
		else
		{
			newEntry = entry;
			newIndex = index;
		}
	}
	else
	{
		prev = index;
		for ( ;; )
		{
			iassert( newEntry != entry );
			iassert( (newEntry->status_next & HASH_STAT_MASK) == HASH_STAT_MOVABLE );
			if ( newEntry->u.str == stringValue )
				break;
			prev = newIndex;
			newIndex = newEntry->status_next & HASH_NEXT_MASK;
			newEntry = &scrStringGlob.hashTable[newIndex];
		}
		scrStringGlob.hashTable[prev].status_next = (scrStringGlob.hashTable[prev].status_next & HASH_STAT_MASK) | (newEntry->status_next & HASH_NEXT_MASK);
	}
	iassert( (newEntry->status_next & HASH_STAT_MASK) != HASH_STAT_FREE );
	newNext = scrStringGlob.hashTable[0].status_next;
	iassert( (newNext & HASH_STAT_MASK) == HASH_STAT_FREE );
	newEntry->status_next = newNext;
	newEntry->u.prev = 0;
	scrStringGlob.hashTable[newNext].u.prev = newIndex;
	scrStringGlob.hashTable[0].status_next = newIndex;
}

extern "C" void SL_AddUser( unsigned int stringValue, unsigned int user )
{
	SL_AddUserInternal( GetRefString( stringValue ), user );
}

unsigned int SL_FindString( const char *str )
{
	return FindStringOfSize( str, strlen( str ) + 1 );
}

void SL_RemoveRefToStringOfSize( unsigned int stringValue, unsigned int len )
{
	RefString *refStr;

	refStr = GetRefString( stringValue );
	if ( !(SL_ADJUST_REF_COUNT( refStr, -1 ) & 0xFFFF) )
		SL_FreeString( stringValue, refStr, len );
}

unsigned int SL_GetStringForFloat( float f )
{
	char tempString[SL_FORMAT_BUFFER_CAPACITY];

	sprintf( tempString, "%g", f );
	return SL_GetString_( tempString, 0, MT_TYPE_SCRIPT_STRING );
}

unsigned int SL_GetStringForInt( int i )
{
	char tempString[SL_FORMAT_BUFFER_CAPACITY];

	sprintf( tempString, "%i", i );
	return SL_GetString_( tempString, 0, MT_TYPE_SCRIPT_STRING );
}

unsigned int SL_GetStringForVector( const float *v )
{
	char tempString[SL_FORMAT_BUFFER_CAPACITY];

	sprintf( tempString, "(%g, %g, %g)", v[0], v[1], v[2] );
	return SL_GetString_( tempString, 0, MT_TYPE_SCRIPT_STRING );
}

/*
=============
SL_ShutdownSystem
=============
*/
void SL_ShutdownSystem( unsigned int user )
{
	unsigned int hash;
	HashEntry *entry;
	RefString *refStr;

	iassert( user );
	iassert( Sys_IsMainThread() );
	for ( hash = 1; hash < HASH_TABLE_SIZE; hash++ )
	{
		for ( ;; )
		{
			entry = &scrStringGlob.hashTable[hash];
			if ( !(entry->status_next & HASH_STAT_MASK) )
				break;
			refStr = GetRefString( entry->u.str );
			if ( !(refStr->user & user) )
				break;
			refStr->user &= ~user;
			scrStringGlob.nextFreeEntry = NULL;
			SL_RemoveRefToString( entry->u.str );
			if ( !scrStringGlob.nextFreeEntry )
				break;
		}
	}
}

void Scr_ShutdownGameStrings( void )
{
	SL_ShutdownSystem( SL_USER_GAME );
}

/*
=============
SL_ConvertToLowercase
=============
*/
extern "C" unsigned int SL_ConvertToLowercase( unsigned int stringValue, unsigned int user, int type )
{
	char newStr[MAX_LOWERCASE_STRING];
	unsigned int len;
	unsigned int i;
	const char *str;
	unsigned int newStringValue;

	len = SL_GetStringLen( stringValue ) + 1;
	if ( len > sizeof(newStr) )
		return stringValue;
	str = SL_ConvertToString( stringValue );
	for ( i = 0; i < len; i++ )
		newStr[i] = tolower( str[i] );
	newStringValue = SL_GetStringOfSize( newStr, user, len, type );
	SL_RemoveRefToString( stringValue );
	return newStringValue;
}

unsigned int SL_ConvertFromString( const char *str )
{
	iassert( str );
	return SL_ConvertFromRefString( GetRefString( str ) );
}

/*
=============
CreateCanonicalFilename
=============
*/
static void CreateCanonicalFilename( char *newFilename, const char *filename, int count )
{
	unsigned int c;

	iassert( count );
	do
	{
		do
		{
			c = *filename++;
		} while ( c == '\\' || c == '/' );
		while ( c >= ' ' )
		{
			*newFilename++ = tolower( c );
			if ( !--count )
				Com_Error( ERR_DROP, "Filename '%s' exceeds maximum length of %d", filename, count );
			if ( c == '/' )
				break;
			c = *filename++;
			if ( c == '\\' )
				c = '/';
		}
	} while ( c );
	*newFilename = '\0';
}

int SL_IsLowercaseString( unsigned int stringValue )
{
	const char *str;

	iassert( stringValue );
	str = SL_ConvertToString( stringValue );
	for ( ; *str; str++ )
	{
		if ( *str != (char)tolower( *str ) )
			return 0;
	}
	return 1;
}

void SL_RemoveRefToString( unsigned int stringValue )
{
	RefString *refStr = GetRefString( stringValue );
	unsigned int len = SL_GetRefStringLen( refStr ) + 1;
	SL_RemoveRefToStringOfSize( stringValue, len );
}

unsigned int Scr_CreateCanonicalFilename( const char *filename )
{
	char newFilename[1024];

	CreateCanonicalFilename( newFilename, filename, sizeof(newFilename) );
	return SL_GetString_( newFilename, 0, MT_TYPE_TEMP );
}

void Scr_SetStringFromCharString( unsigned short *to, const char *from )
{
	if ( *to )
		SL_RemoveRefToString( *to );
	*to = SL_GetString( from, 0 );
}

unsigned int Scr_AllocString( const char *str, int sys )
{
	iassert( sys == SCR_SYS_GAME );
	return SL_GetString( str, SL_USER_GAME );
}

void Scr_SetString( unsigned short *to, unsigned int from )
{
	if ( from )
		SL_AddRefToString( from );
	if ( *to )
		SL_RemoveRefToString( *to );
	*to = from;
}


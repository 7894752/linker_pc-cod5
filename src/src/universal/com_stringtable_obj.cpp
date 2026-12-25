/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <string.h>
#include "q_shared.h"
#include "q_parse.h"

#define STRINGTABLE_MAX_CELLS 4096

const char *Com_LoadRawTextFile( const char *fullpath );
void Com_UnloadRawTextFile( const char *filebuf );
void *DB_AllocStream( int size );
int Com_GetArgCountOnLine( const char **data_p );

#include "com_stringtable.h"

/*
=============
StringTable_ParseFileIntoCells
=============
*/
void StringTable_ParseFileIntoCells( const char *filename, StringTable *table )
{
	const char *fileBuffer;
	const char *parseBuffer;
	const char *token;
	int cellCount;
	int len;
	char *nameCopy;

	if ( !*filename )
		return;
	table->columnCount = 0;
	table->rowCount = 0;
	cellCount = 0;
	fileBuffer = Com_LoadRawTextFile( filename );
	len = strlen( filename ) + 1;
	nameCopy = (char *)DB_AllocStream( len );
	table->name = nameCopy;
	I_strncpyz( nameCopy, filename, len );
	if ( !table->values )
		table->values = (const char **)DB_AllocStream( STRINGTABLE_MAX_CELLS * sizeof( const char * ) );
	parseBuffer = fileBuffer;
	Com_BeginParseSession( filename );
	Com_SetCSV( 1 );
	for ( token = Com_Parse( &parseBuffer ); parseBuffer; token = Com_Parse( &parseBuffer ) )
	{
		if ( *token )
		{
			if ( *token != '#' )
			{
				len = strlen( token ) + 1;
				table->values[cellCount] = (const char *)DB_AllocStream( len );
				I_strncpyz( (char *)table->values[cellCount], token, len );
				cellCount++;
				if ( !table->columnCount )
					table->columnCount = Com_GetArgCountOnLine( &parseBuffer ) + 1;
				while ( cellCount % table->columnCount )
				{
					token = Com_ParseOnLine( &parseBuffer );
					len = strlen( token ) + 1;
					table->values[cellCount] = (const char *)DB_AllocStream( len );
					I_strncpyz( (char *)table->values[cellCount], token, len );
					cellCount++;
				}
				table->rowCount++;
			}
			Com_SkipRestOfLine( &parseBuffer );
		}
	}
	Com_EndParseSession();
	if ( fileBuffer )
		Com_UnloadRawTextFile( fileBuffer );
}

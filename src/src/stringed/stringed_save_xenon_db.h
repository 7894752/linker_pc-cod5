/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef STRINGED_SAVE_XENON_DB_H
#define STRINGED_SAVE_XENON_DB_H
LocalizeEntry *varLocalizeEntry;
LocalizeEntry *streamLocalizeEntry;
LocalizeEntry *outLocalizeEntry;
LocalizeEntry * *varLocalizeEntryPtr;
LocalizeEntry * *streamLocalizeEntryPtr;
LocalizeEntry * *outLocalizeEntryPtr;

static LocalizeEntry *AllocSave_LocalizeEntry();
static LocalizeEntry * *AllocSave_LocalizeEntryPtr();

void Save_LocalizeEntry( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_LOCALIZE_ENTRY, varLocalizeEntry );
	Save_Stream( atStreamStart, varLocalizeEntry, sizeof( LocalizeEntry ), (void **)&outLocalizeEntry );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varLocalizeEntry->value;
	streamXString = &streamLocalizeEntry->value;
	outXString = &outLocalizeEntry->value;
	Save_XString( false );
	varXString = &varLocalizeEntry->name;
	streamXString = &streamLocalizeEntry->name;
	outXString = &outLocalizeEntry->name;
	Save_XString( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static LocalizeEntry *AllocSave_LocalizeEntry()
{
	return reinterpret_cast< LocalizeEntry * >( DB_AllocStreamPos( 3 ) );
}

void Save_LocalizeEntryPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varLocalizeEntryPtr, sizeof( LocalizeEntry * ), (void **)&outLocalizeEntryPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varLocalizeEntryPtr )
	{
		*outLocalizeEntryPtr = reinterpret_cast< LocalizeEntry * >( DB_FindStreamData( *varLocalizeEntryPtr ) );
		assert( *outLocalizeEntryPtr != reinterpret_cast< LocalizeEntry * >( 0xFFFFFFFF ) );
		if ( !*outLocalizeEntryPtr )
		{
			*outLocalizeEntryPtr = AllocSave_LocalizeEntry();
			varLocalizeEntry = *varLocalizeEntryPtr;
			streamLocalizeEntry = *outLocalizeEntryPtr;
			DB_AddStreamData( *varLocalizeEntryPtr, DB_ConvertPointerToAlias( streamLocalizeEntryPtr, reinterpret_cast< unsigned int * >( outLocalizeEntryPtr ) ) );
			Save_LocalizeEntry( true );
		}
	}
	DB_PopStreamPos();
}

void Mark_LocalizeEntry( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLocalizeEntry, sizeof( LocalizeEntry ) );
	varXString = &varLocalizeEntry->value;
	Mark_XString( false );
	varXString = &varLocalizeEntry->name;
	Mark_XString( false );
}

void Mark_LocalizeEntryPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varLocalizeEntryPtr, sizeof( LocalizeEntry * ) );
	if ( *varLocalizeEntryPtr )
	{
		if ( !DB_FindStreamData( *varLocalizeEntryPtr ) )
		{
			varLocalizeEntry = *varLocalizeEntryPtr;
			DB_AddStreamData( *varLocalizeEntryPtr, 0xFFFFFFFF );
			Mark_LocalizeEntry( true );
		}
	}
}

static LocalizeEntry * *AllocSave_LocalizeEntryPtr()
{
	return reinterpret_cast< LocalizeEntry * * >( DB_AllocStreamPos( 3 ) );
}

#endif

/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef SND_DRIVER_XAUDIO2_SAVE_PC_DB_H
#define SND_DRIVER_XAUDIO2_SAVE_PC_DB_H
XA2Sound *varXA2Sound;
XA2Sound *streamXA2Sound;
XA2Sound *outXA2Sound;

static XA2Sound *AllocSave_XA2Sound();
static void Mark_XA2Sound( bool atStreamStart );

static void Mark_XA2Sound( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varXA2Sound, sizeof( XA2Sound ) );
	if ( varXA2Sound->data )
	{
		varbyte = varXA2Sound->data;
		DB_AddStreamData( varXA2Sound->data, 0xFFFFFFFF );
		Mark_byteArray( true, varXA2Sound->size );
	}
}

void Save_XA2Sound( bool atStreamStart )
{
	Save_Stream( atStreamStart, varXA2Sound, sizeof( XA2Sound ), (void **)&outXA2Sound );
	if ( varXA2Sound->data )
	{
		assert( !DB_FindStreamData( varXA2Sound->data ) );
		outXA2Sound->data = AllocSave_byte();
		varbyte = varXA2Sound->data;
		streambyte = outXA2Sound->data;
		DB_AddStreamPointer( varXA2Sound->data, outXA2Sound->data );
		outXA2Sound->data = reinterpret_cast< byte * >( 0xFFFFFFFF );
		Save_byteArray( true, varXA2Sound->size );
	}
	varunsigned = &varXA2Sound->size;
	streamunsigned = &streamXA2Sound->size;
	outunsigned = &outXA2Sound->size;
	Save_unsigned( false );
}

static XA2Sound *AllocSave_XA2Sound()
{
	return reinterpret_cast< XA2Sound * >( DB_AllocStreamPos( 3 ) );
}

#endif

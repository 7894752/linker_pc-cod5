/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#ifndef DB_AUTH_H
#define DB_AUTH_H

#include <stdio.h>

void DB_AuthSave_Init( FILE *f, bool isSecure, const char *fastfileName );
void DB_AuthSave_WriteData( const unsigned char *data, unsigned int size );
void DB_AuthSave_Finish( void );

#endif

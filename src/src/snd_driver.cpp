/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/
#include <new>
#include <windows.h>
#include <objbase.h>
#include <X3DAudio.h>
#include <xact3wb.h>
#include "bgame/bg_weapon_states.h"

// Dead-code reconstruction (not original source)
HRESULT SND_InitXAudio2COM( const char *regSubKey, const char *regValueName, void *outData, DWORD *outSize )
{
	HKEY hKey = NULL;
	SetErrorMode( SEM_FAILCRITICALERRORS );
	if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE, regSubKey, 0, KEY_READ, &hKey ) == ERROR_SUCCESS )
	{
		RegQueryValueExA( hKey, regValueName, NULL, NULL, (LPBYTE)outData, outSize );
		RegCloseKey( hKey );
	}
	return CoInitialize( NULL );
}

/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

void Com_InitThreadData( int threadContext );

int marker_threads = 0;
static void *g_threadValues[4] = { 0 };

void Sys_InitMainThread( void )
{
	Com_InitThreadData( 0 );
}

bool Sys_IsMainThread( void )
{
	return true;
}

void Sys_SetValue( int valueIndex, void *data )
{
	g_threadValues[valueIndex] = data;
}

void *Sys_GetValue( int valueIndex )
{
	return g_threadValues[valueIndex];
}

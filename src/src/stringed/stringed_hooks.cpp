/*
===========================================================================
linker_pc (Call of Duty: World at War) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/dvar.h"
#include "../bgame/bg_weapon_states.h"
#include "stringed_public.h"

const dvar_s *loc_warningsAsErrors;
const dvar_s *loc_warnings;
const dvar_s *loc_language;
const dvar_s *loc_forceEnglish;
const dvar_s *loc_translate;

static languageInfo_t g_languages[MAX_LANGUAGES] =
{
	{ "english", 0 },
	{ "french", 0 },
	{ "german", 0 },
	{ "italian", 0 },
	{ "spanish", 0 },
	{ "british", 0 },
	{ "russian", 0 },
	{ "polish", 0 },
	{ "korean", 0 },
	{ "taiwanese", 0 },
	{ "japanese", 0 },
	{ "chinese", 0 },
	{ "thai", 0 },
	{ "leet", 0 },
	{ "czech", 0 }
};

/*
=================
SEH_GetLanguageName
=================
*/
const char *SEH_GetLanguageName( int iLanguage )
{
	if ( iLanguage >= 0 && iLanguage < MAX_LANGUAGES )
		return g_languages[iLanguage].pszName;

	return g_languages[0].pszName;
}

/*
=================
SEH_GetLanguageIndexForName
=================
*/
int SEH_GetLanguageIndexForName( const char *pszLanguageName, int *piLanguageIndex )
{
	int i;

	for ( i = 0; i < MAX_LANGUAGES; ++i )
	{
		if ( !I_stricmp( pszLanguageName, g_languages[i].pszName ) )
		{
			*piLanguageIndex = i;
			return 1;
		}
	}

	*piLanguageIndex = 0;
	return 0;
}

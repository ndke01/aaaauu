//===== Copyright © 1996-2005, Valve Corporation, All rights reserved. ======//
//
// Purpose: 
//
// $NoKeywords: $
//===========================================================================//
#include "cbase.h"
#include "precache_register.h"
#include "tier0/platform.h"
#include "tier1/KeyValues.h"
#include "tier2/tier2.h"
#include "filesystem.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

static const char *s_pPrecacheResourceTypeName[] =
{
	"vgui_resource",
	"material",		
	"model",			
	"scriptsound",		// NOTE: This is named this way for backward compat in reading from kv files	
	"particle_system",	
	"entity",
	"decal",
	"pmaterial",
	"dependency_file",
	"game_material_decals",
	"shared",
};

//-----------------------------------------------------------------------------
// Provides callback to do actual precaching of resources
//-----------------------------------------------------------------------------
class CPrecacheHandler : public IPrecacheHandler
{
public:
	void CacheResource( PrecacheResourceType_t nType, const char *pName, bool bPrecache, int *pIndex = NULL );

private:
	void CacheResourceFile( const char *pFilename, bool bPrecache );
	void PrecacheGameMaterialDecals( bool bPrecache );
};

//-----------------------------------------------------------------------------
// Singletons
//-----------------------------------------------------------------------------
static CPrecacheRegister	s_PrecacheRegister;
CPrecacheRegister *g_pPrecacheRegister = &s_PrecacheRegister;

static CPrecacheHandler		s_PrecacheHandler;
IPrecacheHandler *g_pPrecacheHandler = &s_PrecacheHandler;

bool CPrecacheRegister::Init()
{ 
	return true; 
}

//-----------------------------------------------------------------------------
// Level startup, shutdown
//-----------------------------------------------------------------------------
void CPrecacheRegister::LevelInitPreEntity()
{
	// FIX: Проверка g_pPrecacheSystem перед разыменованием
	if ( !g_pPrecacheSystem )
	{
		Warning( "CPrecacheRegister::LevelInitPreEntity: g_pPrecacheSystem is NULL!\n" );
		return;
	}

	// FIX: Проверка g_pPrecacheHandler перед передачей
	if ( !g_pPrecacheHandler )
	{
		Warning( "CPrecacheRegister::LevelInitPreEntity: g_pPrecacheHandler is NULL!\n" );
		return;
	}

	COM_TimestampedLog( "LevelInitPreEntity - PreCache - Start" );
	g_pPrecacheSystem->Cache( g_pPrecacheHandler, GLOBAL, NULL, true );
	COM_TimestampedLog( "LevelInitPreEntity - PreCache - Finish" );

#ifdef CLIENT_DLL
	// FIX: Проверка materials перед разыменованием
	if ( !materials )
	{
		Warning( "CPrecacheRegister::LevelInitPreEntity: materials is NULL!\n" );
		return;
	}
	//FIXME: Double check this
	//Finally, force the cache of these materials
	COM_TimestampedLog( "LevelInitPreEntity - CacheUsedMaterials - Start" );
	materials->CacheUsedMaterials();
	COM_TimestampedLog( "LevelInitPreEntity - CacheUsedMaterials - Finish" );
#endif
}

void CPrecacheRegister::LevelShutdownPostEntity()
{
	// FIX: Проверка g_pPrecacheSystem перед разыменованием
	if ( !g_pPrecacheSystem )
	{
		Warning( "CPrecacheRegister::LevelShutdownPostEntity: g_pPrecacheSystem is NULL!\n" );
		return;
	}

	// FIX: Проверка g_pPrecacheHandler перед передачей
	if ( !g_pPrecacheHandler )
	{
		Warning( "CPrecacheRegister::LevelShutdownPostEntity: g_pPrecacheHandler is NULL!\n" );
		return;
	}

	g_pPrecacheSystem->UncacheAll( g_pPrecacheHandler );
}

//-----------------------------------------------------------------------------
// Purpose: Precache game-specific models & sounds
//-----------------------------------------------------------------------------
void CPrecacheHandler::CacheResourceFile( const char *pFilename, bool bPrecache )
{
	COMPILE_TIME_ASSERT( ARRAYSIZE(s_pPrecacheResourceTypeName) == PRECACHE_RESOURCE_TYPE_COUNT );

	// FIX: Проверка входных указателей
	if ( !pFilename || pFilename[0] == '\0' )
	{
		Warning( "CPrecacheHandler::CacheResourceFile: pFilename is NULL or empty!\n" );
		return;
	}

	if ( !g_pFullFileSystem )
	{
		Warning( "CPrecacheHandler::CacheResourceFile: g_pFullFileSystem is NULL!\n" );
		return;
	}

	KeyValues *pValues = new KeyValues( "ResourceFile" );

	if ( !pValues->LoadFromFile( g_pFullFileSystem, pFilename, "GAME" ) )
	{
		Warning( "Can't open %s for client precache info.\n", pFilename );
		pValues->deleteThis();
		return;
	}

	for ( KeyValues *pData = pValues->GetFirstSubKey(); pData != NULL; pData = pData->GetNextKey() )
	{
		const char *pszType = pData->GetName();
		const char *pszFile = pData->GetString();

		// FIX: Дополнительная NULL-проверка перед Q_strlen
		if ( !pszType || !pszFile || Q_strlen( pszType ) == 0 || Q_strlen( pszFile ) == 0 )
			continue;

		bool bFoundMatch = false;
		for ( int i = 0; i < PRECACHE_RESOURCE_TYPE_COUNT; ++i )
		{
			if ( !Q_stricmp( pData->GetName(), s_pPrecacheResourceTypeName[i] ) )
			{
				CacheResource( (PrecacheResourceType_t)i, pszFile, bPrecache );
				bFoundMatch = true;
				break;
			}
		}

		if ( !bFoundMatch )
		{
			Warning( "Error in precache file \"%s\":\n", pFilename );
			Warning( "\tUnknown resource type specified \"%s\", value \"%s\"\n", pszType, pszFile );
		}
	}

	pValues->deleteThis();
}


//-----------------------------------------------------------------------------
// Precaches game material decals
//-----------------------------------------------------------------------------
void CPrecacheHandler::PrecacheGameMaterialDecals( bool bPrecache )
{
}


//-----------------------------------------------------------------------------
// Caches/uncaches resources
//-----------------------------------------------------------------------------
void CPrecacheHandler::CacheResource( PrecacheResourceType_t nType, const char *pName, 
	bool bPrecache, int *pIndex )
{
	// FIX: Проверка pName перед использованием
	if ( !pName || pName[0] == '\0' )
	{
		Warning( "CPrecacheHandler::CacheResource: pName is NULL or empty for type %d!\n", (int)nType );
		if ( pIndex )
		{
			*pIndex = 0;
		}
		return;
	}

	if ( bPrecache )
	{
		if ( pIndex )
		{
			*pIndex = 0;
		}

		switch( nType )
		{
		case VGUI_RESOURCE:
			break;

		case MATERIAL:
			PrecacheMaterial( pName ); 
			if ( pIndex )
			{
				*pIndex = GetMaterialIndex( pName );
			}
			break;

		case PARTICLE_MATERIAL:
			{
#ifdef CLIENT_DLL
				// FIX: Проверка ParticleMgr() перед разыменованием
				// Возвращаемый void* намеренно не сохраняется в int* pIndex
				// во избежание UB на 64-bit (sizeof(void*) > sizeof(int)).
				// Вызывающий код должен использовать прямой вызов ParticleMgr()->GetPMaterial()
				// если ему нужен указатель.
				if ( ParticleMgr() )
				{
					ParticleMgr()->GetPMaterial( pName );
				}
				else
				{
					Warning( "CPrecacheHandler::CacheResource: ParticleMgr() is NULL for PARTICLE_MATERIAL \"%s\"!\n", pName );
				}
#endif
				// На сервере PARTICLE_MATERIAL не используется
			}
			break;

		case GAME_MATERIAL_DECALS:
			PrecacheGameMaterialDecals( bPrecache );
			break;

		case DECAL:
			{
				int nIndex = UTIL_PrecacheDecal( pName, true );
				if ( pIndex )
				{
					*pIndex = nIndex;
				}
			}
			break;

		case MODEL:
			{
				int nIndex = CBaseEntity::PrecacheModel( pName );
				if ( pIndex )
				{
					*pIndex = nIndex;
				}
			}
			break;

		case GAMESOUND:
			{
				int nIndex = CBaseEntity::PrecacheScriptSound( pName );
				if ( pIndex )
				{
					*pIndex = nIndex;
				}
			}
			break;

		case PARTICLE_SYSTEM:
			PrecacheParticleSystem( pName );
			if ( pIndex )
			{
				*pIndex = GetParticleSystemIndex( pName );
			}
			break;

		case ENTITY:
			UTIL_PrecacheOther( pName );
			break;

		case SHARED:
			// FIX: Проверка g_pPrecacheSystem перед разыменованием
			if ( g_pPrecacheSystem )
			{
				g_pPrecacheSystem->Cache( this, SHARED_SYSTEM, pName, bPrecache );
			}
			else
			{
				Warning( "CPrecacheHandler::CacheResource: g_pPrecacheSystem is NULL for SHARED \"%s\"!\n", pName );
			}
			break;

		case KV_DEP_FILE:
			CacheResourceFile( pName, bPrecache );
			break;
		}
		return;
	}

	// Blat out value
	if ( pIndex )
	{
		*pIndex = 0;
	}

	switch( nType )
	{
	case VGUI_RESOURCE:
		break;
	case MATERIAL:
		break;
	case MODEL:
		break;
	case GAMESOUND:
		break;
	case PARTICLE_SYSTEM:
		break;
	case ENTITY:
		break;
	case DECAL:
		break;
	case KV_DEP_FILE:
		break;
	}
}

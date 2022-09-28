//========= Copyright © 1996-2005, Valve Corporation, All rights reserved. ============//
//
// Purpose: Insert this file into all projects using the memory system
// It will cause that project to use the shader memory allocator
//
// $NoKeywords: $
//=============================================================================//


#if defined(_WIN32) && !defined(STEAM) && !defined(NO_MALLOC_OVERRIDE)

#ifdef _WIN32

#if _MSC_VER >= 1400

#define WIN_32_LEAN_AND_MEAN
#include <windows.h>
#include "tier0/memalloc.h"
#include "tier0/dbg.h"

#ifndef _X360

#include <crtdbg.h>

void *_nh_malloc_dbg( size_t nSize, int nhFlag, int nBlockUse, const char *szFileName, int nLine )
{
	return g_pMemAlloc->Alloc(nSize, szFileName, nLine);
}

void *_nh_malloc( size_t nSize, int nhFlag )
{
	return g_pMemAlloc->Alloc(nSize);
}

void *_heap_alloc_dbg( size_t nSize, int nBlockUse, const char *szFileName, int nLine )
{
	return g_pMemAlloc->Alloc(nSize, szFileName, nLine);
}

void *_heap_alloc( size_t nSize )
{
	return g_pMemAlloc->Alloc(nSize);
}

void *__cdecl _realloc_dbg( void *pMem, size_t nSize, int nBlockUse, const char *szFileName, int nLine )
{
	return g_pMemAlloc->Realloc(pMem, nSize, szFileName, nLine);
}

void *__cdecl _expand_dbg( void *pMem, size_t nSize, int nBlockUse, const char *szFileName, int nLine )
{
	Assert( 0 );
	return NULL;
}

void __cdecl _free_dbg( void *pMem, int nBlockUse )
{
	g_pMemAlloc->Free(pMem);
}

size_t __cdecl _msize_dbg( void *pMem, int nBlockUse )
{
	return g_pMemAlloc->GetSize(pMem);
}

size_t __cdecl _msize( void *pMem )
{
	return g_pMemAlloc->GetSize(pMem);
}

void *__cdecl _calloc_dbg( size_t nNum, size_t nSize, int nBlockUse, const char *szFileName, int nLine )
{
	void *pMem = g_pMemAlloc->Alloc(nSize * nNum, szFileName, nLine);
	memset(pMem, 0, nSize * nNum);
	return pMem;
}

void *__cdecl _malloc_dbg( size_t nSize, int nBlockUse, const char *szFileName, int nLine )
{
	return g_pMemAlloc->Alloc(nSize, szFileName, nLine);
}

char *_strdup_dbg( const char *pString, int nBlockUse, const char *szFileName, int nLine )
{
	if (!pString)
		return NULL;
	size_t nLen = strlen(pString) + 1;
	char *pMem = (char *)g_pMemAlloc->Alloc(nLen, szFileName, nLine);
	memcpy(pMem, pString, nLen);
	return pMem;
}

wchar_t *_wcsdup_dbg( const wchar_t *pString, int nBlockUse, const char *szFileName, int nLine )
{
	if (!pString)
		return NULL;
	size_t nLen = (wcslen(pString) + 1) * sizeof(wchar_t);
	wchar_t *pMem = (wchar_t *)g_pMemAlloc->Alloc(nLen, szFileName, nLine);
	memcpy(pMem, pString, nLen);
	return pMem;
}

#endif // _X360

void *__cdecl malloc( size_t nSize )
{
	return g_pMemAlloc->Alloc(nSize);
}

void *__cdecl realloc( void *pMem, size_t nSize )
{
	return g_pMemAlloc->Realloc(pMem, nSize);
}

void *__cdecl _recalloc( void *pMem, size_t nCount, size_t nElementSize )
{
	size_t nNewSize = nCount * nElementSize;
	void *pNewMem = g_pMemAlloc->Realloc(pMem, nNewSize);
	
	size_t nOldSize = g_pMemAlloc->GetSize(pMem);
	if (nNewSize > nOldSize)
	{
		memset((char*)pNewMem + nOldSize, 0, nNewSize - nOldSize);
	}
	
	return pNewMem;
}

void __cdecl free( void *pMem )
{
	g_pMemAlloc->Free(pMem);
}

void *__cdecl calloc( size_t nCount, size_t nElementSize )
{
	size_t nSize = nCount * nElementSize;
	void *pMem = g_pMemAlloc->Alloc(nSize);
	memset(pMem, 0, nSize);
	return pMem;
}

char *_strdup( const char *pString )
{
	if (!pString)
		return NULL;
	size_t nLen = strlen(pString) + 1;
	char *pMem = (char *)g_pMemAlloc->Alloc(nLen);
	memcpy(pMem, pString, nLen);
	return pMem;
}

wchar_t *_wcsdup( const wchar_t *pString )
{
	if (!pString)
		return NULL;
	size_t nLen = (wcslen(pString) + 1) * sizeof(wchar_t);
	wchar_t *pMem = (wchar_t *)g_pMemAlloc->Alloc(nLen);
	memcpy(pMem, pString, nLen);
	return pMem;
}

#include <tchar.h>

#ifdef _UNICODE
#define _tcsdup _wcsdup
#else
#define _tcsdup _strdup
#endif

#include <locale.h>
#include <mbctype.h>

#ifndef _STATIC_CPPLIB
#define _STATIC_CPPLIB
#endif

#ifndef __CRTDECL
#define __CRTDECL __cdecl
#endif

typedef struct threadlocaleinfostruct
{
    int refcount;
    unsigned int lc_codepage;
    unsigned int lc_collate_cp;
    unsigned long lc_handle[6];
    LC_ID lc_id[6];
    struct {
        char *locale;
        wchar_t *wlocale;
        int *refcount;
        int *wrefcount;
    } lc_category[6];
    int lc_clike;
    int mb_cur_max;
    int * lconv_intl_refcount;
    int * lconv_num_refcount;
    int * lconv_mon_refcount;
    struct lconv * lconv;
    int * ctype1_refcount;
    unsigned short * ctype1;
    const unsigned short * pctype;
    const unsigned char * pclmap;
    const unsigned char * pcumap;
    struct __lc_time_data * lc_time_curr;

} threadlocinfo, * pthreadlocinfo;

typedef struct threadmbcinfostruct {
        int refcount;
        int mbcodepage;
        int ismbcodepage;
        int mblcid;
        unsigned short mbulinfo[6];
        char mbctype[257];
        char mbcasemap[256];
} threadmbcinfo, * pthreadmbcinfo;

typedef struct localeinfo_struct
{
    pthreadlocinfo locinfo;
    pthreadmbcinfo mbcinfo;
} _locale_tstruct, *_locale_t;

#if (defined( _MSC_VER ) && _MSC_VER >= 1900)
#include <corecrt_malloc.h>
#include <malloc.h>
#else
extern "C" size_t _msize_base( void *pMem )
{
	return g_pMemAlloc->GetSize(pMem);
}

extern "C" size_t _aligned_msize_base( void *pMem, size_t align, size_t offset )
{
	return g_pMemAlloc->GetSize(pMem);
}

extern "C" void *_aligned_malloc_base( size_t size, size_t align )
{
	return g_pMemAlloc->AllocAlign(size, align);
}

extern "C" void *_aligned_realloc_base( void *ptr, size_t size, size_t align )
{
	return g_pMemAlloc->ReallocAlign(ptr, size, align);
}

extern "C" void _aligned_free_base( void *pMem )
{
	g_pMemAlloc->Free(pMem);
}

extern "C" void *_aligned_offset_malloc_base( size_t size, size_t align, size_t offset )
{
	return g_pMemAlloc->AllocAlign(size, align);
}

extern "C" void *_aligned_offset_realloc_base( void *ptr, size_t size, size_t align, size_t offset )
{
	return g_pMemAlloc->ReallocAlign(ptr, size, align);
}
#endif //_MSC_VER >= 1900

extern "C" void *__cdecl _calloc_base( size_t nCount, size_t nElementSize )
{
	size_t nSize = nCount * nElementSize;
	void *pMem = g_pMemAlloc->Alloc(nSize);
	memset(pMem, 0, nSize);
	return pMem;
}

#if (defined( _MSC_VER ) && _MSC_VER >= 1900)
#else
extern "C" void *__cdecl _malloc_base( size_t nSize )
{
	return g_pMemAlloc->Alloc(nSize);
}

extern "C" void *__cdecl _realloc_base( void *pMem, size_t nSize )
{
	return g_pMemAlloc->Realloc(pMem, nSize);
}

extern "C" void *__cdecl _recalloc_base( void *pMem, size_t nCount, size_t nElementSize )
{
	size_t nNewSize = nCount * nElementSize;
	void *pNewMem = g_pMemAlloc->Realloc(pMem, nNewSize);
	
	size_t nOldSize = g_pMemAlloc->GetSize(pMem);
	if (nNewSize > nOldSize)
	{
		memset((char*)pNewMem + nOldSize, 0, nNewSize - nOldSize);
	}
	
	return pNewMem;
}

extern "C" void __cdecl _free_base( void *pMem )
{
	g_pMemAlloc->Free(pMem);
}
#endif //_MSC_VER >= 1900

#define _setloc_struct _setlocale_nolock_struct
#define MAX_LC_LEN 64

#if _MSC_VER < 1700 // VS 10 and earlier (VS 2010 and earlier)
typedef struct _is_ctype_compatible {
        unsigned long id;
        int is_clike;
} _is_ctype_compatible;

typedef struct setloc_struct {
    char *pchLanguage;
    char *pchCountry;
    int iLocState;
    int iPrimaryLen;
    BOOL bAbbrevLanguage;
    BOOL bAbbrevCountry;
    LCID lcidLanguage;
    LCID lcidCountry;
} _setloc_struct, *_psetloc_struct;

struct _tiddata {
    unsigned long   _tid;
    uintptr_t _thandle;
    int     _terrno;
    unsigned long   _tdoserrno;
    unsigned int    _fpds;
    unsigned long   _holdrand;
    char *      _token;
    wchar_t *   _wtoken;
    unsigned char * _mtoken;
    char *      _errmsg;
    wchar_t *   _werrmsg;
    char *      _namebuf0;
    wchar_t *   _wnamebuf0;
    char *      _namebuf1;
    wchar_t *   _wnamebuf1;
    char *      _asctimebuf;
    wchar_t *   _wasctimebuf;
    void *      _gmtimebuf;
    char *      _cvtbuf;
    unsigned char _con_ch_buf[MB_LEN_MAX];
    unsigned short _ch_buf_used;
    void *      _initaddr;
    void *      _initarg;
    void *      _pxcptacttab;
    void *      _tpxcptinfoptrs;
    int         _tfpecode;
    pthreadmbcinfo  ptmbcinfo;
    pthreadlocinfo  ptlocinfo;
    int         _ownlocale;
    unsigned long   _NLG_dwCode;
    void *      _terminate;
    void *      _unexpected;
    void *      _translator;
    void *      _purecall;
    void *      _curexception;
    void *      _curcontext;
    int         _ProcessingThrow;
    void *              _curexcspec;
#if defined (_M_IA64) || defined (_M_AMD64)
    void *      _pExitContext;
    void *      _pUnwindContext;
    void *      _pFrameInfoChain;
#if defined (_WIN64)
    unsigned __int64    _ImageBase;
    unsigned __int64    _ThrowImageBase;
#else  /* defined (_WIN64) */
    unsigned __int32    _ImageBase;
    unsigned __int32    _ThrowImageBase;
#endif  /* defined (_WIN64) */
    void *      _pForeignException;
#elif defined (_M_IX86)
    void *      _pFrameInfoChain;
#endif  /* defined (_M_IX86) */
    _setloc_struct _setloc_data;

    void *      _reserved1;
    void *      _reserved2;
    void *      _reserved3;
#ifdef _M_IX86
    void *      _reserved4;
    void *      _reserved5;
#endif  /* _M_IX86 */

    int _cxxReThrow;

    unsigned long __initDomain;
};
#else // _MSC_VER >= 1700 // VS 11 (VS 2012)
struct _is_ctype_compatible {
        unsigned long id;
        int is_clike;
};
typedef struct setloc_struct {
    char *pchLanguage;
    char *pchCountry;
    int iLcidState;
    int iPrimaryLen;
    BOOL bAbbrevLanguage;
    BOOL bAbbrevCountry;
    LCID lcidLanguage;
    LCID lcidCountry;
    LC_ID       _cacheid;
    UINT        _cachecp;
    char        _cachein[MAX_LC_LEN];
    char        _cacheout[MAX_LC_LEN];
    struct _is_ctype_compatible _Lcid_c[5];
} _setloc_struct, *_psetloc_struct;

struct _tiddata {
    unsigned long   _tid;


    uintptr_t _thandle;

    int     _terrno;
    unsigned long   _tdoserrno;
    unsigned int    _fpds;
    unsigned long   _holdrand;
    char *      _token;
    wchar_t *   _wtoken;
    unsigned char * _mtoken;

    char *      _errmsg;
    wchar_t *   _werrmsg;
    char *      _namebuf0;
    wchar_t *   _wnamebuf0;
    char *      _namebuf1;
    wchar_t *   _wnamebuf1;
    char *      _asctimebuf;
    wchar_t *   _wasctimebuf;
    void *      _gmtimebuf;
    char *      _cvtbuf;
    unsigned char _con_ch_buf[MB_LEN_MAX];
    unsigned short _ch_buf_used;

    void *      _initaddr;
    void *      _initarg;

    void *      _pxcptacttab;
    void *      _tpxcptinfoptrs;
    int         _tfpecode;

    pthreadmbcinfo  ptmbcinfo;

    pthreadlocinfo  ptlocinfo;
    int         _ownlocale;

    unsigned long   _NLG_dwCode;

    void *      _terminate;
    void *      _unexpected;
    void *      _translator;
    void *      _purecall;
    void *      _curexception;
    void *      _curcontext;
    int         _ProcessingThrow;
    void *              _curexcspec;
#if defined (_M_IA64) || defined (_M_AMD64)
    void *      _pExitContext;
    void *      _pUnwindContext;
    void *      _pFrameInfoChain;
    unsigned __int64    _ImageBase;
#if defined (_M_IA64)
    unsigned __int64    _TargetGp;
#endif  /* defined (_M_IA64) */
    unsigned __int64    _ThrowImageBase;
    void *      _pForeignException;
#elif defined (_M_IX86)
    void *      _pFrameInfoChain;
#endif  /* defined (_M_IX86) */
    _setloc_struct _setloc_data;

    void *      _encode_ptr;
    void *      _decode_ptr;

    void *      _reserved1;
    void *      _reserved2;
    void *      _reserved3;

    int _cxxReThrow;

    unsigned long __initDomain;
};
#endif // _MSC_VER >= 1700 // VS 11 (VS 2012)

typedef struct _tiddata * _ptiddata;

#if (defined( _MSC_VER ) && _MSC_VER >= 1900)
//Do we need anything in here?
#else
class _LocaleUpdate
{
    _locale_tstruct localeinfo;
    _ptiddata ptd;
    bool updated;
    public:
    _LocaleUpdate(_locale_t plocinfo)
        : updated(false)
    {
		/*
        if (plocinfo == NULL)
        {
            ptd = _getptd();
            localeinfo.locinfo = ptd->ptlocinfo;
            localeinfo.mbcinfo = ptd->ptmbcinfo;

            __UPDATE_LOCALE(ptd, localeinfo.locinfo);
            __UPDATE_MBCP(ptd, localeinfo.mbcinfo);
            if (!(ptd->_ownlocale & _PER_THREAD_LOCALE_BIT))
            {
                ptd->_ownlocale |= _PER_THREAD_LOCALE_BIT;
                updated = true;
            }
        }
        else
        {
            localeinfo=*plocinfo;
        }
		*/
    }
    ~_LocaleUpdate()
    {
//        if (updated)
//	        ptd->_ownlocale = ptd->_ownlocale & ~_PER_THREAD_LOCALE_BIT;
    }
    _locale_t GetLocaleT()
    {
        return &localeinfo;
    }
};
#endif //_MSC_VER

#pragma warning(push)
#pragma warning(disable: 4483)
#if _MSC_FULL_VER >= 140050415
#define _NATIVE_STARTUP_NAMESPACE  __identifier("<CrtImplementationDetails>")
#else  /* _MSC_FULL_VER >= 140050415 */
#define _NATIVE_STARTUP_NAMESPACE __CrtImplementationDetails
#endif  /* _MSC_FULL_VER >= 140050415 */

namespace _NATIVE_STARTUP_NAMESPACE
{
    class NativeDll
    {
    private:
        static const unsigned int ProcessDetach   = 0;
        static const unsigned int ProcessAttach   = 1;
        static const unsigned int ThreadAttach    = 2;
        static const unsigned int ThreadDetach    = 3;
        static const unsigned int ProcessVerifier = 4;

    public:

        inline static bool IsInDllMain()
        {
            return false;
        }

        inline static bool IsInProcessAttach()
        {
            return false;
        }

        inline static bool IsInProcessDetach()
        {
            return false;
        }

        inline static bool IsInVcclrit()
        {
            return false;
        }

        inline static bool IsSafeForManagedCode()
        {
            if (!IsInDllMain())
            {
                return true;
            }

            if (IsInVcclrit())
            {
                return true;
            }

            return !IsInProcessAttach() && !IsInProcessDetach();
        }
    };
}
#pragma warning(pop)

#endif // _MSC_VER >= 1400

#endif // !STEAM && !NO_MALLOC_OVERRIDE

#endif // _WIN32

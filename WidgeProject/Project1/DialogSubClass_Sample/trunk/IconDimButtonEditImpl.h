#if !defined(__ICONDIMBUTTONEDITIMPL_H__INCLUDED__)
#define __ICONDIMBUTTONEDITIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "IconEditImpl.h"
#include "DimEditImpl.h"
#include "ButtonEditImpl.h"

using mhfx::CIconEditImplT;
using mhfx::CDimEditImplT;
using mhfx::CButtonEditImplT;

namespace mhfx
{

template<class T>
class CIconDimButtonEditImplT :
 public CDimEditImplT<T>,
 public CIconEditImplT<T>,
 public CButtonEditImplT<T>
{
  BEGIN_MSG_HOOK_MAP(CIconDimButtonEditImplT)
    CHAIN_MSG_HOOK_MAPS_MIXIN_BEGIN
      CHAIN_MSG_HOOK_MAP(CDimEditImplT<T>)
      CHAIN_MSG_HOOK_MAP(CIconEditImplT<T>)
      CHAIN_MSG_HOOK_MAP(CButtonEditImplT<T>)
    CHAIN_MSG_HOOK_MAPS_MIXIN_END
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CIconEditImplT<T>)

  // operations
public:

	BOOL IconDimButtonEdit_Init(HWND hWnd, HINSTANCE hInstance, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
	{
    if( !CIconEditImplT<T>::IconEdit_Init(hWnd, bDoNotHook, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    if( !CDimEditImplT<T>::DimEdit_Init(hWnd, NULL, (COLORREF)-1, TRUE/*do not hook*/, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    // only CButtonEditImplT required to schedule PostHook() to avoid PreSubclassWindow() issue in MFC
    if( !CButtonEditImplT<T>::ButtonEdit_Init(hWnd, hInstance, TRUE/*do not hook*/, bScheduledPostHookMFC) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    return TRUE;
	}
	
	HWND IconDimButtonEdit_Term()
	{
    // reverse order of subclassing performed

    CButtonEditImplT<T>::ButtonEdit_Term();

    CDimEditImplT<T>::DimEdit_Term();

    return CIconEditImplT<T>::IconEdit_Term();
	}

};  // class CIconDimButtonEditImplT : public CDimEditImplT<T>, public CIconEditImplT<T>, CButtonEditImplT<T>

} // namespace mhfx

#endif  // #if !defined(__ICONDIMBUTTONEDITIMPL_H__INCLUDED__)
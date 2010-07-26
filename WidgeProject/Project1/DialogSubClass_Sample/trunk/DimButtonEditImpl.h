#if !defined(__DIMBUTTONEDITIMPL_H__INCLUDED__)
#define __DIMBUTTONEDITIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "DimEditImpl.h"
#include "ButtonEditImpl.h"

using mhfx::CDimEditImplT;
using mhfx::CButtonEditImplT;

namespace mhfx
{

template<class T>
class CDimButtonEditImplT :
 public CDimEditImplT<T>,
 public CButtonEditImplT<T>
{
  BEGIN_MSG_HOOK_MAP(CDimButtonEditImplT)
    CHAIN_MSG_HOOK_MAPS_MIXIN_BEGIN
      CHAIN_MSG_HOOK_MAP(CButtonEditImplT<T>)
      CHAIN_MSG_HOOK_MAP(CDimEditImplT<T>)
    CHAIN_MSG_HOOK_MAPS_MIXIN_END
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CButtonEditImplT<T>)

  // operations
public:

	BOOL DimButtonEdit_Init(HWND hWnd, HINSTANCE hInstance, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
	{
    // only CButtonEditImplT required to schedule PostHook() to avoid PreSubclassWindow() issue in MFC
    if( !CButtonEditImplT<T>::ButtonEdit_Init(hWnd, hInstance, bDoNotHook, bScheduledPostHookMFC) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    if( !CDimEditImplT<T>::DimEdit_Init(hWnd, NULL, (COLORREF)-1, TRUE/*do not hook*/, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    return TRUE;
	}
	
	HWND DimButtonEdit_Term()
	{
    // reverse order of subclassing performed
    CDimEditImplT<T>::DimEdit_Term();

    return CButtonEditImplT<T>::ButtonEdit_Term();
	}

};  // class CDimButtonEditImplT : public CDimEditImplT<T>, public CIconEditImplT<T>, CButtonEditImplT<T>

} // namespace mhfx

#endif  // #if !defined(__DIMBUTTONEDITIMPL_H__INCLUDED__)
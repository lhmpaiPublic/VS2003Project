#if !defined(__ICONEDIT_WTL_H__INCLUDED__)
#define __ICONEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "IconEditImpl.h"

using mhfx::CIconEditImplT;

class CIconEdit : public CWindowImpl<CIconEdit, CEdit>, public CIconEditImplT<CIconEdit>
{
  BEGIN_MSG_MAP(CIconEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CIconEdit)
    CHAIN_MSG_HOOK_MAP(CIconEditImplT<CIconEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CIconEditImplT<CIconEdit>)

  // overrides
public:
  
	HWND Create(HWND hWndParent, RECT& rcPos, LPCTSTR szWindowName = NULL,
			DWORD dwStyle = 0, DWORD dwExStyle = 0,
			UINT nID = 0, LPVOID lpCreateParam = NULL)
	{
		CEdit wndTempEdit;
		HWND hWnd = wndTempEdit.Create(hWndParent, rcPos, szWindowName, dwStyle, dwExStyle, nID, lpCreateParam);
		wndTempEdit.Detach();

    if(hWnd)
			SubclassWindow(hWnd);

		return hWnd;
	}

	BOOL SubclassWindow(HWND hWnd)
	{
    if( !CIconEditImplT<CIconEdit>::IconEdit_Init(hWnd) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CIconEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CIconEdit, CEdit>::UnsubclassWindow(bForce);
		
    CIconEditImplT<CIconEdit>::IconEdit_Term();

    return hWnd;
	}  
};  // class CIconEdit : public CWindowImpl<CIconEdit, CEdit>, public CIconEditImplT<CIconEdit>

#endif  // #if !defined(__ICONEDIT_WTL_H__INCLUDED__)
#if !defined(__COLOREDIT_WTL_H__INCLUDED__)
#define __COLOREDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "ColorEditImpl.h"

using mhfx::CColorEditImplT;

class CColorEdit : public CWindowImpl<CColorEdit, CEdit>, public CColorEditImplT<CColorEdit>
{
  BEGIN_MSG_MAP(CColorEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CColorEdit)
    CHAIN_MSG_HOOK_MAP(CColorEditImplT<CColorEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CColorEditImplT<CColorEdit>)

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
    if( !CColorEditImplT<CColorEdit>::ColorEdit_Init(hWnd) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CColorEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CColorEdit, CEdit>::UnsubclassWindow(bForce);
		
    CColorEditImplT<CColorEdit>::ColorEdit_Term();

    return hWnd;
	}  
};  // class CColorEdit : public CWindowImpl<CColorEdit, CEdit>, public CColorEditImplT<CColorEdit>

#endif  // #if !defined(__COLOREDIT_WTL_H__INCLUDED__)
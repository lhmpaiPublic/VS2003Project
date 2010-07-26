#if !defined(__ICONDIMEDIT_WTL_H__INCLUDED__)
#define __ICONDIMEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "IconDimEditImpl.h"

using mhfx::CIconDimEditImplT;

class CIconDimEdit : public CWindowImpl<CIconDimEdit, CEdit>, public CIconDimEditImplT<CIconDimEdit>
{
  BEGIN_MSG_MAP(CIconDimEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CIconDimEdit)
    CHAIN_MSG_HOOK_MAP(CIconDimEditImplT<CIconDimEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CIconDimEditImplT<CIconDimEdit>)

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
    if( !CIconDimEditImplT<CIconDimEdit>::IconEdit_Init(hWnd, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CIconDimEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CIconDimEdit, CEdit>::UnsubclassWindow(bForce);
		
    CIconDimEditImplT<CIconDimEdit>::IconEdit_Term();

    return hWnd;
	}  
};  // class CIconDimEdit : public CWindowImpl<CIconDimEdit, CEdit>, public CDimEditImplT<CIconDimEdit>, public CIconDimEditImplT<CIconDimEdit>

#endif  // #if !defined(__ICONDIMEDIT_WTL_H__INCLUDED__)
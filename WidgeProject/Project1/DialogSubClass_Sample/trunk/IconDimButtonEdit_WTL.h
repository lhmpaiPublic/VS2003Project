#if !defined(__ICONDIMBUTTONEDIT_WTL_H__INCLUDED__)
#define __ICONDIMBUTTONEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "IconDimButtonEditImpl.h"

using mhfx::CIconDimButtonEditImplT;

class CIconDimButtonEdit : public CWindowImpl<CIconDimButtonEdit, CEdit>, public CIconDimButtonEditImplT<CIconDimButtonEdit>
{
  BEGIN_MSG_MAP(CIconDimButtonEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CIconDimButtonEdit)
    CHAIN_MSG_HOOK_MAP(CIconDimButtonEditImplT<CIconDimButtonEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CIconDimButtonEditImplT<CIconDimButtonEdit>)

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
    if( !CIconDimButtonEditImplT<CIconDimButtonEdit>::IconDimButtonEdit_Init(hWnd, _Module.GetModuleInstance() ) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CIconDimButtonEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CIconDimButtonEdit, CEdit>::UnsubclassWindow(bForce);

    CIconDimButtonEditImplT<CIconDimButtonEdit>::IconDimButtonEdit_Term();

    return hWnd;
	}
};  // class CIconDimButtonEdit : public CWindowImpl<CIconDimButtonEdit, CEdit>, public CDimEditImplT<CIconDimButtonEdit>, public CIconEditImplT<CIconDimButtonEdit>, CButtonEditImplT<CIconDimButtonEdit>

#endif  // #if !defined(__ICONDIMBUTTONEDIT_WTL_H__INCLUDED__)
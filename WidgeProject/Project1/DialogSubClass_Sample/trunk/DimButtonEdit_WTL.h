#if !defined(__DIMBUTTONEDIT_WTL_H__INCLUDED__)
#define __DIMBUTTONEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "DimButtonEditImpl.h"

using mhfx::CDimButtonEditImplT;

class CDimButtonEdit : public CWindowImpl<CDimButtonEdit, CEdit>, public CDimButtonEditImplT<CDimButtonEdit>
{
  BEGIN_MSG_MAP(CDimButtonEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CDimButtonEdit)
    CHAIN_MSG_HOOK_MAP(CDimButtonEditImplT<CDimButtonEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CDimButtonEditImplT<CDimButtonEdit>)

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
    if( !CDimButtonEditImplT<CDimButtonEdit>::DimButtonEdit_Init(hWnd, _Module.GetModuleInstance() ) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CDimButtonEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CDimButtonEdit, CEdit>::UnsubclassWindow(bForce);

    CDimButtonEditImplT<CDimButtonEdit>::DimButtonEdit_Term();

    return hWnd;
	}
};  // class CDimButtonEdit : public CWindowImpl<CDimButtonEdit, CEdit>, public CDimEditImplT<CDimButtonEdit>, public CIconEditImplT<CDimButtonEdit>, CButtonEditImplT<CDimButtonEdit>

#endif  // #if !defined(__DIMBUTTONEDIT_WTL_H__INCLUDED__)
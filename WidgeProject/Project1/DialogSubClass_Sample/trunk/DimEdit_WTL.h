#if !defined(__DIMEDIT_WTL_H__INCLUDED__)
#define __DIMEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "DimEditImpl.h"

using mhfx::CDimEditImplT;

class CDimEdit : public CWindowImpl<CDimEdit, CEdit>, public CDimEditImplT<CDimEdit>
{
  BEGIN_MSG_MAP(CDimEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CDimEdit)
    CHAIN_MSG_HOOK_MAP(CDimEditImplT<CDimEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CDimEditImplT<CDimEdit>)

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
    if( !CDimEditImplT<CDimEdit>::DimEdit_Init(hWnd) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return CWindowImpl<CDimEdit, CEdit>::SubclassWindow(hWnd);
	}
	
	HWND UnsubclassWindow(BOOL bForce = FALSE)
	{
    // reverse order of subclassing performed

		HWND hWnd = CWindowImpl<CDimEdit, CEdit>::UnsubclassWindow(bForce);
		
    CDimEditImplT<CDimEdit>::DimEdit_Term();

    return hWnd;
	}  
};  // class CDimEdit : public CWindowImpl<CDimEdit, CEdit>, public CDimEditImplT<CDimEdit>

#endif  // #if !defined(__DIMEDIT_WTL_H__INCLUDED__)
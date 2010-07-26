#if !defined(__BUTTONEDIT_WTL_H__INCLUDED__)
#define __BUTTONEDIT_WTL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "ButtonEditImpl.h"
#include "WindowSubclassImpl.h"

using mhfx::CButtonEditImplT;

class CButtonEdit : public CWindowSubclassImpl<CButtonEdit, CEdit>, public CButtonEditImplT<CButtonEdit>
{
  typedef CWindowSubclassImpl<CButtonEdit, CEdit> baseClass;

  BEGIN_MSG_MAP(CButtonEdit)
  END_MSG_MAP()

  BEGIN_MSG_HOOK_MAP(CButtonEdit)
    CHAIN_MSG_HOOK_MAP(CButtonEditImplT<CButtonEdit>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CButtonEditImplT<CButtonEdit>)

  // overrides
public:
  
  void PreSubclassWindow(HWND hWnd)
  {
    baseClass::PreSubclassWindow(hWnd);

    VERIFY( CButtonEditImplT<CButtonEdit>::ButtonEdit_Init( hWnd, _Module.GetModuleInstance() ) );
  }
};  // class CButtonEdit : public CWindowImpl<CButtonEdit, CEdit>, public CButtonEditImplT<CButtonEdit>

#endif  // #if !defined(__BUTTONEDIT_WTL_H__INCLUDED__)
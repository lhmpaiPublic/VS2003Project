/** @file ColorEditImpl.h
 *
 *	@brief  Definition of CColorEditImplT
 *
 *
 *  @ Reference
 *
 *	@author JaeWook Choi
 *	@version 1.0
 *
 *  @history
 *    1.0   - Initial Release
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__COLOREDITIMPL_H__INCLUDED__)
#define __COLOREDITIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "MessageHookEx.h"

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define CEM_SETCOLORS_MSG         _T("CEM_SETCOLORS_MSG-{24AE024C-C032-4d90-893F-8517189D35F7}")

/**************************************************************
 *                           CEM_SETCOLORS
 * Inputs:
 *      WPARAM:  (WPARAM)(COLORREF)clrText, new text color
 *      LPARAM:  (LPARAM)(COLORREF)clrBk, new background color
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      to change the colors of edit control
 **************************************************************/
DECLARE_USER_MESSAGE(CEM_SETCOLORS)

namespace mhfx
{

template <class T>
class MH_NO_VTABLE CColorEditImplT : public CMessageHookExImplT<T, CColorEditImplT>
{
  typedef CMessageHookExImplT<T, CColorEditImplT> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CColorEditImplT)
    MESSAGE_HANDLER(OCM_CTLCOLOREDIT, OnOcmCtlColorEdit)
    MESSAGE_HANDLER(CEM_SETCOLORS,  OnSetColors)
    CHAIN_MSG_HOOK_MAP(baseHookClass)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(baseHookClass)

  // data members
private:

  HBRUSH m_hBrush;
  COLORREF m_clrText;
  COLORREF m_clrBk;

  ////////////////////////////////////////////////////////////////////////////////////////////////////

public:

  // c'tor
  CColorEditImplT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete),
    m_hBrush(NULL), m_clrText(::GetSysColor(COLOR_WINDOWTEXT)), m_clrBk(::GetSysColor(COLOR_WINDOW))
  {
    m_hBrush = ::CreateSolidBrush(::GetSysColor(COLOR_WINDOW));
  }

  // d'tor
  ~CColorEditImplT()
  {
    if(m_hBrush)
      ::DeleteObject((HGDIOBJ)m_hBrush);
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
public:

  BOOL ColorEdit_Init(HWND hwndEdit, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return HookEx(hwndEdit, bDoNotHook, bScheduledPostHookMFC);
  }

  HWND ColorEdit_Term()
  {
    return UnhookEx();
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
public:

  void SetEditColors(COLORREF clrText, COLORREF clrBk)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), CEM_SETCOLORS, (WPARAM)clrText, (LPARAM)clrBk);
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
protected:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // overrides
public:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // do not allow
private:

  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
  // implementations
protected:
  
  LRESULT OnOcmCtlColorEdit(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
  {
    uMsg;
    ASSERT(OCM_CTLCOLOREDIT == uMsg);
    HDC hdc = (HDC)wParam;
    
    ::SetTextColor( hdc, m_clrText );
    ::SetBkColor( hdc, m_clrBk );
    
    return (LRESULT)m_hBrush;
  }  

  LRESULT OnSetColors(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    uMsg;
    ASSERT(CEM_SETCOLORS == uMsg);

    m_clrText = (COLORREF)wParam;
    m_clrBk = (COLORREF)lParam;

    if(NULL != m_hBrush)
      ::DeleteObject((HGDIOBJ)m_hBrush);
    m_hBrush = ::CreateSolidBrush(m_clrBk);

    return 0;
  }
 
  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
  // implementations
private:
 
};  // class MH_NO_VTABLE CColorEditImplT : public CMessageHookExImplT<T, CColorEditImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

class CColorEditImpl : public CColorEditImplT<CColorEditImpl>
{
  typedef CColorEditImplT<CColorEditImpl> baseHookClass;
  
  // c'tor
public:

  CColorEditImpl(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }

  // operations
public:

  inline BOOL ColorEdit_Init(HWND hwndEdit)
  {
    return baseHookClass::ColorEdit_Init(hwndEdit, FALSE, FALSE);
  }

  inline HWND ColorEdit_Term()
  {
    return baseHookClass::ColorEdit_Term();
  }

  // properties
public:

  inline void SetEditColors(COLORREF clrText, COLORREF clrBk)
  {
    baseHookClass::SetEditColors(clrText, clrBk);
  }

   // overrides
public:
  
};  // class CColorEditImpl : public CColorEditImplT<T>

} // namespace mhfx

#endif  // #if !defined(__COLOREDITIMPL_H__INCLUDED__)
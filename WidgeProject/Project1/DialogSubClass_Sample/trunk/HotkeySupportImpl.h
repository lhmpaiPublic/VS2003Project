/** @file HotkeySupportImpl.h
 *
 *   @brief  Definition of CHotkeySupportImplT
 *
 *
 *  @reference
 *
 *   @author JaeWook Choi
 *   @version 1.0
 *
 *   @history
 *    1.0   - Initial Release
 *
 *   <b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__HOTKEYSUPPORTIMPL_H__INCLUDED__)
#define __HOTKEYSUPPORTIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "MessageHookEx.h"
#include <malloc.h>

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define HSM_SETHOTKEY_MSG         _T("HSM_SETHOTKEY_MSG-{0617F74F-5323-46d6-A899-B7A974CFA5B3}")

/**************************************************************
 *                           HSM_SETHOTKEY
 * Inputs:
 *      WPARAM:  (WPARAM)(TCHAR)chHotkey, to set new hotkey, if it is 0 hotkey will be removed
 *      LPARAM:  ignored, 0
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      to set new hotkey
 **************************************************************/
DECLARE_USER_MESSAGE(HSM_SETHOTKEY)

namespace mhfx
{

template <class T>
class MH_NO_VTABLE CHotkeySupportImplT : public CMessageHookExImplT<T, CHotkeySupportImplT>
{
  typedef CMessageHookExImplT<T, CHotkeySupportImplT> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CHotkeySupportImplT)
    MESSAGE_HANDLER(WM_HOTKEY,        OnHotkey)
    MESSAGE_HANDLER(WM_SETTEXT,       OnSetText)
    MESSAGE_HANDLER(HSM_SETHOTKEY,    OnSetHotkey)
    CHAIN_MSG_HOOK_MAP(baseHookClass)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(baseHookClass)

  // data members
private:

  // the identifier of the hot key
	ATOM m_atomIdHotkey;

  ////////////////////////////////////////////////////////////////////////////////////////////////////

public:

  // c'tor
  CHotkeySupportImplT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
    m_atomIdHotkey = ::GlobalAddAtom(_T("mhfx::CHotkeySupportImplT-{0617F74F-5323-46d6-A899-B7A974CFA5B3}"));
  }

  // d'tor
  ~CHotkeySupportImplT()
  {
    ::GlobalDeleteAtom(m_atomIdHotkey);
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
public:

  BOOL HotkeySupport_Init(HWND hwndEdit, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return HookEx(hwndEdit, bDoNotHook, bScheduledPostHookMFC);
  }

  HWND HotkeySupport_Term()
  {
    return UnhookEx();
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
public:

  void SetHotkey(TCHAR chHotkey)
  {
    ASSERT( ::IsWindow(GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), HSM_SETHOTKEY, (WPARAM)chHotkey, 0);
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

  LRESULT OnHotkey(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    uMsg;
    ASSERT(WM_HOTKEY == uMsg);

    bHandled = FALSE; // do not eat

    ATOM atomIdHotkey = (ATOM)wParam;

    if( atomIdHotkey == m_atomIdHotkey && MOD_ALT == LOWORD(lParam) )
    {
      /*
      HWND hwndFocus = ::GetFocus();
      HWND hwndParent = ::GetParent( GetHwndHooked() );
      if( ::IsChild(hwndParent, hwndFocus) )
      */
      {
        ::SetForegroundWindow(GetHwndHooked());
        ::SetFocus( GetHwndHooked() );
      }
    }
    
    return 0;
  }

  LRESULT OnSetText(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL& bHandled)
  {
    uMsg;
    ASSERT(WM_SETTEXT == uMsg);

    bHandled = FALSE; // do not eat

    LPCTSTR lpString = (LPCTSTR)lParam;

    int nString = ::_tcslen(lpString);
    LPTSTR szString = (LPTSTR)::_alloca( (nString + 1) * sizeof(TCHAR) );
    ::_tcsncpy(szString, lpString, nString);
    szString[nString] = NULL;

    LPTSTR szAmpersand = ::_tcsrchr(szString, _T('&'));
    while(szAmpersand)
    {
      TCHAR chAmpersandPrev = *(szAmpersand - 1);
      if(_T('&') == chAmpersandPrev)
      {
        *(szAmpersand - 1) = NULL;
        szAmpersand = ::_tcsrchr(szString, _T('&'));
        continue;
      }
      else
      {
        TCHAR chHotkey = *(szAmpersand + 1);
        ::SendMessage(GetHwndHooked(), HSM_SETHOTKEY, (WPARAM)chHotkey, 0);
        break;
      }
    }
   
    return 0;
  }

  LRESULT OnSetHotkey(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
  {
    uMsg;
    ASSERT(HSM_SETHOTKEY == uMsg);

    // to unregister the existing hotkey
		::UnregisterHotKey(GetHwndHooked(), (int)m_atomIdHotkey);
		
    // to register a new hotkey
    TCHAR chHotkey = (TCHAR)wParam;
    if(0 != chHotkey)
  	  ::RegisterHotKey(GetHwndHooked(), (int)m_atomIdHotkey, MOD_ALT, LOBYTE( ::VkKeyScan(chHotkey) ) );

    return 0;
  }
 
  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // implementations
private:

};  // class MH_NO_VTABLE CHotkeySupportImplT : public CMessageHookExImplT<T, CHotkeySupportImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

class CHotkeySupportImpl : public CHotkeySupportImplT<CHotkeySupportImpl>
{
  typedef CHotkeySupportImplT<CHotkeySupportImpl> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CHotkeySupportImpl)
    CHAIN_MSG_HOOK_MAP(baseHookClass)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(baseHookClass)

  // c'tor
public:

  CHotkeySupportImpl(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }

  // operations
public:

  inline BOOL HotkeySupport_Init(HWND hwndEdit)
  {
    return baseHookClass::HotkeySupport_Init(hwndEdit, FALSE, FALSE);
  }

  inline HWND HotkeySupport_Term()
  {
    return baseHookClass::HotkeySupport_Term();
  }

  // properties
public:

  inline void SetHotkey(TCHAR chHotkey)
  {
    baseHookClass::SetHotkey(chHotkey);
  }

   // overrides
public:
};  // class CHotkeySupportImpl : public CHotkeySupportImplT<T>

} // namespace mhfx

#endif  // #if !defined(__HOTKEYSUPPORTIMPL_H__INCLUDED__)
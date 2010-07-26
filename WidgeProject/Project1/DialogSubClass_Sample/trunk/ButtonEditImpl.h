/** @file ButtonEditImpl.h
 *
 *	@brief  Definition of CButtonEditImplT
 *
 *	@author JaeWook Choi
 *	@version 1.01
 *
 *  @history
 *    1.01  - bugs are fixed
 *            changed the base class from CMessageHookImplT to CMessageHookExImplT
 *
 *    1.0   - Initial Release
 *
 *  @remark
 *          bScheduledPostHookMFC must be set in used as MFC control
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__BUTTONEDITIMPL_H__INCLUDED__)
#define __BUTTONEDITIMPL_H__INCLUDED__

#pragma once

#include "MessageHookEx.h"

using mhfx::CMessageHookImplT;
using mhfx::CMessageHookExImplT;

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp)				                      ((int)(short)LOWORD(lp))
#endif	// #ifndef GET_X_LPARAM

#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(lp)			    	                  ((int)(short)HIWORD(lp))
#endif	// #ifndef GET_Y_LPARAM

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define BEM_HIDEINBUTTON_MSG     _T("BEM_HIDEINBUTTON_MSG-{19EA00D1-D8A0-4a8c-8BDE-F6A18A0F6892}")
#define BEM_GETHWNDINBUTTON_MSG _T("BEM_GETHWNDINBUTTON_MSG-{19EA00D1-D8A0-4a8c-8BDE-F6A18A0F6892}")

/***************************************************************
*                           BEM_HIDEINBUTTON
* Inputs:
*       WPARAM: (WPARAM)(BOOL)bHide
*       LPARAM: ignored, 0
* Result: (LRESULT)0
*	      Logically void, 0, always
* Effect:
*       Request to hide/show in-button control
***************************************************************/
DECLARE_USER_MESSAGE(BEM_HIDEINBUTTON)

/***************************************************************
*                           BEM_GETHWNDINBUTTON
* Inputs:
*       WPARAM: ignored, 0
*       LPARAM: ignored, 0
* Result: (LRESULT)(HWND)hwndInButton
*       Return window handle (HWND) to in-button control
* Effect:
*       to get window handle to in-button control
***************************************************************/
DECLARE_USER_MESSAGE(BEM_GETHWNDINBUTTON)

namespace mhfx
{

template<class T>
class MH_NO_VTABLE  CButtonEditImplT : public CMessageHookExImplT<T, CButtonEditImplT>
{
  typedef CMessageHookExImplT<T, CButtonEditImplT> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CButtonEditImplT)

    MESSAGE_HANDLER(WM_CREATE,              OnCreate)
    MESSAGE_HANDLER(WM_NCHITTEST,           OnNcHitTest)
    MESSAGE_HANDLER(WM_SIZE,                OnSize)
    MESSAGE_HANDLER(WM_ENABLE,              OnEnable)
    MESSAGE_HANDLER(WM_DESTROY,             OnDestroy)
    MESSAGE_HANDLER(WM_NCPAINT,             OnNcPaint)

    MESSAGE_HANDLER(EM_SETMARGINS,          OnSetMargins)
//    MESSAGE_HANDLER(EM_SETRECT,             OnSetRect)    // removed as this message only valid for multiline edit control
//    MESSAGE_HANDLER(EM_SETRECTNP,           OnSetRectNP)  // removed as this message only valid for multiline edit control

    MESSAGE_HANDLER(BEM_HIDEINBUTTON,       OnHideInButton)
    MESSAGE_HANDLER(BEM_GETHWNDINBUTTON,    OnGetHwndInButton)

    COMMAND_CODE_HANDLER(BN_CLICKED,        OnButtonNotifyClicked)

    CHAIN_MSG_HOOK_MAP(baseHookClass)

  END_MSG_HOOK_MAP()
 
private:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  class XButtonFocusManagerHook : public CMessageHookImplT<XButtonFocusManagerHook>
  {
  public:

    // c'tor
    XButtonFocusManagerHook() : CMessageHookImplT<XButtonFocusManagerHook>(TRUE/* auto delete */) { }
    
    // operation
  public:

    inline BOOL ButtonFocusManager_Init(HWND hWnd)
    {
      return Hook(hWnd);
    }

    // overrides
  public:
    
    BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
    {
      BOOL bHandled = TRUE; // to eat it
      
      switch(uMsg)
      {
      case WM_SETFOCUS:
        {
          // to do default message handling
          lResult = SuperWindowProc(uMsg, wParam, lParam);
          
          HWND hwndEdit = ::GetParent( GetHwndHooked() );
          ASSERT(hwndEdit);
          
          ::SendMessage( hwndEdit, uMsg, wParam, lParam );
        }
      case WM_KILLFOCUS:
        {
          // to do default message handling
          lResult = SuperWindowProc(uMsg, wParam, lParam);
          
          HWND hwndEdit = ::GetParent( GetHwndHooked() );
          ASSERT(hwndEdit);
          
          // when in-button has lost the focus to other than the parent edit control
          // it redirects events to the parent edit control so that it emulate as if there is only a single control
          if( hwndEdit != reinterpret_cast<HWND>(wParam) )
            ::SendMessage( hwndEdit, uMsg, wParam, lParam );
        }
        break;
        
      default:
        bHandled = FALSE; // do not eat
        break;
      }
      
      return bHandled;
    }

  };  // class XButtonFocusManagerHook : public CMessageHookImplT<XButtonFocusManagerHook>

  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
  // data members
private:

  HWND m_hwndInButton;
  HINSTANCE m_hInstance;
  RECT m_rcInButton;
  BOOL m_bHideInButton;
  UINT m_nInButtonWidth;
  BOOL m_bSpaceReserved;
    
public:

  // c'tor
  CButtonEditImplT(BOOL bAutoDelete = FALSE)
    : baseHookClass(bAutoDelete),
    m_hwndInButton(NULL), m_hInstance(NULL),
    m_bHideInButton(FALSE), m_nInButtonWidth(3 * ::GetSystemMetrics(SM_CXVSCROLL) / 2), m_bSpaceReserved(FALSE)
  {
    ::SetRectEmpty(&m_rcInButton);
  }
  
  //properties
public:

  void HideButton(BOOL bHide)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) ); 
    ::SendMessage(GetHwndHooked(), BEM_HIDEINBUTTON, (WPARAM)bHide, 0);
  }

  HWND GetHwndInButton()
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) ); 
    return (HWND)::SendMessage(GetHwndHooked(), BEM_GETHWNDINBUTTON, 0, 0);
  }
  
  // operations
public:

  BOOL ButtonEdit_Init(HWND hWnd, HINSTANCE hInstance, BOOL doNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    if(NULL == hInstance)
      return FALSE;

    m_hInstance = hInstance;

    // to subclass
    return HookEx(hWnd, doNotHook, bScheduledPostHookMFC);
  }
  
  HWND ButtonEdit_Term()
  {
    // to unsubclass
    return UnhookEx();
  }

  // overrides
public:

  void PostHook(HWND hWnd)
  {
    if(!m_bHideInButton)
    {
      if(NULL == m_hwndInButton)
      {
        CreateInButton();
      }

      ASSERT(m_hwndInButton);

      UpdateButton();

      if(!m_bSpaceReserved)
      {
        // to reserve the space for the button
        const UINT nDefRMargin = HIWORD((DWORD)::SendMessage(hWnd, EM_GETMARGINS, 0, 0));
        //	::SendMessage(hWnd, EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin/* + m_nInButtonWidth*/));
        SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin + m_nInButtonWidth));
        m_bSpaceReserved = nDefRMargin + m_nInButtonWidth == HIWORD((DWORD)SuperWindowProc(EM_GETMARGINS, 0, 0));
      }
    }
    
    // to set WS_CLIPCHILDREN style on
    const LONG lStyle = ::GetWindowLong( hWnd, GWL_STYLE );
    ::SetWindowLong( hWnd, GWL_STYLE, lStyle | WS_CLIPCHILDREN );
  }

  void PreUnhook(HWND hWnd)
  {
    if(m_hwndInButton && ::IsWindow(m_hwndInButton))
    {
      ::DestroyWindow(m_hwndInButton);
      m_hwndInButton = NULL;
    }

    if(!m_bHideInButton)
    {
      if(m_bSpaceReserved)
      {
        m_bSpaceReserved = FALSE;
        
        // to remove the reserved space for the in-button control
        const UINT nDefRMargin = HIWORD( static_cast<DWORD>( ::SendMessage(hWnd, EM_GETMARGINS, 0, 0) ) );
        SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin - m_nInButtonWidth) );
        
        ::InvalidateRect(GetHwndHooked(), &m_rcInButton, FALSE);
      }
    }
  }

  // Implementations
protected:
  
  LRESULT OnCreate(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    ASSERT(WM_CREATE == uMsg);
    uMsg;

    bHandled = FALSE; // do not eat

    PostHook(GetHwndHooked());

    return 0;
  }

  LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & /*bHandled*/)
  {
    ASSERT(WM_NCHITTEST == uMsg);
    uMsg;
    
    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if(!m_bHideInButton && HTCLIENT == lRes)
    {
      POINT ptHit = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      ::ScreenToClient( GetHwndHooked(), &ptHit );
      
      // in-button area should not be considered as client area
      if(::PtInRect(&m_rcInButton, ptHit))
        return HTTRANSPARENT;
    }
    
    return lRes;
  }
  
  LRESULT OnSize(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_SIZE == uMsg);
    
    UpdateButton();
    
    bHandled = FALSE; // do not eat
    
    return 0;
  }

  LRESULT OnEnable(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_ENABLE == uMsg);
    
    BOOL bEnabled = static_cast<BOOL>(wParam);
    
    if( m_hwndInButton && ::IsWindow(m_hwndInButton) )
    {
      if(!bEnabled && !m_bHideInButton)
      {
        HideButton(TRUE);
        ::EnableWindow( m_hwndInButton, bEnabled );
        HideButton(FALSE);
      }
      else
        ::EnableWindow( m_hwndInButton, bEnabled );
    }
    
    bHandled = FALSE; // do not eat
    
    return 0;
  }
  
  LRESULT OnDestroy(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    ASSERT(WM_DESTROY == uMsg);
    uMsg;
    
    if( m_hwndInButton && ::IsWindow(m_hwndInButton) )
    {
      ::DestroyWindow(m_hwndInButton);
      m_hwndInButton = NULL;
    }
    
    bHandled = FALSE; // do not eat
    
    return 0;
  }

  LRESULT OnNcPaint(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL & bHandled)
  {
    ASSERT(WM_NCPAINT == uMsg);
    uMsg;

    // When wParam is 1, the entire window frame needs to be updated
    if(1 == wParam && FALSE == m_bHideInButton && ::IsWindow(m_hwndInButton) )
    {
      // when try to copy password edit's content, tooltip window pops up to warn that it is not allowed to
      // And after tip windows disappear, Built-in button is not updated so force to update
      // WM_NCPAINT message with WPARAM(1) was found to be issued in this situation
      ::InvalidateRect(m_hwndInButton, NULL, FALSE);
    }

    bHandled = FALSE; // do not eat

    return 0;
  }
  
  LRESULT OnSetMargins(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & /*bHandled*/)
  {
    ASSERT(EM_SETMARGINS == uMsg);
    uMsg;
    
    if(EC_RIGHTMARGIN & wParam)
    {
      UINT nLMargin = LOWORD(lParam), nRMargin = HIWORD(lParam);
      if(m_nInButtonWidth > nRMargin)
      {
        // the right margin of edit control is changed
        // in order to reserve the space for in-button control
        nRMargin += m_nInButtonWidth;
      }
      
      lParam = (LPARAM)MAKELONG(nLMargin, nRMargin);

      SuperWindowProc(uMsg, EC_RIGHTMARGIN, lParam);
    }

    const UINT nFlag = wParam & ~EC_RIGHTMARGIN;

    if(nFlag)
      return SuperWindowProc(uMsg, wParam & ~EC_RIGHTMARGIN, lParam);
    else
      return 0;
  }
  
  LRESULT OnHideInButton(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    ASSERT(BEM_HIDEINBUTTON == uMsg);
    uMsg;

    BOOL bHide = (BOOL)wParam;
    
    if(bHide)
    {
      if(!m_bHideInButton)
      {
        // to remove the reserved space for the in-button
        const UINT nDefRMargin = HIWORD((DWORD)::SendMessage(GetHwndHooked(), EM_GETMARGINS, 0, 0));
        SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin - m_nInButtonWidth));
      }
    }
    else
    {
      if(m_bHideInButton)
      {
        // to reserve the space for the in-button
        const UINT nDefRMargin = HIWORD((DWORD)::SendMessage(GetHwndHooked(), EM_GETMARGINS, 0, 0));
        SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin + m_nInButtonWidth));
      }
      
      if(NULL == m_hwndInButton)
      {
        CreateInButton();
        ASSERT(m_hwndInButton);
      }
    }
    
    m_bHideInButton = bHide;
    
    UpdateButton();

    return 0;
  }

  LRESULT OnGetHwndInButton(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    ASSERT(BEM_GETHWNDINBUTTON == uMsg);
    uMsg;

    return (LRESULT)m_hwndInButton;
  }

  LRESULT OnButtonNotifyClicked(WORD wNotifyCode, WORD /*wID*/, HWND /*hWndCtl*/, BOOL & /*bHandled*/)
  {
    wNotifyCode;
    ASSERT(BN_CLICKED == wNotifyCode);
    
    // to redirect WM_COMMAND message from in-button control to the parent (dialog) of edit control
    ::SendMessage(
      ::GetParent( GetHwndHooked() ),                               // to parent (dialog)
      WM_COMMAND,                                                   // WM_COMMAND message
      MAKEWPARAM( ::GetDlgCtrlID( GetHwndHooked() ), BN_CLICKED ),  // WPARAM
      reinterpret_cast<LPARAM>( GetHwndHooked() ) );                // LPARAM
    
    return 0;
  }

  // Implementations
private:

  void CreateInButton()
  {
    ASSERT(m_hInstance);
    
    // to create in-button control
    m_hwndInButton = ::CreateWindow(
      _T("BUTTON"),                         // registered class name
      NULL,                                 // window name
      WS_CHILD | BS_PUSHBUTTON | BS_NOTIFY, // window style
      CW_USEDEFAULT,                        // horizontal position of window
      CW_USEDEFAULT,                        // vertical position of window
      CW_USEDEFAULT,                        // window width
      CW_USEDEFAULT,                        // window height
      GetHwndHooked(),                      // handle to parent or owner window
      NULL,                                 // menu handle or child identifier
      m_hInstance,                          // handle to application instance
      NULL);                                // window-creation data
    ASSERT( m_hwndInButton && ::IsWindow(m_hwndInButton) );
    
    HWND hwndParent = ::GetParent( GetHwndHooked() );
    if(NULL == hwndParent)
      hwndParent = GetHwndHooked();
    ASSERT(hwndParent);
    
//    HFONT hFontParent = reinterpret_cast<HFONT> ( ::SendMessage(hwndParent, WM_GETFONT, 0, 0) );
//    // NULL if hwndParent is using the default system font
    HFONT hFontDefaultGui = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
    
    ::SendMessage(
      m_hwndInButton,
      WM_SETFONT,
      //	reinterpret_cast<WPARAM>( hFontParent ),          // handle to font
      reinterpret_cast<WPARAM>( hFontDefaultGui ),          // handle to font
      MAKELPARAM( FALSE, 0 ) );                         // no redraw
    
    ::SendMessage(
      m_hwndInButton,
      WM_SETTEXT,
      0,                                                // not used
      reinterpret_cast<LPARAM>( _T("...") ) );          // window-text string
    
    XButtonFocusManagerHook *pHook = new XButtonFocusManagerHook;
    pHook->ButtonFocusManager_Init(m_hwndInButton);
  }
  
  void UpdateButton()
  {
    if( m_hwndInButton && ::IsWindow(m_hwndInButton) )
    {
      if(m_bHideInButton)
      {
        // to hide in-button control
        ::ShowWindow(m_hwndInButton, SW_HIDE);
        
        // to invalidate the rectangle in which the in-button control resided
        ::InvalidateRect(GetHwndHooked(), &m_rcInButton, FALSE);
      }
      else
      {
        RECT rcWindow;
        ::GetWindowRect(GetHwndHooked(), &rcWindow);
        
        RECT rcButton;
        ::GetClientRect(GetHwndHooked(), &rcButton);
        
        rcButton.left = rcButton.right - m_nInButtonWidth;
        
        const int cyBorder = ( (rcWindow.bottom - rcWindow.top) - (rcButton.bottom - rcButton.top) ) / 2;
        const int cyEdge = ::GetSystemMetrics(SM_CYEDGE);
        if(cyEdge - 1 < cyBorder)
          ::InflateRect(&rcButton, cyEdge - 1, cyEdge - 1);
        
        // to update in-button rectangle
        m_rcInButton = rcButton;
        
        ::SetWindowPos(
          m_hwndInButton,
          HWND_TOP,
          rcButton.left,
          rcButton.top,
          rcButton.right - rcButton.left,
          rcButton.bottom - rcButton.top,
          /*SWP_NOZORDER*/SWP_NOACTIVATE);
          
          // to show in-button control
          ::ShowWindow(m_hwndInButton, SW_SHOW);
      }
      
      ::EnableWindow( m_hwndInButton, ::IsWindowEnabled( GetHwndHooked() ) );
    }
  }
};  // class MH_NO_VTABLE CButtonEditImplT : public CMessageHookExImplT<T, CButtonEditImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

class CButtonEditImpl : public CButtonEditImplT<CButtonEditImpl>
{
  typedef CButtonEditImplT<CButtonEditImpl> baseHookClass;

  // c'tor
public:

  CButtonEditImpl(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete) { }

  // properties
public:

  inline void HideButton(BOOL bHide)
  {
    baseHookClass::HideButton(bHide);
  }

  inline HWND GetHwndInButton()
  {
    return baseHookClass::GetHwndHooked();
  }

  // operations
public:

  inline BOOL ButtonEdit_Init(HWND hWnd, HINSTANCE hInstance)
  {
    return baseHookClass::ButtonEdit_Init(hWnd, hInstance, FALSE, FALSE);
  }

  inline HWND ButtonEdit_Term()
  {
    return baseHookClass::ButtonEdit_Term();
  }
 
};  // class CButtonEditImpl : public CButtonEditImplT<CButtonEditImpl>

} // namespace mhfx

#endif // !defined(__BUTTONEDITIMPL_H__INCLUDED__)

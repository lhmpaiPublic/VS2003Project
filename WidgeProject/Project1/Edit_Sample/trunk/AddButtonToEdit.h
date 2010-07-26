#if !defined(__ADDBUTTONTOEDIT_H__INCLUDED__)
#define __ADDBUTTONTOEDIT_H__INCLUDED__

#pragma once

#include "MessageHook.h"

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

/***************************************************************
*                           UWM_REQUEST_CREATE_INBUTTON
* Inputs:
*       WPARAM: ignored, 0
*       LPARAM: ignored, 0
* Result: LRESULT
*	Logically void, 0, always
* Effect:
*       Request to create in-button control
***************************************************************/
#define UWM_REQUEST_CREATE_INBUTTON_MSG _T("UWM_REQUEST_CREATE_INBUTTON-{19EA00D1-D8A0-4a8c-8BDE-F6A18A0F6892}")

DECLARE_USER_MESSAGE(UWM_REQUEST_CREATE_INBUTTON)

class CAddButtonToEdit : public CMessageHook<CAddButtonToEdit>
{
  typedef CMessageHook<CAddButtonToEdit> baseClass;
  
private:
  class XButtonFocusManagerHook : public CMessageHook<XButtonFocusManagerHook>
  {
  private:
    
    // c'tor
  public:
    XButtonFocusManagerHook() : CMessageHook<XButtonFocusManagerHook>(TRUE/* auto delete */) { }
    
    // overrides
  public:
    BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
    {
      BOOL bHandled = FALSE;
      
      switch(uMsg)
      {
      case WM_SETFOCUS:
      case WM_KILLFOCUS:
        {
          bHandled = TRUE;  // to eat up window messages
          
          // to do default handling through super window procedure
          lResult = SuperWindowProc(uMsg, wParam, lParam);
          
          HWND hwndEdit = ::GetParent( GetHwndHooked() );
          ASSERT(hwndEdit);
          
          // when in-button
          //   does not receives the focus from or (WM_SETFOCUS)
          //   has not lost the focus to (WM_KILLFOCUS)
          // the parent edit control, it redirects events to the parent edit control
          // so that it emulate as if there is only a single control
          if( hwndEdit!= reinterpret_cast<HWND>(wParam) )
            ::SendMessage( hwndEdit, uMsg, wParam, lParam );
        }
        break;
        
      default:
        break;
      }
      
      return bHandled;
    }
  };  // class XButtonFocusManagerHook : public CMessageHook<XButtonFocusManagerHook>
  
  private:
    HWND m_hwndInButton;
    HINSTANCE m_hInstance;
    RECT m_rcInButton;
    BOOL m_bHideInButton;
    UINT m_nInButtonWidth;
    
  public:
    // c'tor
    CAddButtonToEdit(BOOL bAutoDelete = FALSE)
      : baseClass(bAutoDelete),
      m_hwndInButton(NULL), m_hInstance(NULL),
      m_bHideInButton(FALSE), m_nInButtonWidth(3 * ::GetSystemMetrics(SM_CXVSCROLL) / 2)
    {
      RECT rcDummy = { 0 };
      m_rcInButton = rcDummy;
    }
    
    //properties
  public:
    void HideButton(BOOL bHide)
    {
      ASSERT( GetHwndHooked() && ::IsWindow( GetHwndHooked() ) ); 
      
      if(bHide)
      {
        if(!m_bHideInButton)
        {
          // to remove the reserved space for the in-button
          const UINT nDefRMargin = HIWORD((DWORD)SuperWindowProc(EM_GETMARGINS, 0, 0L));
          SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin - m_nInButtonWidth));
        }
      }
      else
      {
        if(m_bHideInButton)
        {
          // to reserve the space for the in-button
          const UINT nDefRMargin = HIWORD((DWORD)SuperWindowProc(EM_GETMARGINS, 0, 0L));
          SuperWindowProc(EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin + m_nInButtonWidth));
        }
        
        if(NULL == m_hwndInButton)
          CreateInButton();
        ASSERT(m_hwndInButton);
      }
      
      m_bHideInButton = bHide;
      
      UpdateButton();
    } 
    
    // overrides
  public:
    BOOL Hook(HWND hWnd, HINSTANCE hInstance)
    {
      if(NULL == hInstance)
        return FALSE;
      
      m_hInstance = hInstance;
      
      // to subclass
      BOOL bHooked = baseClass::Hook(hWnd);
      if(!bHooked)
        return FALSE;
      
      if(!m_bHideInButton)
      {
        // *** problem when creating the control dynamically in MFC ***
        //
        // when this control used in MFC, hook() function need to be loacated in CWnd::PreSubclassWindow()
        // or in its overloaded version and a problem has been observed as described below
        //
        // since MFC use WH_CBT hook internally to subclass ANY target window to set
        // a MFC universal window procedure, i.e. AfxWindowPrc, when creating window by
        // calling CWnd::Create or some overloaded version such as CView::Create or CButton::Create,
        // creating any additional child window in CWnd::PreSubclassWindow (or in its overloaded version)
        // will ruin MFC's window creation / CBT hook mechanism, which cause some serious trouble as a result
        //
        // solution) let's avoid creating in-button control in hook() function
        if(NULL == m_hwndInButton)
          ScheduleCreateInButton();
        //	CreateInButton();
        //	ASSERT(m_hwndInButton);
        
        // to reserve the space for the button
        const UINT nDefRMargin = HIWORD((DWORD)::SendMessage(GetHwndHooked(), EM_GETMARGINS, 0, 0L));
        ::SendMessage(GetHwndHooked(), EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin + m_nInButtonWidth));
      }
      
      // to set WS_CLIPCHILDREN style on
      const LONG lStyle = ::GetWindowLong( GetHwndHooked(), GWL_STYLE );
      ::SetWindowLong( GetHwndHooked(), GWL_STYLE, lStyle | WS_CLIPCHILDREN );
      
      UpdateButton();
      
      return bHooked;
    }
    
    HWND Unhook()
    {
      if(m_hwndInButton && ::IsWindow(m_hwndInButton))
      {
        ::DestroyWindow(m_hwndInButton);
        m_hwndInButton = NULL;
      }
      
      if(!m_bHideInButton)
      {
        // to remove the reserved space for the in-button control
        const UINT nDefRMargin = HIWORD( static_cast<DWORD>( ::SendMessage(GetHwndHooked(), EM_GETMARGINS, 0, 0L) ) );
        ::SendMessage( GetHwndHooked(), EM_SETMARGINS, EC_RIGHTMARGIN, MAKELONG(0, nDefRMargin - m_nInButtonWidth) );
        
        ::InvalidateRect(GetHwndHooked(), &m_rcInButton, TRUE);
      }
      
      // to unsubclass
      return baseClass::Unhook();
    }
    
    BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
    {
      BOOL bHandled = FALSE;
      
      switch(uMsg)
      {
      case WM_NCHITTEST:
        bHandled = TRUE;
        lResult = OnNcHitTest(uMsg, wParam, lParam, bHandled);
        break;
        
      case WM_SIZE:
        bHandled = TRUE;
        lResult = OnSize(uMsg, wParam, lParam, bHandled);
        break;
        
      case EM_SETMARGINS:
        bHandled = TRUE;
        lResult = OnSetMargins(uMsg, wParam, lParam, bHandled);
        break;
        
      case EM_SETRECT:
        bHandled = TRUE;
        lResult = OnSetRect(uMsg, wParam, lParam, bHandled);
        break;
        
      case EM_SETRECTNP:
        bHandled = TRUE;
        lResult = OnSetRectNP(uMsg, wParam, lParam, bHandled);
        break;
        
      case WM_COMMAND:
        if( BN_CLICKED == HIWORD(wParam) )
        {
          bHandled = TRUE;
          lResult = OnButtonNotifyClicked( HIWORD(wParam), LOWORD(wParam), reinterpret_cast<HWND>(lParam), bHandled );
        }
        break;
        
      case WM_ENABLE:
        bHandled = TRUE;
        lResult = OnEnable(uMsg, wParam, lParam, bHandled);
        break;
        
      case WM_DESTROY:
        bHandled = TRUE;
        lResult = OnDestroy(uMsg, wParam, lParam, bHandled);
        break;
        
      default:
        if(UWM_REQUEST_CREATE_INBUTTON == uMsg)
        {
          bHandled = TRUE;
          lResult = OnRequestCreateInButton(uMsg, wParam, lParam, bHandled);
        }
        break;
      }
      
      return bHandled;
    }
    
    // implementations
private:
  LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_NCHITTEST == uMsg);
    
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
  
  LRESULT OnSize(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL &bHandled)
  {
    uMsg;
    ASSERT(WM_SIZE == uMsg);
    
    UpdateButton();
    
    bHandled = FALSE;
    
    return 0;
  }
  
  LRESULT OnSetMargins(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETMARGINS == uMsg);
    
    if(EC_LEFTMARGIN | wParam)
    {
      UINT nLMargin = LOWORD(lParam), nRMargin = LOWORD(lParam);
      if(m_nInButtonWidth > nRMargin)
      {
        // the right margin of edit control is changed
        // in order to reserve the space for in-button control
        nRMargin = m_nInButtonWidth;
      }
      
      lParam = (LPARAM)MAKELONG(nLMargin, nRMargin);
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }
  
  LRESULT OnSetRect(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETRECT == uMsg);
    
    const LPRECT prcFmt = (LPRECT)lParam;
    if( m_nInButtonWidth > static_cast<UINT>(prcFmt->left) )
    {
      // the right of formatting rectangle of edit control is changed
      // in order to reserve the space for in-button control
      prcFmt->right -= m_nInButtonWidth;
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }
  
  LRESULT OnSetRectNP(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETRECTNP == uMsg);
    
    const LPRECT prcFmt = (LPRECT)lParam;
    if( m_nInButtonWidth > static_cast<UINT>(prcFmt->left) )
    {
      // the right of formatting rectangle of edit control is changed
      // in order to reserve the space for in-button control
      prcFmt->right -= m_nInButtonWidth;
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }
  
  LRESULT OnButtonNotifyClicked(WORD wNotifyCode, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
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
  
  LRESULT OnEnable(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& bHandled)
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
    
    bHandled = FALSE;
    
    return 0;
  }
  
  LRESULT OnDestroy(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& bHandled)
  {
    uMsg;
    ASSERT(WM_DESTROY == uMsg);
    
    if( m_hwndInButton && ::IsWindow(m_hwndInButton) )
    {
      ::DestroyWindow(m_hwndInButton);
      m_hwndInButton = NULL;
    }
    
    bHandled = FALSE;
    
    return 0;
  }
  
  LRESULT OnRequestCreateInButton(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
  {
    uMsg;
    ASSERT(UWM_REQUEST_CREATE_INBUTTON == uMsg);
    
    if(NULL == m_hwndInButton)
      CreateInButton();
    ASSERT(m_hwndInButton);

    UpdateButton();
    
    return 0;
  }
  
  inline void ScheduleCreateInButton()
  {
    ::PostMessage( GetHwndHooked(), UWM_REQUEST_CREATE_INBUTTON, 0, 0 );
  }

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
    
    HFONT hFontParent = reinterpret_cast<HFONT> ( ::SendMessage(hwndParent, WM_GETFONT, 0, 0L) );
    // NULL if hwndParent is using the default system font
    
    ::SendMessage(
      m_hwndInButton,
      WM_SETFONT,
      reinterpret_cast<WPARAM>( hFontParent ),          // handle to font
      MAKELPARAM( FALSE, 0 ) );                         // no redraw
    
    ::SendMessage(
      m_hwndInButton,
      WM_SETTEXT,
      0,                                                // not used
      reinterpret_cast<LPARAM>( _T("...") ) );          // window-text string
    
    XButtonFocusManagerHook *pHook = new XButtonFocusManagerHook;
    pHook->Hook(m_hwndInButton);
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
        ::InvalidateRect(GetHwndHooked(), &m_rcInButton, TRUE);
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
};  // class CAddButtonToEdit : public CMessageHook<CAddButtonToEdit>

#endif // !defined(__ADDBUTTONTOEDIT_H__INCLUDED__)

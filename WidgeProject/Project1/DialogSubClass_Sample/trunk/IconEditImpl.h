/** @file IconEditImpl.h
 *
 *	@brief  Definition of CIconEditImplT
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
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__ICONEDITIMPL_H__INCLUDED__)
#define __ICONEDITIMPL_H__INCLUDED__

#pragma once

#include "MessageHookEx.h"

using mhfx::CMessageHookExImplT;

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lParam)	((int)(short)LOWORD(lParam))
#endif  // #ifndef GET_X_LPARAM

#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(lParam)	((int)(short)HIWORD(lParam))
#endif  // #ifndef GET_Y_LPARAM

#ifndef MAKELONG
#define MAKELONG(a, b)      ((LONG)(((WORD)((DWORD_PTR)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD_PTR)(b) & 0xffff))) << 16))
#endif  // #ifndef MAKELONG

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define IEM_SETICON_MSG           _T("IEM_SETICON_MSG-{67BC1BBF-8F13-42c5-BFF4-130CCD5CCE97}")
#define IEM_SETICONMARGINS_MSG    _T("IEM_SETICONMARGINS_MSG-{67BC1BBF-8F13-42c5-BFF4-130CCD5CCE97}")
#define IEM_SHOWICON_MSG          _T("IEM_SHOWICON_MSG-{67BC1BBF-8F13-42c5-BFF4-130CCD5CCE97}")

/***************************************************************
*                           IEM_SETICON
* Inputs:
*       WPARAM: ignored, 0
*       LPARAM: (LPARAM)(HICON)hIcon, handle to the new icon
* Result: (LRESULT)(HICON)hIconOld
*	      Reutrn handle to the old icon
* Effect:
*       to set new icon
***************************************************************/
DECLARE_USER_MESSAGE(IEM_SETICON)

/***************************************************************
*                           IEM_SETICONMARGINS
* Inputs:
*       WPARAM: ignored, 0
*       LPARAM: (LPARAM)(DWORD)dwMargins, the low-order word specify the left margin and the high-order word specify the top margin
* Result: (LRESULT)0
*       Logically void, 0, always
* Effect:
*       to set icon margins (left margin and top margin)
***************************************************************/
DECLARE_USER_MESSAGE(IEM_SETICONMARGINS)

/***************************************************************
*                           IEM_SHOWICON
* Inputs:
*       WPARAM: (WPARAM)(BOOL)bShow, to determin whether or not the icon will be shown
*       LPARAM: ignored, 0
* Result: (LRESULT)0
*       Logically void, 0, always
* Effect:
*       to set whether or not the icon will be shown
***************************************************************/
DECLARE_USER_MESSAGE(IEM_SHOWICON)

namespace mhfx
{

template<class T>
class MH_NO_VTABLE CIconEditImplT : public CMessageHookExImplT<T, CIconEditImplT>
{
  typedef CMessageHookExImplT<T, CIconEditImplT> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CIconEditImplT)

    MESSAGE_HANDLER(WM_CREATE,          OnCreate)
    MESSAGE_HANDLER(WM_NCHITTEST,       OnNcHitTest)
    MESSAGE_HANDLER(WM_LBUTTONDBLCLK,   OnLButtonDblClk)
    MESSAGE_HANDLER(WM_SETFOCUS,        OnSetFocus)
    MESSAGE_HANDLER(WM_MOUSEMOVE,       OnMouseMove)
    MESSAGE_HANDLER(WM_GETDLGCODE,      OnGetDlgCode)
    MESSAGE_HANDLER(WM_PAINT,           OnPaint)

    MESSAGE_HANDLER(EM_SETMARGINS,      OnSetMargins)
    MESSAGE_HANDLER(EM_SETRECT,         OnSetRect)
    MESSAGE_HANDLER(EM_SETRECTNP,       OnSetRectNP)

    MESSAGE_HANDLER(IEM_SETICON,        OnSetIcon)
    MESSAGE_HANDLER(IEM_SETICONMARGINS, OnSetIconMargins)
    MESSAGE_HANDLER(IEM_SHOWICON,       OnShowIcon)

    CHAIN_MSG_HOOK_MAP(baseHookClass)

  END_MSG_HOOK_MAP()
  
  // data members
private:

  HICON m_hIcon;
  RECT m_rcIcon;
  SIZE m_szMargin;
  BOOL m_bShowIcon;
  BOOL m_bSpaceReserved;
  
public:

  // c'tor
  CIconEditImplT(BOOL bAutoDelete = FALSE)
    : baseHookClass(bAutoDelete), m_hIcon(NULL), m_bShowIcon(TRUE), m_bSpaceReserved(FALSE)
  {
    m_szMargin.cx = 2;
    m_szMargin.cy = 0;
    
    UpdateIconRect();
  }

  // properties
public:

  HICON SetEditIcon(HICON hIcon)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    return (HICON)::SendMessage(GetHwndHooked(), IEM_SETICON, 0, (LPARAM)hIcon);
  }

  HICON SetEditIcon(UINT nID, HINSTANCE hResourceInstance)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );

    HICON hIcon = (HICON)::LoadImage(
      hResourceInstance,
      MAKEINTRESOURCE(nID),
      IMAGE_ICON,
      ::GetSystemMetrics(SM_CXSMICON),
      ::GetSystemMetrics(SM_CYSMICON),
      LR_DEFAULTCOLOR);

    return SetEditIcon(hIcon);
  }
  
  void SetEditIconMargins(USHORT cx, USHORT cy = 0)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), IEM_SETICONMARGINS, 0, MAKELPARAM(cx, cy));
  }
  
  void ShowEditIcon(BOOL bShow = TRUE)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), IEM_SHOWICON, (WPARAM)bShow, 0);
  }
  
  // operations
public:

  BOOL IconEdit_Init(HWND hwndEdit, BOOL doNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return HookEx(hwndEdit, doNotHook, bScheduledPostHookMFC);
  }

  HWND IconEdit_Term()
  {
    return UnhookEx();
  }

  // overrides
public:

  BOOL PostHook(HWND hWnd)
  {
    if(!m_bSpaceReserved)
    {
      UINT nDefLMargin = LOWORD((DWORD)::SendMessage(hWnd, EM_GETMARGINS, 0, 0));
      SuperWindowProc(EM_SETMARGINS, EC_LEFTMARGIN, MAKELONG(nDefLMargin + (::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx), 0));

      m_bSpaceReserved = nDefLMargin + (::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx) == LOWORD((DWORD)SuperWindowProc(EM_GETMARGINS, 0, 0));
    }

    return TRUE;
  }

  void PreUnhook(HWND hWnd)
  {
    if(m_bSpaceReserved)
    {
      m_bSpaceReserved = FALSE;

      UINT nDefLMargin = LOWORD((DWORD)::SendMessage(hWnd, EM_GETMARGINS, 0, 0));
      SuperWindowProc(EM_SETMARGINS, EC_LEFTMARGIN, MAKELONG(nDefLMargin - (::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx), 0));
    }
    
    if(m_hIcon)
    {
      ::DestroyIcon(m_hIcon);
      m_hIcon = NULL;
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
  
  LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_NCHITTEST == uMsg);
    uMsg;

    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if(HTCLIENT == lRes)
    {
      POINT ptHit = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      ::ScreenToClient(GetHwndHooked(), &ptHit);
      
      const int nMargin = (m_rcIcon.right - m_rcIcon.left) + ( 2 * m_szMargin.cx );
      if(nMargin > ptHit.x)
        return HTBORDER;
    }

    return lRes;
  }

  // ADDED! This handler is required only for the edit control in WinXP common control version 6
  LRESULT OnLButtonDblClk(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_LBUTTONDBLCLK == uMsg);
    uMsg;

    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if(m_bShowIcon && m_hIcon)
    {
      DrawIcon(NULL);
      //	::InvalidateRect(GetHwndHooked(), &m_rcIcon, TRUE);
    }
    
    return lRes;
  }

  // ADDED! This handler is required only for the edit control in WinXP common control version 6
  LRESULT OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_SETFOCUS == uMsg);
    uMsg;

    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if(m_bShowIcon && m_hIcon)
    {
      DrawIcon(NULL);
      //	::InvalidateRect(GetHwndHooked(), &m_rcIcon, FALSE);
    }
    
    return lRes;
  }
 
  // ADDED! This handler is required only for the edit control in WinXP common control version 6
  LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_MOUSEMOVE == uMsg);
    uMsg;

    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if( (MK_LBUTTON & wParam ) && m_bShowIcon && m_hIcon)
    {
      DrawIcon(NULL);
      //	::InvalidateRect(GetHwndHooked(), &m_rcIcon, FALSE);
    }
    
    return lRes;
  }
  
  LRESULT OnGetDlgCode(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_GETDLGCODE == uMsg);
    uMsg;

    LRESULT lRes = SuperWindowProc(uMsg, wParam, lParam);
    
    if(m_bShowIcon && m_hIcon)
    {
      //	DrawIcon(NULL);
      ::InvalidateRect(GetHwndHooked(), &m_rcIcon, FALSE);
    }
    
    return lRes;
  }
  
  LRESULT OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(WM_PAINT == uMsg);
    uMsg;

    if(m_bShowIcon && m_hIcon)
    {
      RECT rcUpdate;
      ::GetUpdateRect(GetHwndHooked(), &rcUpdate, TRUE);
      LRESULT lRes = (LRESULT)TRUE;
      if(!::EqualRect(&rcUpdate, &m_rcIcon))
      {
        // if the rectangle area required to be updated is bigger than m_rcIcon
        // let the default handler handle it first
        lRes = SuperWindowProc(uMsg, wParam, lParam);
        
        // then invalidate only the m_rcIcon area again in order to draw our icon in it
        ::InvalidateRect(GetHwndHooked(), &m_rcIcon, FALSE);
      }
      
      PAINTSTRUCT ps;
      HDC hDC = ::BeginPaint(GetHwndHooked(), &ps);
      
      DrawIcon(hDC);
      
      ::EndPaint(GetHwndHooked(), &ps);
      
      return lRes;
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }
  
  LRESULT OnSetMargins(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETMARGINS== uMsg);
    uMsg;

    if(EC_LEFTMARGIN & wParam)
    {
      UINT nLMargin = LOWORD(lParam), nRMargin = HIWORD(lParam);
      const UINT cxIconMargin = ::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx;
      if(cxIconMargin > nLMargin)
      {
        // the left margin is changed in order to reserve the space for drawing icon
        nLMargin += cxIconMargin;
      }
      
      lParam = (LPARAM)MAKELONG(nLMargin, nRMargin);

      SuperWindowProc(uMsg, EC_LEFTMARGIN, lParam);
    }

    const UINT nFlag = wParam & ~EC_LEFTMARGIN;

    if(nFlag)
      return SuperWindowProc(uMsg, wParam & ~EC_LEFTMARGIN, lParam);
    else
      return 0;
  }
  
  LRESULT OnSetRect(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETRECT == uMsg);
    uMsg;

    LPRECT prcFmt = (LPRECT)lParam;
    const UINT cxIconMargin = ::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx;
    if(cxIconMargin > (UINT)prcFmt->left)
    {
      // the left of formatting rectangle is changed in order to reserve the space for drawing icon
      prcFmt->left += cxIconMargin;
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }
  
  LRESULT OnSetRectNP(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(EM_SETRECTNP == uMsg);
    uMsg;

    LPRECT prcFmt = (LPRECT)lParam;
    const UINT cxIconMargin = ::GetSystemMetrics(SM_CXSMICON) + 2 * m_szMargin.cx;
    if(cxIconMargin > (UINT)prcFmt->left)
    {
      // the left of formatting rectangle is changed in order to reserve the space for drawing icon
      prcFmt->left += cxIconMargin;
    }
    
    return SuperWindowProc(uMsg, wParam, lParam);
  }

  LRESULT OnSetIcon(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(IEM_SETICON == uMsg);
    uMsg;

    HICON hIconOld = m_hIcon;
    
    m_hIcon = (HICON)lParam;
    
    if(m_bShowIcon)
      ::InvalidateRect(GetHwndHooked(), &m_rcIcon, TRUE);
    
    return (LRESULT)hIconOld;
  }

  LRESULT OnSetIconMargins(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL &/*bHandled*/)
  {
    ASSERT(IEM_SETICONMARGINS == uMsg);
    uMsg;

    USHORT cx = (USHORT)LOWORD(lParam);
    USHORT cy = (USHORT)HIWORD(lParam);

    if(cx != m_szMargin.cx)
    {
      UINT nLMargin = LOWORD((DWORD)SuperWindowProc(EM_GETMARGINS, 0, 0));
      nLMargin -= 2 * (m_szMargin.cx - cx);
      const UINT cxSmallIcon = ::GetSystemMetrics(SM_CXSMICON);
      if(cxSmallIcon > nLMargin)
      {
        // the left margin is changed to %d in order to reserve the minimum space for drawing icon
        nLMargin = cxSmallIcon;
        cx = 0;
      }
      
      SuperWindowProc(EM_SETMARGINS, EC_LEFTMARGIN, MAKELONG(nLMargin, 0));
    }
    
    m_szMargin.cx = cx;
    m_szMargin.cy = cy;
    
    UpdateIconRect();
    
    if(m_bShowIcon)
      ::InvalidateRect(GetHwndHooked(), &m_rcIcon, TRUE);

    return 0;
  }

  LRESULT OnShowIcon(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL &/*bHandled*/)
  {
    ASSERT(IEM_SHOWICON == uMsg);
    uMsg;

    m_bShowIcon = (BOOL)wParam;
    
    ::InvalidateRect(GetHwndHooked(), &m_rcIcon, TRUE);

    return 0;
  }
  
  // Implementations
private:

  void DrawIcon(HDC hdcClient = NULL)
  {
    HDC hdc = NULL;
    if(NULL != hdcClient)
      hdc = hdcClient;
    else
      hdc = ::GetDC(GetHwndHooked());
    
    int nSaveDC = ::SaveDC(hdc);
    
    // Make a mask from the icon rectangle
    ::IntersectClipRect(hdc, m_rcIcon.left, m_rcIcon.top, m_rcIcon.right, m_rcIcon.bottom); 
    
    if(m_hIcon)
    {
      if(!(ES_MULTILINE & ::GetWindowLong(GetHwndHooked(), GWL_STYLE))
        || 0 == (int)(short)::SendMessage(GetHwndHooked(), EM_GETFIRSTVISIBLELINE, 0, 0))
      {
        // draw the icon
        ::SetBkMode(hdc, TRANSPARENT);
        
        if(::IsWindowEnabled(GetHwndHooked()))
        {
          ::DrawIconEx(hdc,
            m_rcIcon.left,
            m_rcIcon.top,
            m_hIcon,
            m_rcIcon.right - m_rcIcon.left,
            m_rcIcon.bottom - m_rcIcon.top,
            0,
            NULL,
            DI_NORMAL);
        }
        else
        {
          ::DrawState(hdc,
            NULL,
            NULL,
            (LPARAM)m_hIcon,
            0,
            m_rcIcon.left,
            m_rcIcon.top,
            m_rcIcon.right - m_rcIcon.left,
            m_rcIcon.bottom - m_rcIcon.top,
            DST_ICON | DSS_DISABLED);
        }
      }
    }
    
    ::RestoreDC(hdc, nSaveDC);
    
    if(NULL == hdcClient)
      ::ReleaseDC(GetHwndHooked(), hdc);
  }
  
  void UpdateIconRect()
  {
    m_rcIcon.left = m_szMargin.cx;
    m_rcIcon.right = m_rcIcon.left + ::GetSystemMetrics(SM_CXSMICON);
    m_rcIcon.top = m_szMargin.cy;
    m_rcIcon.bottom = m_rcIcon.top + ::GetSystemMetrics(SM_CYSMICON);
  }

};  // class MH_NO_VTABLE CIconEditImplT : public CMessageHookExImplT<T, CIconEditImplT>

class CIconEditImpl : public CIconEditImplT<CIconEditImpl>
{
  typedef CIconEditImplT<CIconEditImpl> baseHookClass;
  // c'tor
public:
  CIconEditImpl(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }

  // properties
public:

  inline HICON SetEditIcon(HICON hIcon)
  {
    return baseHookClass::SetEditIcon(hIcon);
  }

  inline HICON SetEditIcon(UINT nID, HINSTANCE hResourceInstance)
  {
    return baseHookClass::SetEditIcon(nID, hResourceInstance);
  }
  
  inline void SetEditIconMargins(USHORT cx, USHORT cy = 0)
  {
    baseHookClass::SetEditIconMargins(cx, cy);
  }
  
  inline void ShowEditIcon(BOOL bShow = TRUE)
  {
    baseHookClass::ShowEditIcon(bShow);
  }
  
  // operations
public:

  inline BOOL IconEdit_Init(HWND hwndEdit)
  {
    return baseHookClass::IconEdit_Init(hwndEdit, FALSE, FALSE);
  }

  inline HWND IconEdit_Term()
  {
    return baseHookClass::IconEdit_Term();
  }
};  // class CIconEditImpl : public CIconEditImplT<CIconEditImpl>

} // namespace mhfx

#endif // !defined(__ICONEDITIMPL_H__INCLUDED__)

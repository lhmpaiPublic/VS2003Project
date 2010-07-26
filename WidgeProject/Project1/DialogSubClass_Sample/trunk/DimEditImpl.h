/** @file DimEditImpl.h
 *
 *	@brief  Definition of CDimEditImplT
 *
 *    This object is a subclass of a normal edit control, which displays a
 *    "dimmed" string when the control is empty and does not have the
 *    keyboard focus.  When the control gains the focus, the user can type
 *    normally.  When the control loses the focus again, it determines
 *    whether or not the text of the control is empty or not, and if it is
 *    empty, replaces the "dimmed" string.
 *
 *    The "dimmed" string and the color in which it is displayed can be
 *    specified by the user.
 *
 *    One of the nice features of this Dim Edit control is that the window
 *    text is not modified by the control in any way.  This way, the
 *    GetWindowText and SetWindowText functions (and message handlers for
 *    WM_SETTEXT and WM_GETTEXT) do not need to be modified get the text
 *    "right" for the client.  All of the work is done in the WM_PAINT
 *    message handler.  The focus handlers are there only to keep the edit
 *    field in the right state.
 *
 *  @ Reference
 *    A WTL Dim Edit control by Paul A. Howes (http://www.codeproject.com/wtl/wtldimedit.asp)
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

#if !defined(__DIMEDITIMPL_H__INCLUDED__)
#define __DIMEDITIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "MessageHookEx.h"

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define DEM_SETDIMTEXTCOLOR_MSG         _T("DEM_SETDIMTEXTCOLOR_MSG-{A32A57DF-EF84-4cf8-AE36-BE8FFA67E2EA}")
#define DEM_GETDIMTEXTCOLOR_MSG         _T("DEM_GETDIMTEXTCOLOR_MSG-{A32A57DF-EF84-4cf8-AE36-BE8FFA67E2EA}")

#define DEM_SETDIMTEXT_MSG              _T("DEM_SETDIMTEXT_MSG-{A32A57DF-EF84-4cf8-AE36-BE8FFA67E2EA}")
#define DEM_GETDIMTEXT_MSG              _T("DEM_GETDIMTEXT_MSG-{A32A57DF-EF84-4cf8-AE36-BE8FFA67E2EA}")
#define DEM_GETDIMTEXTLENGTH_MSG        _T("DEM_GETDIMTEXTLENGTH_MSG-{A32A57DF-EF84-4cf8-AE36-BE8FFA67E2EA}")

/**************************************************************
 *                           DEM_SETDIMTEXTCOLOR
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  (LPARAM)(COLORREF)clrDimTextColor, new color to be used to display the dimmed text
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      to set new color to be used to display the dimmed text
 **************************************************************/
DECLARE_USER_MESSAGE(DEM_SETDIMTEXTCOLOR)

/**************************************************************
 *                           DEM_GETDIMTEXTCOLOR
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  ignored, 0
 * Result:
 *      LRESULT: (LRESULT)(COLORREF), current color to be used to display the dimmed text
 * Effect:
 *      to get color to be used to display the dimmed text
 **************************************************************/
DECLARE_USER_MESSAGE(DEM_GETDIMTEXTCOLOR)

/**************************************************************
 *                           DEM_SETDIMTEXT
 * Inputs:
 *      WPARAM:  (WPARAM)(UINT)nDTAFlag, the dimmed text's alignment flag, default : DTAF_CENTER (0x00)
 *      LPARAM:  (LPARAM)(LPCTSTR)pszDimText, new dim text
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      to set new dim text
 **************************************************************/
DECLARE_USER_MESSAGE(DEM_SETDIMTEXT)

// Dimmed Text Alignment Flags
#define DTAF_CENTER                     0x00000000
#define DTAF_LEFT                       0x00000001
#define DTAF_RIGHT                      0x00000002

/**************************************************************
 *                           DEM_GETDIMTEXT
 * Inputs:
 *      WPARAM:  (WPARAM)(int)cchMax, the maximum number of TCHARs to be copied, including the terminating null character
 *      LPARAM:  (LPARAM)(LPTSTR)pszBuffer, pointer to the buffer that is to retrieve the dim text
 * Result:
 *      LRESULT: (LRESULT)(int)the number of TCHARs copied, not including the terminating null character.
 * Effect:
 *      to get the dim text
 **************************************************************/
DECLARE_USER_MESSAGE(DEM_GETDIMTEXT)

/**************************************************************
 *                           DEM_GETDIMTEXTLENGTH
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  ignored, 0
 * Result:
 *      LRESULT: (LRESULT)(int) return the length of the dim text in TCHARs
 * Effect:
 *      to get the length of the dim text in TCHARs, not including the terminating null character
 **************************************************************/
DECLARE_USER_MESSAGE(DEM_GETDIMTEXTLENGTH)

namespace mhfx
{

template <class T>
class MH_NO_VTABLE CDimEditImplT : public CMessageHookExImplT<T, CDimEditImplT>
{
  typedef CMessageHookExImplT<T, CDimEditImplT> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CDimEditImplT)

    MESSAGE_HANDLER(DEM_SETDIMTEXTCOLOR,  OnSetDimTextColor)
    MESSAGE_HANDLER(DEM_GETDIMTEXTCOLOR,  OnGetDimTextColor)
    MESSAGE_HANDLER(DEM_SETDIMTEXT,       OnSetDimText)
    MESSAGE_HANDLER(DEM_GETDIMTEXT,       OnGetDimText)
    MESSAGE_HANDLER(DEM_GETDIMTEXTLENGTH, OnGetDimTextLength)

    MESSAGE_HANDLER(WM_SETFOCUS,          OnSetFocus)
    MESSAGE_HANDLER(WM_KILLFOCUS,         OnKillFocus)
    MESSAGE_HANDLER(WM_PAINT,             OnPaint)
    MESSAGE_HANDLER(WM_SETTEXT,           OnSetText)

    CHAIN_MSG_HOOK_MAP(baseHookClass)

  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(baseHookClass)

  // data members
private:

  //  A flag telling the code if WM_GETDLGCODE has already been handled.
  BOOL m_isDlgCodeHandled;

  //  A flag telling the paint code if the control is dim or active.
  BOOL m_isDim;

  //  The text to display when the edit control is empty.
  LPTSTR m_pszDimText;

  //  The color to display it in.
  COLORREF m_clrDimText;

  //  The dimmed text alignment flag
  UINT m_nDTAFlag;

  ////////////////////////////////////////////////////////////////////////////////////////////////////

public:

  // c'tor
  CDimEditImplT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete),
    m_isDlgCodeHandled(FALSE), m_isDim(TRUE), m_pszDimText(NULL), m_clrDimText(::GetSysColor(COLOR_GRAYTEXT)), m_nDTAFlag(DTAF_CENTER)
  {
  }

  // d'tor
  ~CDimEditImplT()
  {
    delete [] m_pszDimText;
    m_pszDimText = NULL;
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
public:

  BOOL DimEdit_Init(HWND hwndEdit, LPCTSTR pszDimText = NULL, COLORREF clrDimText = (COLORREF)-1, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    delete [] m_pszDimText;
    m_pszDimText = NULL;

    if(NULL != pszDimText)
    {
      const int nInitDimText = ::_tcslen(pszDimText);
      m_pszDimText = new TCHAR[nInitDimText + 1];
      ::_tcsncpy(m_pszDimText, pszDimText, nInitDimText);
      m_pszDimText[nInitDimText] = NULL;
    }

    m_clrDimText = ((COLORREF)-1 == clrDimText) ? ::GetSysColor(COLOR_GRAYTEXT) : clrDimText;

    return HookEx(hwndEdit, bDoNotHook, bScheduledPostHookMFC);
  }

  HWND DimEdit_Term()
  {
    return UnhookEx();
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
protected:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
public:

  void SetDimTextColor(COLORREF clrNewDimText)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), DEM_SETDIMTEXTCOLOR, 0, (LPARAM)clrNewDimText);
  }

  COLORREF GetDimTextColor()
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    return ::SendMessage(GetHwndHooked(), DEM_GETDIMTEXTCOLOR, 0, 0);
  }

  void SetDimText(LPCTSTR pszNewDimText, UINT nDTAFlag = DTAF_CENTER)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), DEM_SETDIMTEXT, (WPARAM)nDTAFlag, (LPARAM)pszNewDimText);
  }

  int GetDimText(int cchMax, LPTSTR pszBuffer)
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    return ::SendMessage(GetHwndHooked(), DEM_GETDIMTEXT, (WPARAM)cchMax, (LPARAM)pszBuffer);
  }

  int GetDimTextLength()
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    return ::SendMessage(GetHwndHooked(), DEM_GETDIMTEXTLENGTH, 0, 0);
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
 
  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
  // implementations
private:
  
  LRESULT OnSetDimTextColor(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL & /*bHandled*/)
  {
    ASSERT(DEM_SETDIMTEXTCOLOR == uMsg);
    uMsg;

    m_clrDimText = (COLORREF)lParam;
    
    return 0;
  }
  
  LRESULT OnGetDimTextColor(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    ASSERT(DEM_GETDIMTEXTCOLOR == uMsg);
    uMsg;

    return m_clrDimText;
  }
  
  LRESULT OnSetDimText(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & /*bHandled*/)
  {
    ASSERT(DEM_SETDIMTEXT == uMsg);
    uMsg;

    delete [] m_pszDimText;
    m_pszDimText = NULL;

    LPCTSTR pszNewDimText = (LPCTSTR)lParam;

    m_nDTAFlag = (UINT)wParam;

    if(NULL == pszNewDimText)
    {
      m_pszDimText = new TCHAR[1];
      m_pszDimText[0] = NULL;
    }
    else
    {
      const int nNewDimText = ::_tcslen(pszNewDimText);
      m_pszDimText = new TCHAR[nNewDimText + 1];
      ::_tcsncpy(m_pszDimText, pszNewDimText, nNewDimText);
      m_pszDimText[nNewDimText] = NULL;


    }
    
    return 0;
  }
  
  LRESULT OnGetDimText(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & /*bHandled*/)
  {
    ASSERT(DEM_GETDIMTEXT == uMsg);
    uMsg;

    int cchMax = (int)wParam;
    LPTSTR pszBuffer = (LPTSTR)lParam;

    if( NULL == m_pszDimText || NULL == pszBuffer || 0 >= cchMax )
      return 0;

    ::_tcsncpy(pszBuffer, m_pszDimText, cchMax);

    const int nDimText = ::_tcslen(m_pszDimText);

    // to return the number of TCHARs copied, not including the terminating null character.
    if(cchMax <= nDimText)
    {
      // a null character is not appended
      return cchMax;
    }
    else
    {
      return nDimText;
    }
  }
  
  LRESULT OnGetDimTextLength(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    ASSERT(DEM_GETDIMTEXTLENGTH == uMsg);
    uMsg;

    if(NULL == m_pszDimText)
      return 0;

    return ::_tcslen(m_pszDimText);
  }
  
  LRESULT OnSetFocus(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_SETFOCUS == uMsg);

    bHandled = FALSE; // do not eat

    //  If the text in the edit control is the dim text, then erase it.
    if( 0 == ::SendMessage(GetHwndHooked(), WM_GETTEXTLENGTH, 0, 0) )
    {
      m_isDim = FALSE;

      ::InvalidateRect(GetHwndHooked(), NULL, FALSE);
    }
   
    return 0;
  }

  LRESULT OnKillFocus(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_KILLFOCUS == uMsg);

    bHandled = FALSE; // do not eat

    //  If the text length is zero, then the field is empty.  Put the dim text back.
    if( 0 == ::SendMessage(GetHwndHooked(), WM_GETTEXTLENGTH, 0, 0) )
    {
      m_isDim = TRUE;

      ::InvalidateRect(GetHwndHooked(), NULL, FALSE);
    }
       
    return 0;
  }

  LRESULT OnPaint(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_PAINT == uMsg);
    
    bHandled = FALSE; // do not eat
    
    if(m_isDim && NULL != m_pszDimText && ::IsWindowEnabled( GetHwndHooked() ) )
    {
      RECT rcUpdate = { 0 };
      ::GetUpdateRect(GetHwndHooked(), &rcUpdate, TRUE);
      
      PAINTSTRUCT ps = { 0 };
      HDC hdc = ::BeginPaint(GetHwndHooked(), &ps);

      // to obtain the test and background color for device context handle
      ::SendMessage( ::GetParent( GetHwndHooked() ), WM_CTLCOLOREDIT, (WPARAM)hdc, (LPARAM)GetHwndHooked() );
      
      // to clear out the background
      ::ExtTextOut(hdc, rcUpdate.left, rcUpdate.top, ETO_OPAQUE, &rcUpdate, NULL, 0, NULL);
      
      // to get formatting rectangle
      RECT rcFormat = { 0 };
      ::SendMessage(GetHwndHooked(), EM_GETRECT, 0, (LPARAM)&rcFormat);
      
      // to use the system default font.
      HFONT hfontGui = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
      ::SelectObject(hdc, (HGDIOBJ)hfontGui);
      
      ::SetTextColor(hdc, m_clrDimText);
      
      UINT dwDTFormat = DT_EDITCONTROL/* | DT_NOPREFIX*/;
      if( DTAF_LEFT == (DTAF_LEFT & m_nDTAFlag) )
      {
        dwDTFormat |= DT_LEFT;
      }
      else if( DTAF_RIGHT == (DTAF_RIGHT & m_nDTAFlag) )
      {
         dwDTFormat |= DT_RIGHT;
      }
      else
      {
        dwDTFormat |= DT_CENTER;
      }

      ::DrawTextEx(
        hdc,
        m_pszDimText,
        ::_tcslen(m_pszDimText),
        &rcFormat,
        dwDTFormat,
        NULL);
      
      ::EndPaint(GetHwndHooked(), &ps);
    }
    
    return 0;
  }

  LRESULT OnSetText(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL & bHandled)
  {
    uMsg;
    ASSERT(WM_SETTEXT == uMsg);

    bHandled = FALSE; // do not eat

    LPCTSTR pszString = (LPCTSTR)lParam;

    //  If the text length is zero, then the field is empty.  Put the dim text back.
    if( NULL != pszString && 0 < ::_tcslen(pszString) )
    {
      m_isDim = FALSE;

      //	::InvalidateRect(GetHwndHooked(), NULL, FALSE);
    }

    return 0;
  }

};  // class MH_NO_VTABLE CDimEditImplT : public CMessageHookExImplT<T, CDimEditImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

class CDimEditImpl : public CDimEditImplT<CDimEditImpl>
{
  typedef CDimEditImplT<CDimEditImpl> baseHookClass;
  
  BEGIN_MSG_HOOK_MAP(CDimEditImpl)

    CHAIN_MSG_HOOK_MAP(baseHookClass)

  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(baseHookClass)

  // c'tor
public:

  CDimEditImpl(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }

  // operations
public:

  inline BOOL DimEdit_Init(HWND hwndEdit, LPCTSTR pszDimText = NULL, COLORREF clrDimText = (COLORREF)-1)
  {
    return baseHookClass::DimEdit_Init(hwndEdit, pszDimText, clrDimText, FALSE, FALSE);
  }

  inline HWND DimEdit_Term()
  {
    return baseHookClass::DimEdit_Term();
  }

  // properties
public:

  inline void SetDimTextColor(COLORREF clrNewDimText)
  { 
    baseHookClass::SetDimTextColor(clrNewDimText);
  }

  inline COLORREF GetDimTextColor()
  { 
    return baseHookClass::GetDimTextColor();
  }

  inline void SetDimText(LPCTSTR pszNewDimText)
  { 
    baseHookClass::SetDimText(pszNewDimText); 
  }

  inline int GetDimText(int cchMax, LPTSTR pszBuffer)
  { 
    return baseHookClass::GetDimText(cchMax, pszBuffer); 
  }

  inline int GetDimTextLength() 
  { 
    return baseHookClass::GetDimTextLength(); 
  }

  // overrides
public:

};  // class CDimEditImpl : public CDimEditImplT<T>

} // namespace mhfx

#endif  // #if !defined(__DIMEDITIMPL_H__INCLUDED__)
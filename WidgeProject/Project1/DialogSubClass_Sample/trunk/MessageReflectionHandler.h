#if !defined(__MESSAGEREFLECTIONHANDLER_H__INCLUDED__)
#define __MESSAGEREFLECTIONHANDLER_H__INCLUDED__

#pragma once

#include "MessageHookEx.h"

#ifndef OCM__BASE

/////////////////////////////////////////////////////////////////////////////
// Reflected Window Message IDs (OleCtl.h)

#define OCM__BASE           (WM_USER+0x1c00)
#define OCM_COMMAND         (OCM__BASE + WM_COMMAND)

#ifdef _WIN32
#define OCM_CTLCOLORBTN     (OCM__BASE + WM_CTLCOLORBTN)
#define OCM_CTLCOLOREDIT    (OCM__BASE + WM_CTLCOLOREDIT)
#define OCM_CTLCOLORDLG     (OCM__BASE + WM_CTLCOLORDLG)
#define OCM_CTLCOLORLISTBOX (OCM__BASE + WM_CTLCOLORLISTBOX)
#define OCM_CTLCOLORMSGBOX  (OCM__BASE + WM_CTLCOLORMSGBOX)
#define OCM_CTLCOLORSCROLLBAR   (OCM__BASE + WM_CTLCOLORSCROLLBAR)
#define OCM_CTLCOLORSTATIC  (OCM__BASE + WM_CTLCOLORSTATIC)
#else
#define OCM_CTLCOLOR        (OCM__BASE + WM_CTLCOLOR)
#endif

#define OCM_DRAWITEM        (OCM__BASE + WM_DRAWITEM)
#define OCM_MEASUREITEM     (OCM__BASE + WM_MEASUREITEM)
#define OCM_DELETEITEM      (OCM__BASE + WM_DELETEITEM)
#define OCM_VKEYTOITEM      (OCM__BASE + WM_VKEYTOITEM)
#define OCM_CHARTOITEM      (OCM__BASE + WM_CHARTOITEM)
#define OCM_COMPAREITEM     (OCM__BASE + WM_COMPAREITEM)
#define OCM_HSCROLL         (OCM__BASE + WM_HSCROLL)
#define OCM_VSCROLL         (OCM__BASE + WM_VSCROLL)
#define OCM_PARENTNOTIFY    (OCM__BASE + WM_PARENTNOTIFY)

#if (WINVER >= 0x0400)
#define OCM_NOTIFY            (OCM__BASE + WM_NOTIFY)
#endif

#endif  // #ifndef OCM__BASE

//
// BEGIN_REFLECTED_MSG_MAP(theClass)
//   REFLECTED_MSG_HANDLER(OCM_COMMAND,           OnOcmCommand)
//   REFLECTED_MSG_HANDLER(OCM_NOTIFY,            OnOcmNotify)
//   REFLECTED_MSG_HANDLER(OCM_PARENTNOTIFY,      OnOcmParentNotify)
//   REFLECTED_MSG_HANDLER(OCM_DRAWITEM,          OnOcmDrawItem)
//   REFLECTED_MSG_HANDLER(OCM_MEASUREITEM,       OnOcmMeasureItem)
//   REFLECTED_MSG_HANDLER(OCM_COMPAREITEM,       OnOcmCompareItem)
//   REFLECTED_MSG_HANDLER(OCM_DELETEITEM,        OnOcmDeleteItem)
//   REFLECTED_MSG_HANDLER(OCM_VKEYTOITEM,        OnOcmVKeyToItem)
//   REFLECTED_MSG_HANDLER(OCM_CHARTOITEM,        OnOcmCharToItem)
//   REFLECTED_MSG_HANDLER(OCM_HSCROLL,           OnOcmHScroll)
//   REFLECTED_MSG_HANDLER(OCM_VSCROLL,           OnOcmVScroll)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORBTN,       OnOcmCtlColorBtn)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORDLG,       OnOcmCtlColorDlg)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLOREDIT,      OnOcmCtlColorEdit)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORLISTBOX,   OnOcmCtlColorListBox)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORMSGBOX,    OnOcmCtlColorMsgBox)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORSCROLLBAR, OnOcmCtlColorScrollBar)
//   REFLECTED_MSG_HANDLER(OCM_CTLCOLORSTATIC,    OnOcmCtlColorStatic)
// END_REFLECTED_MSG_MAP()
//
#define BEGIN_REFLECTED_MSG_MAP(theClass) \
public: \
  BOOL ProcessReflectedMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lResult) \
  { \
		uMsg; \
		wParam; \
		lParam; \
    lResult; \
    BOOL bHandled = FALSE; \

#define REFLECTED_MSG_HANDLER(msg, func) \
    if(msg == uMsg) \
    { \
      bHandled = TRUE; \
      lResult = func(uMsg, wParam, lParam, bHandled); \
      if(bHandled) \
        return TRUE; \
    }

#define END_REFLECTED_MSG_MAP() \
    return bHandled; \
  }

namespace mhfx
{

template<class T>
class MH_NO_VTABLE CDefaultReflectionHandlerImplT : public CMessageHookExImplT<T, CDefaultReflectionHandlerImplT>
{
  typedef CMessageHookExImplT<T, CDefaultReflectionHandlerImplT> baseHookClass;

private:
  
public:
  // c'tor
  CDefaultReflectionHandlerImplT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }
  
  // operations
public:

  BOOL DefaultReflection_Init(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    // to subclass
    return HookEx(hWnd, bDoNotHook, bScheduledPostHookMFC);
  }

  HWND DefaultReflection_Term()
  {
    // to unsubclass
    return UnhookEx();
  }

  // overrides
  BEGIN_REFLECTED_MSG_MAP(CDefaultReflectionHandlerImplT)
  END_REFLECTED_MSG_MAP()

  // do not allow
private:

  // overrides
public:
  BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
  {
    T *pT = static_cast<T *>(this);

    BOOL bHandled = FALSE;
    
    switch(uMsg)
    {
    case OCM_COMMAND:
      // If an application processes this message, it should return zero.
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = 1;
      break;
      
    case OCM_NOTIFY:
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      break;
      
    case OCM_PARENTNOTIFY:
      // If an application processes this message, it should return zero.
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = 1;
      break;

    case OCM_DRAWITEM:
    case OCM_MEASUREITEM:
    case OCM_COMPAREITEM:
    case OCM_DELETEITEM:
      // If an application processes this message, it should return TRUE. 
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = FALSE;
      break;

    case OCM_VKEYTOITEM:
    case OCM_CHARTOITEM:
      // The DefWindowProc function returns -1.
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = -1;
      break;

    case OCM_HSCROLL:
    case OCM_VSCROLL:
      // If an application processes this message, it should return zero.
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = 1;
      break;

    case OCM_CTLCOLORBTN:
    case OCM_CTLCOLORDLG:
    case OCM_CTLCOLOREDIT:
    case OCM_CTLCOLORLISTBOX:
    case OCM_CTLCOLORMSGBOX:
    case OCM_CTLCOLORSCROLLBAR:
    case OCM_CTLCOLORSTATIC:
      bHandled = pT->ProcessReflectedMessage(uMsg, wParam, lParam, lResult);
      if(!bHandled)
        lResult = NULL;
      break;
      
    default:
      // CHAIN_MSG_HOOK_MAP(baseHookClass) equivalent
		  if( baseHookClass::ProcessWindowMessage(uMsg, wParam, lParam, lResult) )
			  return TRUE;
      
      return bHandled;
      break;
    }

    return bHandled;
  }
};  // template<class T> class CDefaultReflectionHandlerImplT : public CMessageHookT<T, CDefaultReflectionHandlerImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

class CDefaultReflectionHandler : public CDefaultReflectionHandlerImplT<CDefaultReflectionHandler>
{
  typedef CDefaultReflectionHandlerImplT<CDefaultReflectionHandler> baseHookClass;

public:

  // c'tor
  CDefaultReflectionHandler(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete)
  {
  }

  // operations
public:

  inline BOOL DefaultReflection_Init(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return baseHookClass::DefaultReflection_Init(hWnd, bDoNotHook, bScheduledPostHookMFC);
  }

  inline HWND DefaultReflection_Term()
  {
    return baseHookClass::DefaultReflection_Term();
  }

};  // class CDefaultReflectionHandlerT : public CDefaultReflectionHandlerImplT<T>

////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

#define BEGIN_REFLECT_MSG_MAP(thisClass) \
public: \
  static const _ReflectMsgMap* GetReflectMsgMap() \
  { \
    static const _ReflectMsgMap theMap[] = \
    {

#define REFLECT_MSG(id) \
      { id },

#define END_REFLECT_MSG_MAP() \
      { -1 }, \
    }; \
    return theMap; \
  }

template<class T>
class MH_NO_VTABLE CMessageReflectionHandlerImplT : public CMessageHookExImplT<T, CMessageReflectionHandlerImplT>
{
  typedef CMessageHookExImplT<T, CMessageReflectionHandlerImplT> baseHookClass;

public:
  struct _ReflectMsgMap
  {
    int m_nCtlID;
  };
 
private:
  
public:
  // c'tor
  CMessageReflectionHandlerImplT() : baseHookClass(FALSE/* must be used as a form of inheritance only */)
  {
  }
  
  // operations
public:
  BOOL MessageReflection_Init(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    // to subclass
    return HookEx(hWnd, bDoNotHook, bScheduledPostHookMFC);
  }
  
  // overrides
protected:
  inline LRESULT OnOcmCommand(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmNotify(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmParentNotify(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmDrawItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmMeasureItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCompareItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmDeleteItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmVKeyToItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCharToItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmHScroll(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmVScroll(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorBtn(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorDlg(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorEdit(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorListBox(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorMsgBox(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorScrollBar(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  inline LRESULT OnOcmCtlColorStatic(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
  {
    return ReflectMsgToChild(hwndChild, uMsg, wParam, lParam);
  }
  
  // do not allow
private:
  
  // overrides
public:
  BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
  {
    T *pT = static_cast<T *>(this);

    const _ReflectMsgMap* pMap = pT->GetReflectMsgMap();
    ASSERT(NULL != pMap);

    if(-1 == pMap[0].m_nCtlID)
      return FALSE;
   
    BOOL bHandled = FALSE;
    
    switch(uMsg)
    {
    case WM_COMMAND:
      if(lParam)	// not from a menu
      {
        bHandled = FALSE;

        for( ; -1 != pMap->m_nCtlID; ++pMap)
        {
          if( pMap->m_nCtlID == LOWORD(wParam) )
          {
            // If an application processes this message, it should return zero.
            lResult =  pT->OnOcmCommand( (HWND)lParam, uMsg, wParam, lParam, bHandled );

            bHandled = (0 == lResult);
            break;
          }
        }
      }
      break;
      
    case WM_NOTIFY:
      if(lParam)
      {
        bHandled = TRUE;  // eat it always
        
        for( ; -1 != pMap->m_nCtlID; ++pMap)
        {
          if( pMap->m_nCtlID == (int)((LPNMHDR)lParam)->idFrom )
          {
            // child control has the first chance to handle and return to the the notification message (WM_NOTIFY)
            lResult = pT->OnOcmNotify( ((LPNMHDR)lParam)->hwndFrom, uMsg, wParam, lParam, bHandled );
            // there is no general(and easy) way to tell whether child control handle the WM_NOTIFY message or not
            break;
          }
        }
        
        // parent window only get notified and do not return
        SuperWindowProc(uMsg, wParam, lParam);
      }
      break;
      
    case WM_PARENTNOTIFY:
      switch(LOWORD(wParam))
      {
      case WM_CREATE:
      case WM_DESTROY:
        if(lParam)
        {
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if( pMap->m_nCtlID == HIWORD(wParam) )
            {
              lResult = pT->OnOcmParentNotify( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it should return zero.
              
              bHandled = (0 == lResult);
              break;
            }
          }
        }
        break;

      default:
        {
          HWND hwndChild = ::GetDlgItem( GetHwndHooked(), HIWORD(wParam) );
          if(hwndChild)
          {
            for( ; -1 != pMap->m_nCtlID; ++pMap)
            {
              if( pMap->m_nCtlID == HIWORD(wParam) )
              {
                lResult = pT->OnOcmParentNotify( hwndChild, uMsg, wParam, lParam, bHandled );
                // If an application processes this message, it should return zero.
                
                bHandled = (0 == lResult);
                break;
              }
            }
          }
        }
        break;
      }
      break;
      
      case WM_DRAWITEM:
        if(wParam)	// not from a menu
        {
          if( (LPDRAWITEMSTRUCT)lParam )
          {
            for( ; -1 != pMap->m_nCtlID; ++pMap)
            {
              if( pMap->m_nCtlID ==  (int)((LPDRAWITEMSTRUCT)lParam)->CtlID )
              {
                lResult = pT->OnOcmDrawItem( ((LPDRAWITEMSTRUCT)lParam)->hwndItem, uMsg, wParam, lParam, bHandled );
                // If an application processes this message, it should return TRUE. 
                
                bHandled = (TRUE == (BOOL)lResult);
                break;
              }
            }
          }
        }
        break;
        
      case WM_MEASUREITEM:
        if(wParam)	// not from a menu
        {
          HWND hwndChild = ::GetDlgItem( GetHwndHooked(), ((LPMEASUREITEMSTRUCT)lParam)->CtlID );
          if(hwndChild)
          {
            for( ; -1 != pMap->m_nCtlID; ++pMap)
            {
              if( pMap->m_nCtlID == (int)((LPMEASUREITEMSTRUCT)lParam)->CtlID )
              {
                lResult = pT->OnOcmMeasureItem( hwndChild, uMsg, wParam, lParam, bHandled );
                // If an application processes this message, it should return TRUE. 
                
                bHandled = (TRUE == (BOOL)lResult);
                break;
              }
            }
          }
        }
        break;
        
      case WM_COMPAREITEM:
        if(wParam)	// not from a menu
        {
          HWND hwndChild = ::GetDlgItem( GetHwndHooked(), ((LPCOMPAREITEMSTRUCT)lParam)->CtlID );
          if(hwndChild)
          {
            for( ; -1 != pMap->m_nCtlID; ++pMap)
            {
              if( pMap->m_nCtlID == (int)((LPCOMPAREITEMSTRUCT)lParam)->CtlID )
              {
                lResult = pT->OnOcmCompareItem( hwndChild, uMsg, wParam, lParam, bHandled );
                // TODO: check if The DefWindowProc fucntion return FALSE.
                
                bHandled = (TRUE == (BOOL)lResult);
                break;
              }
            }
          }
        }
        break;
        
      case WM_DELETEITEM:
        if(wParam)	// not from a menu
        {
          HWND hwndChild = ::GetDlgItem( GetHwndHooked(), ((LPDELETEITEMSTRUCT)lParam)->CtlID );
          if(hwndChild)
          {
            for( ; -1 != pMap->m_nCtlID; ++pMap)
            {
              if( pMap->m_nCtlID == (int)((LPDELETEITEMSTRUCT)lParam)->CtlID )
              {
                lResult = pT->OnOcmDeleteItem( hwndChild, uMsg, wParam, lParam, bHandled );
                // If an application processes this message, it should return TRUE.
                
                bHandled = (TRUE == (BOOL)lResult);
                break;
              }
            }
          }
        }
        break;
        
      case WM_VKEYTOITEM:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmVKeyToItem( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // The DefWindowProc function returns -1.
              
              bHandled = (-1 != lResult);
              break;
            }
          }
        }
        break;
      case WM_CHARTOITEM:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {

            if(pMap->m_nCtlID ==  nCtlID)
            {
              lResult = pT->OnOcmCharToItem( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // The DefWindowProc function returns -1. 
              
              bHandled = (-1 != lResult);
              break;
            }
          }
        }
        break;
      case WM_HSCROLL:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmHScroll( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it should return zero.
              
              bHandled = (0 == lResult);
              break;
            }
          }
        }
        break;
      case WM_VSCROLL:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmVScroll( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it should return zero.
              
              bHandled = (0 ==lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORBTN:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorBtn( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORDLG:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorDlg( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLOREDIT:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorEdit( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORLISTBOX:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorListBox( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORMSGBOX:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorMsgBox( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORSCROLLBAR:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorScrollBar( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      case WM_CTLCOLORSTATIC:
        if(lParam)
        {
          int nCtlID = ::GetDlgCtrlID((HWND)lParam);
          for( ; -1 != pMap->m_nCtlID; ++pMap)
          {
            if(pMap->m_nCtlID == nCtlID)
            {
              lResult = pT->OnOcmCtlColorStatic( (HWND)lParam, uMsg, wParam, lParam, bHandled );
              // If an application processes this message, it must return a handle to a brush
              
              bHandled = (NULL != lResult);
              break;
            }
          }
        }
        break;
        
      default:
        // CHAIN_MSG_HOOK_MAP(baseHookClass) equivalent
        if( baseHookClass::ProcessWindowMessage(uMsg, wParam, lParam, lResult) )
          return TRUE;

        return bHandled;
        break;
    }
    
    return bHandled;
  } // BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)

 
  // implementations
private:
  inline LRESULT ReflectMsgToChild(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam)
  {
    ASSERT(::IsWindow(hwndChild));
    return ::SendMessage(hwndChild, OCM__BASE + uMsg, wParam, lParam);
  }
};  // template<class T> class CMessageReflectionHandlerImplT : public CMessageHookT<T, CMessageReflectionHandlerImplT>

////////////////////////////////////////////////////////////////////////////////////////////////////

template<class T>
class CMessageReflectionHandlerT : public CMessageReflectionHandlerImplT<T>
{
  typedef CMessageReflectionHandlerImplT<T> baseHookClass;

  BEGIN_REFLECT_MSG_MAP(CMessageReflectionHandlerT)
  END_REFLECT_MSG_MAP()

  // operations
public:
  
  inline BOOL MessageReflection_Init(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return baseHookClass::MessageReflection_Init(hWnd, bDoNotHook, bScheduledPostHookMFC);
  }

  // overrides
public:

  inline LRESULT OnOcmCommand(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCommand(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmNotify(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmNotify(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmParentNotify(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmParentNotify(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmDrawItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmDrawItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmMeasureItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmMeasureItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCompareItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCompareItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmDeleteItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmDeleteItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmVKeyToItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmVKeyToItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCharToItem(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCharToItem(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmHScroll(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmHScroll(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmVScroll(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmVScroll(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorBtn(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorBtn(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorDlg(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorDlg(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorEdit(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorEdit(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorListBox(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorListBox(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorMsgBox(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorMsgBox(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorScrollBar(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorScrollBar(hwndChild, uMsg, wParam, lParam, bHandled);
  }
  
  inline LRESULT OnOcmCtlColorStatic(HWND hwndChild, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
  {
    return baseHookClass::OnOcmCtlColorStatic(hwndChild, uMsg, wParam, lParam, bHandled);
  }
};  // class CMessageReflectionHandlerT : public CMessageReflectionHandlerImplT<T>

} // namespace mhfx

#endif // !defined(__MESSAGEREFLECTIONHANDLER_H__INCLUDED__)

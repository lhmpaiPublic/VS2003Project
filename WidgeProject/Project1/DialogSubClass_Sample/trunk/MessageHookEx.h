/** @file MessageHookEx.h
 *
 *	@brief  Definition of CMessageHookExImplT
 *
 *          The extension of CMessageHookImplT
 *
 *          1)  provides extehnded HookEx() and UnhookEx() which calls Hook() and Unhook() internally
 *              but also they calls overrideable member functions for easier initialization and cleanup
 *              before and after calling Hook() or Unhook().
 *              these member functions are PreHook(HWND), PostHook(HWND), PreUnhook(HWND) and PostUnhook(HWND)
 *              unlike the other three overrideable member functions, PostHook(HWND) member is not called directly
 *              inside HookEx() but it rather be scheduled to be called later by posting _UWM_SCHEDULE_POST_HOOK_MFC_
 *              message.
 *              it is designed in this way to avoid the runtime error caused when it is used in MFC's PreSubclassWindow()
 *              and a new window other than one which is sublcassed need to be created as initialization process.
 *
 *          2)  HookEx(HWND, BOOL bDoNotHook = FALSE) provide option not to subclass the target window and 
 *              to performs initialization process only. this option give the multiple hook classes to share
 *              the hook message map in multiple inheritance case therefore the redundancy of unnecessary muliple subclassing
 *              as well as cyclic self invocations (which in turn causes stack overflow) in certain case can be eliminated
 *
 *          3)  defined MHM_GET_HOOK_OBJECT user message and its handler so that hook object can be retrieved
 *              even if only HWND of the target window is known at the moment
 *              but be aware that the returned value is the pointer to object of T class thus if it is casted
 *              (reinterpret_cast) into the other class than T class there will be big chances to assert error
 *
 *          4)  Added BOOL bScheduledPostHookMFC = FALSE as last argument of HookEx() function to control whether or not
 *              using PostHook() sheduleing explained in 1) above. By default, PostHook() will be directly executed.
 *              So set this parameter as TRUE explicitly when calling HookEx() in MFC's PreSubclassWindow()
 *              
 *          5)  Added WaitForSubclassed_MFC() to remedy MFC's PreSubclassWindow() problem
 *              (can not create any child window in PreSubclassWindow())
 *
 *  @reference
 *           MFC's window procedure subclassing (http://www.microsoft.com/msj/0699/c/c0699.aspx)
 *            
 *
 *	@author JaeWook Choi
 *	@version 1.11
 *
 *  @history
 *    1.11    - changed the second template parameter name from TDiscerner to TImpl
 *            - cast down to TImpl, not to T, when calling one of override member functions (PreHook(), PostHook(), PreUnhook() and PostUnhook())
 *              to solve ambiguity call error (error C2385) in mutiple mix-in inheritance
 * 
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */
#if !defined(__MESSAGEHOOKEX_H__INCLUDED__)
#define __MESSAGEHOOKEX_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "MessageHook.h"

////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef DECLARE_USER_MESSAGE
#define DECLARE_USER_MESSAGE(name) \
static const UINT name = ::RegisterWindowMessage(name##_MSG);
#endif  // #ifndef DECLARE_USER_MESSAGE

#define MHM_GET_HOOK_OBJECT_MSG           _T("MHM_GET_HOOK_OBJECT_MSG-{440A9A55-EDF6-4590-968D-C6CEB85F2460}")
#define MHM_WAIT_FOR_SUBCLASSED_MFC_MSG   _T("MHM_WAIT_FOR_SUBCLASSED_MFC_MSG-{440A9A55-EDF6-4590-968D-C6CEB85F2460}")

// internal use only
#define _UWM_SCHEDULE_POST_HOOK_MFC__MSG  _T("_UWM_SCHEDULE_POST_HOOK_MFC__MSG-{440A9A55-EDF6-4590-968D-C6CEB85F2460}")


/**************************************************************
 *                           MHM_GET_HOOK_OBJECT
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  ignored, 0
 * Result:
 *      LRESULT: (LRESULT)(LPVOID)(T *)pHookObj, pointer to T object
 * Effect:
 *      Obtain the pointer to the object of "T class"
 *      (not CMessageHookImplT<T>-derived class but CMessageHookExImplT<T>-derived class)
 *      the returned pointer is VALID ONLY while the target window is subclassed
 *      by the hook object and not destroyed
 **************************************************************/
DECLARE_USER_MESSAGE(MHM_GET_HOOK_OBJECT)

/**************************************************************
 *                           MHM_WAIT_FOR_SUBCLASSED_MFC
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  ignored, 0
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      Wait for completing PostHook() call (MFC use only)
 **************************************************************/
DECLARE_USER_MESSAGE(MHM_WAIT_FOR_SUBCLASSED_MFC)

/**************************************************************
 *                           _UWM_SCHEDULE_POST_HOOK_MFC_
 * Inputs:
 *      WPARAM:  ignored, 0
 *      LPARAM:  (LPARAM)(HWND)hWnd, handle to the window
 * Result:
 *      LRESULT: Logically void, 0, always
 * Effect:
 *      Schedule PostHook() call (INTERNAL use only)
 **************************************************************/
DECLARE_USER_MESSAGE(_UWM_SCHEDULE_POST_HOOK_MFC_)

////////////////////////////////////////////////////////////////////////////////////////////////////

namespace mhfx
{

template <class T, class TImpl>
class MH_NO_VTABLE CMessageHookExImplT : public CMessageHookImplT<T, TImpl>
{
  typedef CMessageHookImplT<T, TImpl> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CMessageHookExImplT)
    MESSAGE_HANDLER(MHM_GET_HOOK_OBJECT,          OnGetHookObject)
    MESSAGE_HANDLER(MHM_WAIT_FOR_SUBCLASSED_MFC,  OnWaitForSubclassed_MFC)
    MESSAGE_HANDLER(_UWM_SCHEDULE_POST_HOOK_MFC_, _On_SchedulePostHook_MFC)
  END_MSG_HOOK_MAP()

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // variables
private:

  // to remedy MFC's PreSubclassWindow() problem ( can not create any child window in PreSubclassWindow() )
  BOOL m_bPostHookExecuted;

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // c'tor
public:

  CMessageHookExImplT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete), m_bPostHookExecuted(FALSE)
  {
  }

  // d'tor

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
public:

  // to remedy MFC's PreSubclassWindow() problem ( can not create any child window in PreSubclassWindow() )
  void WaitForSubclassed_MFC()
  {
    ASSERT( ::IsWindow( GetHwndHooked() ) );
    ::SendMessage(GetHwndHooked(), MHM_WAIT_FOR_SUBCLASSED_MFC, 0, 0);
  }

 ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
protected:

  BOOL HookEx(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    TImpl *pTImpl = static_cast<TImpl *>(this);
    pTImpl;

    if( !::IsWindow(hWnd) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    if( !pTImpl->PreHook(hWnd) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    if(bDoNotHook)
    {
      pTImpl->PostHook(hWnd);
      m_bPostHookExecuted = TRUE;

      return TRUE;
    }

    if(bScheduledPostHookMFC)
    {
      _SchedulePostHook_MFC(hWnd);

      return Hook(hWnd);
    }
    else
    {
      BOOL bHook = Hook(hWnd);
      if(!bHook)
        return FALSE;

      pTImpl->PostHook(hWnd);
      m_bPostHookExecuted = TRUE;
    }

    return TRUE;
  }

  HWND UnhookEx()
  {
    TImpl *pTImpl = static_cast<TImpl *>(this);
    pTImpl;

    if( !IsHookedByMe() )
    {
      // bDoNotHook flag was set when HookEx(HWND, TRUE) was invoked
      // in this case UnhookEx() is not supposed to be called
      // (bDoNotHook flag is intended to be used only in Mix-In style (permanent) subclassing)
      // so do nothing and retun NULL

      return NULL;
    }

    pTImpl->PreUnhook( GetHwndHooked() );

    HWND hWnd = Unhook();

    pTImpl->PostUnhook(hWnd);

    m_bPostHookExecuted = FALSE;

    return hWnd;
  }
  
  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
public:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // properties
protected:

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // overrides
public:

  BOOL PreHook(HWND hWnd)
  {
    ASSERT( ::IsWindow(hWnd) );

    return TRUE;
  }

  void PostHook(HWND hWnd)
  {
    ASSERT( ::IsWindow(hWnd) );
  }

  void PreUnhook(HWND hWnd)
  {
    ASSERT( ::IsWindow(hWnd) );
  }

  void PostUnhook(HWND hWnd)
  {
    ASSERT( ::IsWindow(hWnd) );
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // do not allow
private:

  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
  // implementations
protected:

  inline void _SchedulePostHook_MFC(HWND hWnd)
  {
    ASSERT( ::IsWindow(hWnd) );
    
    ::PostMessage(hWnd, _UWM_SCHEDULE_POST_HOOK_MFC_, 0, (LPARAM)hWnd);
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // implementations
private:

  LRESULT OnGetHookObject(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & /*bHandled*/)
  {
    uMsg;
    ASSERT(MHM_GET_HOOK_OBJECT == uMsg);
    
    // downcasting to return the pointer to T object
    T *pT = static_cast<T *>(this);
    pT;
    
    return (LRESULT)(LPVOID)pT;
  }

  LRESULT OnWaitForSubclassed_MFC(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    // DO NOT EAT
    bHandled = FALSE;

    uMsg;
    ASSERT(MHM_WAIT_FOR_SUBCLASSED_MFC == uMsg);

    while(!m_bPostHookExecuted)
    {
      if(!_PeekAndPump())
        break;
    }
    
    return 0;
  }
  
  LRESULT _On_SchedulePostHook_MFC(UINT uMsg, WPARAM /*wParam*/, LPARAM lParam, BOOL & bHandled)
  {
    // DO NOT EAT
    bHandled = FALSE;

    uMsg;
    ASSERT(_UWM_SCHEDULE_POST_HOOK_MFC_ == uMsg);

    TImpl *pTImpl = static_cast<TImpl *>(this);
    pTImpl;

    HWND hWnd = reinterpret_cast<HWND>(lParam);

    pTImpl->PostHook(hWnd);
    m_bPostHookExecuted = TRUE;
    
    return 0;
  }

  // message pumping
  BOOL _PeekAndPump()
  {
    static MSG msg;
    
    if(::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
    {
      if(::GetMessage(&msg, NULL, NULL, NULL))
      {
        ::TranslateMessage(&msg);
        ::DispatchMessage(&msg);
      }
      else
        return FALSE; // WM_QUIT
    }
    
    return TRUE;
  }

};  // class MH_NO_VTABLE CMessageHookExImplT : public CMessageHookExT<T, TImpl>

////////////////////////////////////////////////////////////////////////////////////////////////////

template<class T, class TImpl>
class MH_NO_VTABLE CMessageHookExT : public CMessageHookExImplT<T, TImpl>
{
  typedef CMessageHookExImplT<T, TImpl> baseHookClass;

  BEGIN_MSG_HOOK_MAP(CMessageHookExT)
    CHAIN_MSG_HOOK_MAP(baseHookClass)
  END_MSG_HOOK_MAP()

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // c'tor
public:

  CMessageHookExT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete) { }

  // operations
public:

  inline HWND GetHwndHooked()
  {
    return baseHookClass::GetHwndHooked();
  }

  inline void SafeDelete()
  {
    baseHookClass::SafeDelete();
  }

  inline void WaitForSubclassed_MFC()
  {
    baseHookClass::WaitForSubclassed_MFC();
  }

  // operation
protected:

  inline BOOL HookEx(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE)
  {
    return baseHookClass::HookEx(hWnd, bDoNotHook, bScheduledPostHookMFC);
  }

  inline HWND UnhookEx()
  {
    return baseHookClass::UnhookEx();
  }

  // properties
public:
  
  inline BOOL IsHookedByMe()
  {
    return baseHookClass::IsHookedByMe();
  }

  // overrides
public:

  inline BOOL PreHook(HWND hWnd)
  {
    return baseHookClass::PreHook(hWnd);
  }

  inline void PostHook(HWND hWnd)
  {
    baseHookClass::PostHook(hWnd);
  }

  inline void PreUnhook(HWND hWnd)
  {
    baseHookClass::PreUnhook(hWnd);
  }

  inline void PostUnhook(HWND hWnd)
  {
    baseHookClass::PostUnhook(hWnd);
  }
  
};  // class MH_NO_VTABLE CMessageHookExT : public CMessageHookImplT<T, TImpl>

} // namespace mhfx

////////////////////////////////////////////////////////////////////////////////////////////////////

#endif  // #if !defined(__MESSAGEHOOKEX_H__INCLUDED__)
/** @file SubclassControlImpl.h
 *
 *	@brief  Definition of CSubclassControlImpl
 *
 *	@author JaeWook Choi
 *	@version 0.90
 *
 *  @history
 *    0.90 (2005.06.27) - Initial release
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__SUBCLASSCONTROLIMPL_H__INCLUDED__)
#define __SUBCLASSCONTROLIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "MessageHook.h"
using mhfx::CMessageHookImplT;

////////////////////////////////////////////////////////////////////////////////////////////////////
// Macro definition for controls to be subclassed
////////////////////////////////////////////////////////////////////////////////////////////////////
//
// example)
//
// BEGIN_SUBCLASS_CONTROL_MAP(thisClass)
//   SUBCLASS_CONTROL(IDC_EDIT, c_edColor)
//   ...
//   SUBLCASS_CONTROL(IDC_BUTTON, c_pbHello)
// END_SUBCLASS_CONTROL_MAP()
//
////////////////////////////////////////////////////////////////////////////////////////////////////
#define BEGIN_SUBCLASS_CONTROL_MAP(thisClass) \
  public: \
  void DoSubclassControl(UINT nCtlID = (UINT)-1, HWND hwndCreated = NULL) \
	{ \
    nCtlID; \
    hwndCreated;

#define SUBCLASS_CONTROL(nID, obj) \
	if(hwndCreated) \
  { \
    if(nCtlID == nID) \
      _SubclassControl(hwndCreated, obj); \
  } \
  else \
  { \
    _SubclassControl(::GetDlgItem(m_hWnd, nID), obj); \
  }

#define END_SUBCLASS_CONTROL_MAP() \
	}

////////////////////////////////////////////////////////////////////////////////////////////////////

namespace mhfx
{

template<class T>
class MH_NO_VTABLE CSubclassControlImpl : public CMessageHookImplT<CSubclassControlImpl>
{
  typedef CSubclassControlImpl                     thisClass;
  typedef CMessageHookImplT<CSubclassControlImpl>  baseHookClass;

  BEGIN_MSG_HOOK_MAP(thisClass)
    MESSAGE_HANDLER(WM_INITDIALOG,  OnInitDialog)
  END_MSG_HOOK_MAP()

  // overrides
public:

  void DoSubclassControl(UINT nCtlID, HWND hwndCreated)
	{
    nCtlID;
    hwndCreated;

    ASSERT(FALSE);
    // provide override DoSubclassControl() using macro in class T
    //
    // example)
    //
    // BEGIN_SUBCLASS_CONTROL_MAP(thisClass)
    //   SUBCLASS_CONTROL(IDC_EDIT, c_edColor)
    //   ...
    //   SUBLCASS_CONTROL(IDC_BUTTON, c_pbHello)
    // END_SUBCLASS_CONTROL_MAP()
  }

protected:
  
  // static helper for full control subclassing
  // of CWindowImpl-derived (ATL/WTL) or CWnd-derived (MFC) controls
	template <class TControl>
	static void _SubclassControl(HWND hwndCreated, TControl & ctrl)
	{
		if(ctrl.m_hWnd == NULL)
		{
			ctrl.SubclassWindow(hwndCreated);
		}
	}

  // data member
private:

  HHOOK m_hHook;

  static thisClass * pThis;
  
  // c'tor
public:

  CSubclassControlImpl() : baseHookClass(FALSE), m_hHook(NULL)
  {
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // ************
    // *** NOTE ***
    // ************
    //
    // this class is intended to be mixed only into either MFC's CDialog-derived class
    // or ATL/WTL's CDialogImpl-derived class
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    T::IDD;
  }

  // operations
public:

  // this member fuction must be called *** AT THE END *** of PreSubclassWindow() function
  // in user's CDialog-derived or CDialogImpl-derived class
  void SetSubclassControlHook(HWND hWnd)
  {
    ASSERT(::IsWindow(hWnd));
    
    // to receive WM_INITDIALOG message to remove CBT hook
    baseHookClass::Hook(hWnd);

    _HookCBT();
  }

  // implementations
private:

  BOOL _HookCBT()
  {
    XCriticalSection::Enter();
    ASSERT(NULL == thisClass::pThis);
    thisClass::pThis = this;

    // to set up CBT hook
    m_hHook = ::SetWindowsHookEx(WH_CBT, &CBTHookProc, NULL, ::GetCurrentThreadId());

    if(NULL == m_hHook)
    {
      ASSERT(FALSE);
      return FALSE;
    }
    
    return TRUE;
  }

  void _UnhookCBT()
  {
    if(NULL == m_hHook)
      return; // it has been already removed
    
    // to remove CBT hook
    ::UnhookWindowsHookEx(m_hHook);
    m_hHook = NULL;

    ASSERT(NULL != thisClass::pThis);
    thisClass::pThis = NULL;
    XCriticalSection::Leave();
  }

  inline HHOOK _GetHHOOK() const
  {
    return m_hHook;
  }

  LRESULT OnInitDialog(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL & bHandled)
  {
    ASSERT(WM_INITDIALOG == uMsg);
    uMsg;

    // it will be called before CDialogImpl<T>::OnInitDialog() handler (ATL/WTL) or
    // CDialog::OnInitDialog() handler (MFC) get called
    bHandled = FALSE; // do not eat

    // to remove CBT hook
    _UnhookCBT();
    
    return 0;
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////
  // CBTHookProc
  ////////////////////////////////////////////////////////////////////////////////////////////////////
  static LRESULT CALLBACK CBTHookProc(int nCode, WPARAM wParam, LPARAM lParam)
  {
    ASSERT(NULL != thisClass::pThis);

		if(HCBT_CREATEWND == nCode)
    {
      HWND hwndCreated = (HWND)wParam;
      LPCBT_CREATEWND lpccw = (LPCBT_CREATEWND)lParam;
      
      T * pT = static_cast<T *>(thisClass::pThis);
      pT;
      
      if( pT && lpccw->lpcs->hwndParent == thisClass::pThis->GetHwndHooked() )
      {
        UINT nIDCtrl = (UINT_PTR)lpccw->lpcs->hMenu;
        
        // to look-up SUBCLASS_CONTROL_MAP then subclass the control
        // if an matching SUBCLASS_CONTROL entry is found
        pT->DoSubclassControl(nIDCtrl, hwndCreated);
      }
		}
		
    return ::CallNextHookEx(thisClass::pThis->_GetHHOOK(), nCode, wParam, lParam);
  }

  ////////////////////////////////////////////////////////////////////////////////////////////////////
  // Singleton CriticalSection to guard thisClass::pThis
  ////////////////////////////////////////////////////////////////////////////////////////////////////
  class XCriticalSection
  {
    // operations
  public:
    static void Enter() { ::EnterCriticalSection( &XCriticalSection::Instance().m_cs ); }
    static void Leave() { ::LeaveCriticalSection( &XCriticalSection::Instance().m_cs ); }
    
    // data member
  private:
    CRITICAL_SECTION m_cs;
    
    // c'tor
  private:
    XCriticalSection() { ::InitializeCriticalSection(&m_cs); }
    
    // d'tor
  public:
    ~XCriticalSection() { ::DeleteCriticalSection(&m_cs); }
    
    // singleton accessor
  private:
    static XCriticalSection & Instance()
    {
      static XCriticalSection instance;
      return instance;
    }
  };  // class XCriticalSection
  ////////////////////////////////////////////////////////////////////////////////////////////////////
  
};  // class MH_NO_VTABLE CSubclassControlImpl : public CMessageHookImplT<CSubclassControlImpl>

template<class T>
CSubclassControlImpl<T> * CSubclassControlImpl<T>::pThis = NULL;

} // namespace mhfx

#endif  // #define __SUBCLASSCONTROLIMPL_H__INCLUDED__

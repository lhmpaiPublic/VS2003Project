/** @file MessageHook.h
 *
 *	@brief  Definition of CMessageHookImplT
 *
 *          This class can be used to convert virtually any window-related class which is
 *          dependent on the specific library (MFC, ATL, WTL and so on) to PURE WIN32 version
 *          the converted new class will be deployable in any WIN32 environment easily
 *
 *          it can be used in one out of the following three forms
 *
 *            1) inheritance
 *            2) containment
 *            3) dynamic creation on the heap with auto delete flag set
 *
 *          ** IMPORTANT NOTE **
 *
 *            - in the "1) inheritance" and "2) containment" form of usages,
 *              only Hook() and GetHwndHooked() memeber functions are allowed to be use
 *
 *            - IOW, Unhook(), IsHookedByMe() and SafeDelete() member functions are only suppoed
 *              to be used in the "3) dynamic creation on the heap with auto delete flag set" form of usage
 *
 *	@author JaeWook Choi
 *	@version 1.22
 *
 *  @history
 *    1.22 (06.28.2005) - added SuperWindowProc_() to call into the appropriate window procedure in multiple min-in style subclassing
 *                      - added CHAIN_MSG_HOOK_MAPS_BEGIN and CHAIN_MSG_HOOK_MAPS_END macro definition to use in BEGIN_MSG_HOOK_MAP/END_MSG_HOOK_MAP
 *                        it allow multiple chained subclassing class's message handler get called in min-in style subclassing
 *    1.21              - changed the second template parameter name from TDiscerner to TImpl
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__MESSAGEHOOK_H__INCLUDED__)
#define __MESSAGEHOOK_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef _MHFX_NO_PRAGMA_WARNINGS
#pragma warning( disable : 4097 )   // typedef-name 'identifier1' used as synonym for class-name 'identifier2'
#pragma warning( disable : 4786 )   // 'identifier' : identifier was truncated to 'number' characters in the debug information
#endif  // #ifndef _MHFX_NO_PRAGMA_WARNINGS

////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef     ASSERT
  #ifdef    ATLASSERT
    #define ASSERT      ATLASSERT
  #else     // #ifdef ATLASSERT
    #define ASSERT(exp)	((void)0)
    #define ATLASSERT   ASSERT
  #endif    // #ifdef ATLASSERT
#endif	    // #ifndef ASSERT

#ifndef     TRACE
  #ifdef    ATLTRACE
    #define TRACE       ATLTRACE
  #else     // #ifdef ATLTRACE
    #define TRACE				((void)0)
    #define ATLTRACE    TRACE
  #endif    // #ifdef ATLTRACE
#endif	    // #ifndef TRACE

#ifndef     VERIFY
  #ifdef    _DEBUG
    #define VERIFY(f)   ASSERT(f)
  #else     // #ifdef _DEBUG
    #define VERIFY(f)   ((void)(f))
  #endif    // #ifdef _DEBUG
#endif      // #ifndef VERIFY

#ifdef _MHFX_DISABLE_NO_VTABLE
#define MH_NO_VTABLE
#else
#define MH_NO_VTABLE __declspec(novtable)
#endif

//#ifndef AFX_NOVTABLE
//#define AFX_NOVTABLE  MH_NO_VTABLE
//#endif  // #ifndef AFX_NOVTABLE
//
//#ifndef ATL_NO_VTABLE
//#define ATL_NO_VTABLE MH_NO_VTABLE
//#endif  // #ifndef ATL_NO_VTABLE


////////////////////////////////////////////////////////////////////////////////////////////////////

namespace mhfx
{

/**
 *	@brief CMessageHookImplT<T, TDiscerner> class.
 *
 *	Reference:
 *	1) Thunking WndProcs in ATL By Fritz Onion (http://www.pluralsight.com/fritz/Articles/cpprep0399.htm)
 *	2) A freeware MFC class to support MFC subclassing By PJ Naughter (http://www.naughter.com/hookwnd.html)
 *	3) Pluggable Event Handler By William E. Kempf (http://www.codeproject.com/miscctrl/subclasswnd.asp)
 *
 *  TDiscerner template parameter is used to solve ambiguity issue in the case of multiple inheritance usage
 *
 */
template<class T, class TImpl = T>
class MH_NO_VTABLE  CMessageHookImplT
{
	////////////////////////////////////////////////////////////////////////////////////////////////////
private:

	/**	@brief The WndProcThunk struct
	 *	Wndproc Thunking:
	 *		change the window procedure to accept the C++ class as a parameter instead of
	 *		the window handle by altering incoming HWND parameter on the stack (located at exp+0x04)
	 *		to be the pointer of the C++ class instance associated with that window
	 *		using an assembly language thunk as shown below
	 *
	 *		mov dword ptr [esp+0x4], pThis
	 *		jmp WndProc
	 */
	struct WndProcThunk
	{

#if defined(_M_IX86)

#pragma pack(push, 1)
		struct _WndProcThunk
		{
			DWORD   m_mov;          // mov dword ptr [esp+0x4], pThis (esp+0x4 is hWnd)
			DWORD   m_this;         //
			BYTE    m_jmp;          // jmp WndProc
      DWORD   m_relproc;      // relative jmp
    };	// struct _WndProcThunk
#pragma pack(pop)
    
#elif defined (_M_ALPHA)
    // For ALPHA we will stick the this pointer into a0, which is where
    // the HWND is.  However, we don't actually need the HWND so this is OK.
    
#pragma pack(push,4)
    struct _WndProcThunk //this should come out to 20 bytes
    {
      DWORD ldah_at;      //  ldah    at, HIWORD(func)
      DWORD ldah_a0;      //  ldah    a0, HIWORD(this)
      DWORD lda_at;       //  lda     at, LOWORD(func)(at)
      DWORD lda_a0;       //  lda     a0, LOWORD(this)(a0)
      DWORD jmp;          //  jmp     zero,(at),0
    };
#pragma pack(pop)

#else

#error Only Alpha and X86 supported

#endif	// #if defined(_M_IX86)
		
		_WndProcThunk thunk;
		
		void Init(WNDPROC proc, void *pThis)
		{

#if defined(_M_IX86)

      thunk.m_mov     = 0x042444C7;  // C7 44 24 04
      thunk.m_this    = (DWORD)pThis;
      thunk.m_jmp     = 0xe9;
      thunk.m_relproc = (int)proc - ((int)this+sizeof(_WndProcThunk));
      
#elif defined (_M_ALPHA)
      
      thunk.ldah_at = (0x279f0000 | HIWORD(proc))   + (LOWORD(proc)>>15);
      thunk.ldah_a0 = (0x261f0000 | HIWORD(pThis))  + (LOWORD(pThis)>>15);
      thunk.lda_at  =  0x239c0000 | LOWORD(proc);
      thunk.lda_a0  =  0x22100000 | LOWORD(pThis);
      thunk.jmp     =  0x6bfc0000;
      
#endif	// #if defined(_M_IX86)
      
      // write block from data cache and flush from instruction cache
      ::FlushInstructionCache( ::GetCurrentProcess(), &thunk, sizeof(thunk) );
    }
	};	// struct WndProcThunk

	////////////////////////////////////////////////////////////////////////////////////////////////////

private:
	BOOL m_bHookInstalled;
	BOOL m_bAutoDelete;

	WndProcThunk m_thunk;

	WNDPROC m_pfnSuperWindowProc;
	HWND m_hwndHooked;

	////////////////////////////////////////////////////////////////////////////////////////////////////

public:

	/** The CMessageHookImplT() function
	 *
	 *	c'tor
	 *
	 *	@param bAutoDelete [in] a parameter of type BOOL	Specifies whether or not the class should be automatically deleted on receiving WM_NCDESTROY
	 */
	CMessageHookImplT(BOOL bAutoDelete = FALSE)
		: m_bAutoDelete(bAutoDelete), m_hwndHooked(NULL), m_pfnSuperWindowProc(::DefWindowProc), m_bHookInstalled(FALSE)
	{
	}
		
protected:

	/** The ~CMessageHookImplT() function
	 *
	 *	d'tor (no virtual)
	 *
	 *	d'tor - it is only allowed to be deleted either by self or by using SafeDelete() member function
	 */
	~CMessageHookImplT()
	{
		if(m_bHookInstalled && IsHookedByMe())
			Unhook();
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////

	// operations
public:

	/**	@brief The CMessageHookImplT<T, TImpl>::GetHwndHooked() function
	 *	return the hooked window's handle
	 *	
	 *
	 *	@return HWND return the hooked window's handle
	 *
	 */
	inline HWND GetHwndHooked_() const
  {
    return m_hwndHooked;
  }

  inline HWND GetHwndHooked()/* const*/
  {
    T *pT = static_cast<T *>(this);	// downcasting

    // this override version of GetHwndHooked() along with ACTIVE_CHAIN_MSG_HOOK_MAP() macro solve
    // the race condition problem and the redundant multiple instance subclassings issue
    // as well as ambiguity problem in the mix-in style multiple subclassing
    // without altering the context of original codes

    return pT->GetHwndHooked_();
  }

	/**
	 *	SafeDelete()
	 *
	 *
	 *	you must invoke SafeDelete() only if the instance is created on the heap memory, not on the stack memory
	 *
	 */
	inline void SafeDelete()
	{
		if( ::DefWindowProc == m_pfnSuperWindowProc )
		{
			// delete self, only if no hook is found to be installed
			//  a) before hook(), or
			//  b) after successful unhook()
      //
      // ***note*** multi-level class inheritance problem
      // the d'tor of the class that is derived from the derived class from CMessageHookImplT will not be invoked
      //
      // ***solution found***
      //
      // template<class T>
      // class CDerivedA : public CMessageHookImplT<T, CDerivedA> { };
      //
      // template<class T>
      // class CDerivedB : public CMessageHookImplT<T, CDerivedB> { };
      //
      // class CDerivedAgain : public CDerivedA<CDerivedAgain>, public CDerivedB<CDerivedAgain> { };
      //
      // ***this solution is now applied to define WTL mix-in style class
      //
			T *pT = static_cast<T *>(this);	// downcasting is required since d'tor is not virtual

			delete pT;
		}
		else
		{
			// if hook is installed, set auto delete flag on
			m_bAutoDelete = TRUE;
		}
	}

  ////////////////////////////////////////////////////////////////////////////////////////////////////

  // operations
protected:

	/**
	 *	Hook()
	 *
	 *	@param HWND hWnd [in] specifies the window handle which is being hooked (subclassed)
	 *
	 *	@return BOOL TRUE if the hook was installed successfully
   *
   *  ** NOTE **
   *  the following seperating initialization code from hooking procedure (IMPORTANT NOTE below) concept
   *  is now implemented in CMessageHookExImplT class (refer to "MessageHookEx.h") with some extent as form of
   *  PreHook(), PostHook(), PreUnhook() and PostUnhook() member function of CMessageHookExImplT class
   *
   *  ** IMPORTANT NOTE **
   *
   *  DO NOT OVERRIDE Hook(HWND) member in the derived class for extra intialization purpose
   *  instead you should add XXX_Init(HWND, ...) member for that purpose then call Hook(HWND)
   *  from the supplied XXX_Init(HWND, ...) member function
   *  IOW, you should separate extra intialization process from instance subclassing process
   *
   *  (example)
   *  class CDerivedHook : CMessageHookT<CDerivedHook>
   *  {
   *    ...
   *    // operations
   *  public:
   *
   *    BOOL DerivedHook_Init(HWND hWnd, HINSTANCE hInstance)
   *    {
   *      if( !Init(hWnd, hInstance) )
   *        return FALSE;
   *
   *      return Hook(hWnd);
   *    }
   *    ...
   *
   *    // implementations
   *  protected:
   *
   *    BOOL Init(HWND hWnd, HINSTANCE hInstance)
   *    {
   *      // some initializations
   *      ...
   *      return TRUE;
   *    }
   *    ...
   *  };
	 *
   *  (NOTE)
   *
   *  Since XXX_Init(HWND, ...) member, once it has been added in the derived class, might be used
   *  in MFC's CWnd::PreSubclassWindow(), be aware that a run-time error can be caused if you create
   *  any child window(s) in the XXX_Init(HWND, ...) member function when CWnd::PreSubclassWindow()
   *  was called as a part of MFC's dynamic creation procedure
   *
   *  reference : ( http://www.microsoft.com/msj/0699/c/c0699.aspx )
   *
	 */
	BOOL Hook(HWND hWnd)
	{
		if ( NULL == hWnd || ( NULL != hWnd && !::IsWindow(hWnd) ) )
		{
			return FALSE;
		}
		
		// to initialize thunk and calculate offset for jmp command
		m_thunk.Init( CMessageHookImplT<T, TImpl>::WindowProc, this );

		// to cheat the compiler so that it think of thunk as WNDPROC
		WNDPROC pProc = reinterpret_cast<WNDPROC>( &m_thunk.thunk );

		// to set thunk for the window procedure
		// note) window (hWnd) must belong to the same process as the calling thread
		WNDPROC pfnWndProc = reinterpret_cast<WNDPROC>( ::SetWindowLong( hWnd, GWL_WNDPROC, reinterpret_cast<LONG>(pProc) ) );
		if (NULL == pfnWndProc)
			return FALSE;
		
		m_pfnSuperWindowProc = pfnWndProc;
		m_hwndHooked = hWnd;
		
		return ( m_bHookInstalled = TRUE );
	}

	/**
	 *	Unhook()
	 *
	 *
	 *	@return HWND the window handle from which the hook was being uninstalled
	 *
   *  ** IMPORTANT NOTE **
   *
   *  DO NOT OVERRIDE Unhook() member in the derived class for extra clean-up purpose
   *  instead you should add XXX_Term(...) member for that purpose then call Unhook()
   *  from the supplied XXX_Term(...) member function
   *  IOW, you should separate extra clean-up process from instance unsubclassing process
   *
   *  (example)
   *  class CDerivedHook : CMessageHookT<CDerivedHook>
   *  {
   *    ...
   *    // operations
   *  public:
   *
   *    HWND DerivedHook_Term()
   *    {
   *      Term( GetHwndHooked() );
   *
   *      return Unhook(hWnd);
   *    }
   *    ...
   *
   *    // implementations
   *  protected:
   *
   *    void Term(HWND hWnd)
   *    {
   *      // some clean-ups
   *      ...
   *    }
   *    ...
   *  };
   *
	 */
	HWND Unhook()
	{
		HWND hWnd = m_hwndHooked;
		
		// no more window messages will be directed to this instance's ProcessWindowMessage()
		m_bHookInstalled = FALSE;
		
		// When an application subclasses a subclassed window, it must remove the subclasses in the reverse order they were performed.
		// If the removal order is not reversed, an unrecoverable system error may occur.
		if ( IsHookedByMe() )
		{
			// to reset the original m_pfnSuperWindowProc for the window procedure
			// note) window (m_hwndHooked) must belong to the same process as the calling thread
			::SetWindowLong( m_hwndHooked, GWL_WNDPROC, reinterpret_cast<LONG>(m_pfnSuperWindowProc) );

			m_pfnSuperWindowProc = ::DefWindowProc;
			m_hwndHooked = NULL;
		}
		else
		{

#ifdef _DEBUG

      enum { BUF_SIZE = 64 };
      static TCHAR szClassName[BUF_SIZE];
      ::memset(szClassName, 0, BUF_SIZE);
      ::GetClassName(m_hwndHooked, szClassName, BUF_SIZE);

			TRACE(_T("Warning : CMessageHookImplT<T, TImpl>::Unhook()  [ %s ]\n\
        - Unsubclassing a unsubclassed window or Unsubclassing of the multiple subclasssed window is not in order.\n\
          Unless otherwise Unhook() is being invoked when the subclassed window is terminated (WM_NCDESTROY), you might be in trouble now.\n"), szClassName);

#endif  // #ifdef _DEBUG

			// to maintain the subclassing chain intact as this instance's thunk address had been used
			// by some other instance subclassing mechanism therefore this CMessageHookImplT<T, TImpl> (or -derived) instance
			// will be lasting till the moment of the termination of hooked window (either on exiting out of scope
			// or on receiving WM_NCDESTROY with m_bAutoDelete being set)
			// As a result, any other C++ object that may pointed and/or stored our m_thunk.thunk address
			// by instance subclassing will behave valid and any message directed to our m_thunk.thunk
			// will be correctly redirected again to m_pfnSuperWindowProc (original WNDPROC address of the subclassed window)
		}
		
		return hWnd;
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////

	// Attributes
public:
	/**	@brief The CMessageHookImplT<T, TImpl>::IsHookedByMe() function
	 *	Check whether or not the hook had been installed by this CMessageHookImplT<T, TImpl> or -derived object
	 *	
	 *
	 *	@return BOOL TRUE if the hook had been installed by this CMessageHookImplT<T, TImpl> or -derived object
	 *
	 */
	BOOL IsHookedByMe() const
	{
		if( NULL != m_hwndHooked && ::IsWindow(m_hwndHooked) )
		{
			WNDPROC pProc = reinterpret_cast<WNDPROC>( &m_thunk.thunk );
			WNDPROC pActiveProc = reinterpret_cast<WNDPROC>( ::GetWindowLong( m_hwndHooked, GWL_WNDPROC ) );
			
			return ( pProc == pActiveProc );
		}
		
		return FALSE;
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Overrides
	// derived class MUST implement its own ProcessWindowMessage()
public:
	inline BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
	{
		// to emulate polymorphism using template technique instead of virtual
		// and it should be faster and smaller by not using vtable
    //
		T *pT = static_cast<T *>(this);	// downcasting

		return pT->ProcessWindowMessage(uMsg, wParam, lParam, lResult);
	};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Implementation
public:
	inline LRESULT SuperWindowProc_(UINT uMsg, WPARAM wParam, LPARAM lParam) const
	{
    ASSERT( ::IsWindow(m_hwndHooked) );
		return ::CallWindowProc(m_pfnSuperWindowProc, m_hwndHooked, uMsg, wParam, lParam);
	}

protected:
	/**
	 *	SuperWindowProc()
	 *
	 *	@param UINT uMsg [in]		a parameter of type UINT
	 *	@param WPARAM wParam [in]	a parameter of type WPARAM
	 *	@param LPARAM lParam [in]	a parameter of type LPARAM
	 *
	 *	@return LRESULT 
	 *
	 *	derived classs can invoke SuperWindowProc() in order to control the order of message handlers
	 *
	 */
  inline LRESULT SuperWindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
  {
    T *pT = static_cast<T *>(this);	// downcasting

    // this override version of SuperWindowProc() along with ACTIVE_CHAIN_MSG_HOOK_MAP() macro solve
    // the race condition problem and the redundant multiple instance subclassings issue
    // as well as ambiguity problem in the mix-in style multiple subclassing
    // without altering the context of original codes

    return pT->SuperWindowProc_(uMsg, wParam, lParam);
  }

	////////////////////////////////////////////////////////////////////////////////////////////////////

  // implementations
private:
  
  /**	@brief The CMessageHookImplT<T, TImpl>::WindowProc() function
   *	
   *	@param	hWnd [in]	a parameter of type HWND Altered 
   *	@param	uMsg [in]	a parameter of type UINT 
   *	@param	wParam [in]	a parameter of type WPARAM 
   *	@param	lParam [in]	a parameter of type LPARAM 
   *
   *	@return LRESULT
   */
  static LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
  {
    CMessageHookImplT<T, TImpl> *pThis = reinterpret_cast<CMessageHookImplT<T, TImpl> *>(hWnd);
    ASSERT( pThis );
    
    BOOL bHandled = FALSE;
    LRESULT lResult = 0;
    if(pThis->m_bHookInstalled)
      bHandled = pThis->ProcessWindowMessage(uMsg, wParam, lParam, lResult);
    
    if (!bHandled)
    {
      // to do the default processing if the window message has not been handled
      
      if (WM_NCDESTROY == uMsg && pThis->m_bAutoDelete)
      {
        // WM_NCDESTROY must be taken care separately from other window messages since, in some case,
        // invoking pThis->SuperWindowProc(WM_NCDESTROY, ...) could deallocate pThis and invalidate the pointer
        lResult = pThis->SuperWindowProc(uMsg, wParam, lParam);
        
        // auto delete 
        //
        // ***note*** multi-level class inheritance problem
        // the d'tor of the class that is derived from the derived class from CMessageHookImplT will not be invoked
        //
        // ***solution found***
        //
        // template<class T>
        // class CDerivedA : public CMessageHookImplT<T, CDerivedA> { };
        //
        // template<class T>
        // class CDerivedB : public CMessageHookImplT<T, CDerivedB> { };
        //
        // class CDerivedAgain : public CDerivedA<CDerivedAgain>, public CDerivedB<CDerivedAgain> { };
        //
        // ***this solution is now applied to define WTL mix-in style class
        //

        T *pT = static_cast<T *>(pThis);	// downcasting is required since d'tor is not virtual
        delete pT;
        pThis = pT = NULL;
        
        return lResult;
      }
      
      lResult = pThis->SuperWindowProc(uMsg, wParam, lParam);
    }
    
    return lResult;
  }   
  
  // do not allow
protected:

	CMessageHookImplT(const CMessageHookImplT<T, TImpl> &);
	CMessageHookImplT<T, TImpl> & operator = (const CMessageHookImplT<T, TImpl> &);

  // support for the extended CMessageHookExImplT<T, TImpl> class
protected:

  // added to make ACTIVE_CHAIN_MSG_HOOK_MAP() macro work seamlessly in both CMessageHookT-derived class and CMessageHookExT-derived class
  inline BOOL HookEx(HWND /*hWnd*/, BOOL /*bDoNotHook*/, BOOL /*bScheduledPostHookMFC*/)
  {
    // this HookEx(HWND, BOOL) member function
    //
    //  a)  should not be called in CMessageHookT-derived class and it will assert FALSE here when it is called
    //
    //  b)  will be always overridden in CMessageHookExT-derived class thus it won't be never called
    //
    ASSERT(FALSE);

    return FALSE;
  }

  // added due to the same reason as HookEx() above
  inline void WaitForSubclassed_MFC()
  {
    ASSERT(FALSE);
  }

};	// class MH_NO_VTABLE  CMessageHookImplT

////////////////////////////////////////////////////////////////////////////////////////////////////

template<class T, class TImpl = T>
class MH_NO_VTABLE CMessageHookT : public CMessageHookImplT<T, TImpl>
{
  typedef CMessageHookImplT<T, TImpl> baseHookClass;

  // c'tor
public:

  CMessageHookT(BOOL bAutoDelete = FALSE) : baseHookClass(bAutoDelete) { }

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

  // operation
protected:

  inline BOOL Hook(HWND hWnd)
  {
    return baseHookClass::Hook(hWnd);
  }

  inline HWND Unhook()
  {
    return baseHookClass::Unhook();
  }

  // properties
public:
  
  inline BOOL IsHookedByMe()
  {
    return baseHookClass::IsHookedByMe();
  }

  // overrides
public:
  
  inline BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
  {
    return baseHookClass::ProcessWindowMessage(uMsg, wParam, lParam, lResult);
  }
  
};  // class MH_NO_VTABLE CMessageHookT : public CMessageHookImplT<T, TImpl>

} // namespace mhfx

////////////////////////////////////////////////////////////////////////////////////////////////////
//
// HELPER MACRO DEFINITIONS
//
////////////////////////////////////////////////////////////////////////////////////////////////////

/**
 *
 * how to define WTL mix-in style class
 *
 * template<class T>
 * class CMixInClass : public CMessageHookImplT<T, CMixInClass>
 * {
 *   typedef CMessageHookImplT<T, CMixInClass> baseClass;
 *   // c'tor ... };
 * public:
 *   CMixInClass(...) : baseClass(FALSE) // inheritance, no auto delete
 *   { ... };
 *   ...
 * }; // template<class T> class CMixInClass : public CMessageHookImplT<T, CMixInClass>
 *
 * class CWindowUsingMixIn : public CWindowXXX<>, public CMixInClass<CWindowUsingMixIn>
 * {
 *   typedef CWindowUsingMixIn              thisClass;
 *   typedef CMixInClass<CWindowUsingMixIn> mixInClass;
 *
 *   BEGIN_MSG_HOOK_MAP(thisClass)
 *     CHAIN_MSG_HOOK_MAP(mixInClass)
 *   END_MSG_HOOK_MAP()
 *   ...
 * }; // class CWindowUsingMixIn : public CWindowXXX<>, public CMixInClass<CWindowUsingMixIn>
 **/

/**
 *
 * macro definitions for distinguishing ProcessWindowMessage()
 * in the case of multiple mix-in classes inheritance and multiple members(containment)
 *
 * Usage:
 *
 * BEGIN_MSG_HOOK_MAP(theClass)
 *   CHAIN_MSG_HOOK_MAP(theFirstMixInClass)
 *   CHAIN_MSG_HOOK_MAP(theSecondMixInClass)
 *   CHAIN_MSG_HOOK_MAP_MEMBER(m_hookFirstMember)
 *   CHAIN_MSG_HOOK_MAP_MEMBER(m_hookSecondMember)
 *   ...
 *   CHAIN_MSG_HOOK_MAP(theLastMixInClass)
 * END_MSG_HOOK_MAP()
 *
 * ACTIVE_CHAIN_MSG_HOOK_MAP(theFirstMixInClass)
 *
 **/

#if !defined(BEGIN_MSG_HOOK_MAP)

#define BEGIN_MSG_HOOK_MAP(theClass) \
public: \
	BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lResult) \
	{ \
		BOOL bHandled = TRUE; \
		uMsg; \
		wParam; \
		lParam; \
		lResult; \
		bHandled; \
    BOOL bChainedMixIn = FALSE; \
    BOOL bHandledInChain = FALSE; \
    bChainedMixIn; \
    bHandledInChain;
 
#define CHAIN_MSG_HOOK_MAPS_MIXIN_BEGIN \
    bChainedMixIn = TRUE;

#define CHAIN_MSG_HOOK_MAP(theChainClass) \
		if(theChainClass::ProcessWindowMessage(uMsg, wParam, lParam, lResult)) \
    { \
      bHandledInChain = TRUE; \
      if(!bChainedMixIn) \
			  return TRUE; \
    }

#define CHAIN_MSG_HOOK_MAP_MEMBER(theChainMember) \
    if(theChainMember.ProcessWindowMessage(uMsg, wParam, lParam, lResult)) \
    { \
      bHandledInChain = TRUE; \
      if(!bChainedMixIn) \
			  return TRUE; \
    }

#define CHAIN_MSG_HOOK_MAPS_MIXIN_END \
  if(TRUE == bHandledInChain) \
      return TRUE;

#define END_MSG_HOOK_MAP() \
		return FALSE; \
	}

#endif  // #if !defined(BEGIN_MSG_HOOK_MAP)

/**
 * (NOTE)
 *
 *  DO NOT EVER try to use CHAIN_MSG_HOOK_MAP() macro to chain into ProcessWindowMessage() of
 *  CMessageHookImplT<T, TImpl> class or CMessageHookT<T, TImpl> class
 *  it creates a cycle of self invocations, which will eventually cause stack overrun error
 *
 *  IOW, using this macro in the form of
 *
 *  CHAIN_MSG_HOOK_MAP(CMessageHookImplT<T, TImpl>) or
 *  CHAIN_MSG_HOOK_MAP(CMessageHookT<T, TImpl>)
 *
 *  MUST be avoided by all manner of means
**/

/**
 *
 * to utilize already defined ATL/WTL message map structure
 *  - currently ALT message map macros is not supported but I might consider to support it later -
 *
 * change
 *  from BEGIN_MSG_MAP(theClass) to BEGIN_HOOKED_MSG_MAP(theClass) and
 *  from END_MSG_MAP() to END_HOOKED_MSG_MAP()
 * and you are done!
 *
 **/

#if !defined(MESSAGE_HANDLER)

#define MESSAGE_HANDLER(msg, func) \
	if(uMsg == msg) \
	{ \
		bHandled = TRUE; \
		lResult = func(uMsg, wParam, lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define MESSAGE_RANGE_HANDLER(msgFirst, msgLast, func) \
	if(uMsg >= msgFirst && uMsg <= msgLast) \
	{ \
		bHandled = TRUE; \
		lResult = func(uMsg, wParam, lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define COMMAND_HANDLER(id, code, func) \
	if(uMsg == WM_COMMAND && id == LOWORD(wParam) && code == HIWORD(wParam)) \
	{ \
		bHandled = TRUE; \
		lResult = func(HIWORD(wParam), LOWORD(wParam), (HWND)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define COMMAND_ID_HANDLER(id, func) \
	if(uMsg == WM_COMMAND && id == LOWORD(wParam)) \
	{ \
		bHandled = TRUE; \
		lResult = func(HIWORD(wParam), LOWORD(wParam), (HWND)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define COMMAND_CODE_HANDLER(code, func) \
	if(uMsg == WM_COMMAND && code == HIWORD(wParam)) \
	{ \
		bHandled = TRUE; \
		lResult = func(HIWORD(wParam), LOWORD(wParam), (HWND)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define COMMAND_RANGE_HANDLER(idFirst, idLast, func) \
	if(uMsg == WM_COMMAND && LOWORD(wParam) >= idFirst  && LOWORD(wParam) <= idLast) \
	{ \
		bHandled = TRUE; \
		lResult = func(HIWORD(wParam), LOWORD(wParam), (HWND)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define NOTIFY_HANDLER(id, cd, func) \
	if(uMsg == WM_NOTIFY && id == ((LPNMHDR)lParam)->idFrom && cd == ((LPNMHDR)lParam)->code) \
	{ \
		bHandled = TRUE; \
		lResult = func((int)wParam, (LPNMHDR)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define NOTIFY_ID_HANDLER(id, func) \
	if(uMsg == WM_NOTIFY && id == ((LPNMHDR)lParam)->idFrom) \
	{ \
		bHandled = TRUE; \
		lResult = func((int)wParam, (LPNMHDR)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define NOTIFY_CODE_HANDLER(cd, func) \
	if(uMsg == WM_NOTIFY && cd == ((LPNMHDR)lParam)->code) \
	{ \
		bHandled = TRUE; \
		lResult = func((int)wParam, (LPNMHDR)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#define NOTIFY_RANGE_HANDLER(idFirst, idLast, func) \
	if(uMsg == WM_NOTIFY && ((LPNMHDR)lParam)->idFrom >= idFirst && ((LPNMHDR)lParam)->idFrom <= idLast) \
	{ \
		bHandled = TRUE; \
		lResult = func((int)wParam, (LPNMHDR)lParam, bHandled); \
		if(bHandled) \
			return TRUE; \
	}

#endif  // #if !defined(MESSAGE_HANDLER)

/**
 *
 * ACTIVE_CHAIN_MSG_HOOK_MAP(theActiveHookClass)
 *
 * this macro is required to solve ambiguity issue and the race condition issue
 * as well as the redundant multiple instance subclassing issue in multiple inheritance cases
 *
 * GetHwndHooked_() member had been added and GetHwndHooked() member was rewritten
 * as well to get around this issue along with ACTIVE_CHAIN_MSG_HOOK_MAP() macro
 *
**/

#if !defined(ACTIVE_CHAIN_MSG_HOOK_MAP)

#define ACTIVE_CHAIN_MSG_HOOK_MAP(theActiveHookClass) \
public: \
  inline BOOL Hook(HWND hWnd) \
  { \
    return theActiveHookClass::Hook(hWnd); \
  } \
  inline BOOL HookEx(HWND hWnd, BOOL bDoNotHook = FALSE, BOOL bScheduledPostHookMFC = FALSE) \
  { \
    return theActiveHookClass::HookEx(hWnd, bDoNotHook, bScheduledPostHookMFC); \
  } \
  inline HWND GetHwndHooked() \
  { \
    return theActiveHookClass::GetHwndHooked(); \
  } \
  inline HWND GetHwndHooked_() \
  { \
    return theActiveHookClass::GetHwndHooked_(); \
  } \
  inline LRESULT SuperWindowProc(UINT uMsg, WPARAM wParam, LPARAM lParam) \
  { \
    return theActiveHookClass::SuperWindowProc(uMsg, wParam, lParam); \
  } \
  inline LRESULT SuperWindowProc_(UINT uMsg, WPARAM wParam, LPARAM lParam) \
  { \
    return theActiveHookClass::SuperWindowProc_(uMsg, wParam, lParam); \
  } \
  inline void WaitForSubclassed_MFC() \
  { \
    theActiveHookClass::WaitForSubclassed_MFC(); \
  }

// backward compatibility
#define SET_ACTIVE_MSG_HOOK   ACTIVE_CHAIN_MSG_HOOK_MAP

#endif  // #if !defined(ACTIVE_CHAIN_MSG_HOOK_MAP)

/////////////////////////////////////////////////////////////////////////////

#endif // !defined(__MESSAGEHOOK_H__INCLUDED__)

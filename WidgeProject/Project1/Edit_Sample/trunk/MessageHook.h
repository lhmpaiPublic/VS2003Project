/** @file MessageHook.h
 *
 *	@brief Definition of CMessageHook.h
 *
 *	@author JaeWook Choi
 *	@version 1.0
 *
 *	<b><i>This software is provided "as is" without express or implied warranty. Use it at your own risk!</i></b>
 *
 */

#if !defined(__MESSAGEHOOK_H__INCLUDED__)
#define __MESSAGEHOOK_H__INCLUDED__

#pragma once

#ifndef ASSERT
#ifdef ATLASSERT
#define ASSERT      ATLASSERT
#else     // #ifdef ATLASSERT
#define ASSERT(exp)	((void)0)
#endif    // #ifdef ATLASSERT
#endif	// #ifndef ASSERT

#ifndef TRACE
#ifdef ATLTRACE
#define TRACE       ATLTRACE
#else     // #ifdef ATLTRACE
#define TRACE				((void)0)
#endif    // #ifdef ATLTRACE
#endif	// #ifndef TRACE

#ifndef VERIFY
#ifdef _DEBUG
#define VERIFY(f)   ASSERT(f)
#else     // #ifdef _DEBUG
#define VERIFY(f)   ((void)(f))
#endif    // #ifdef _DEBUG
#endif  // #ifndef VERIFY

/**
 *	@brief CMessageHook<T> class.
 *
 *	Reference:
 *	1) Thunking WndProcs in ATL By Fritz Onion (http://www.pluralsight.com/fritz/Articles/cpprep0399.htm)
 *	2) A freeware MFC class to support MFC subclassing By PJ Naughter (http://www.naughter.com/hookwnd.html)
 *	3) Pluggable Event Handler By William E. Kempf (http://www.codeproject.com/miscctrl/subclasswnd.asp)
 *
 */
template<class T>
class CMessageHook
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

#else	// #if defined(_M_IX86)

#error Only X86 supported

#endif	// #if defined(_M_IX86)
		
		_WndProcThunk thunk;
		
		void Init(WNDPROC proc, void *pThis)
		{

#if defined(_M_IX86)

			thunk.m_mov = 0x042444C7;  // C7 44 24 04
			thunk.m_this = reinterpret_cast<DWORD>(pThis);
			thunk.m_jmp = 0xe9;
			thunk.m_relproc = reinterpret_cast<int>(proc) - ( reinterpret_cast<int>(this) + sizeof(_WndProcThunk) );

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
	/** The CMessageHook() function
	 *
	 *	c'tor
	 *
	 *	@param bAutoDelete [in] a parameter of type BOOL	Specifies whether or not the class should be automatically deleted on receiving WM_NCDESTROY
	 */
	CMessageHook(BOOL bAutoDelete = FALSE)
		: m_bAutoDelete(bAutoDelete), m_hwndHooked(NULL), m_pfnSuperWindowProc(::DefWindowProc), m_bHookInstalled(FALSE)
	{
	}
		
protected:
	/** The ~CMessageHook() function
	 *
	 *	d'tor (no virtual)
	 *
	 *	d'tor - it is only allowed to be deleted either by self or by using SafeDelete() member function
	 */
	~CMessageHook()
	{
		if(m_bHookInstalled)
			Unhook();
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////

	// Attributes
public:
	/**	@brief The CMessageHook<T>::GetHwndHooked() function
	 *	return the hooked window's handle
	 *	
	 *
	 *	@return HWND return the hooked window's handle
	 *
	 */
	inline HWND GetHwndHooked() const { return m_hwndHooked; }

	/**	@brief The CMessageHook<T>::IsHookedByMe() function
	 *	Check whether or not the hook had been installed by this CMessageHook<T> or -derived object
	 *	
	 *
	 *	@return BOOL TRUE if the hook had been installed by this CMessageHook<T> or -derived object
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

	// Operations
public:
	/**
	 *	Hook()
	 *
	 *	@param HWND hWnd [in] specifies the window handle which is being hooked (subclassed)
	 *
	 *	@return BOOL TRUE if the hook was installed successfully
	 *
	 */
	BOOL Hook(HWND hWnd)
	{
		if ( NULL == hWnd || ( NULL != hWnd && !::IsWindow(hWnd) ) )
		{
			return FALSE;
		}
		
		// to initialize thunk and calculate offset for jmp command
		m_thunk.Init( CMessageHook<T>::WindowProc, this );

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
			TRACE(_T("CMessageHook<T>::Unhook()\n\
        - Unsubclassing a unsubclassed window or Unsubclassing of the multiple subclasssed window is not in order.\n"));
			// to maintain the subclassing chain intact as this instance's thunk address had been used
			// by some other instance subclassing mechanism therefore this CMessageHook<T> (or -derived) instance
			// will be lasting till the moment of the termination of hooked window (either on exiting out of scope
			// or on receiving WM_NCDESTROY with m_bAutoDelete being set)
			// As a result, any other C++ object that may pointed and/or stored our m_thunk.thunk address
			// by instance subclassing will behave valid and any message directed to our m_thunk.thunk
			// will be correctly redirected again to m_pfnSuperWindowProc (original WNDPROC address of the subclassed window)
		}
		
		return hWnd;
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
      // the d'tor of the class that is derived from the derived class from CMessageHook will not be invoked
      //
      // ***solution found***
      //
      // template<class T> class CDerivedHook : public CMessageHook<T> { };
      // class CDerivedAgainHook : public CDerivedHook<CDerivedAgainHook> { };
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
	
	// Overrides
	// derived class MUST implement its own ProcessWindowMessage()
public:
	inline BOOL ProcessWindowMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT &lResult)
	{
		// to emulate polymorphism using template technique instead of virtual
		// it should be faster and smaller by not using vtable
    //
		T *pT = static_cast<T *>(this);	// downcasting

		return pT->ProcessWindowMessage(uMsg, wParam, lParam, lResult);
	};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Implementation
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
		return ::CallWindowProc(m_pfnSuperWindowProc, m_hwndHooked, uMsg, wParam, lParam);
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////

private:
	static LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

protected:
	// do not allow to copy nor to assign
	CMessageHook(const CMessageHook<T> &) { };
	CMessageHook<T> & operator = (const CMessageHook<T> &) { return *this; }
};	// class CMessageHook

/**	@brief The CMessageHook<T>::WindowProc() function
 *	
 *	@param	hWnd [in]	a parameter of type HWND Altered 
 *	@param	uMsg [in]	a parameter of type UINT 
 *	@param	wParam [in]	a parameter of type WPARAM 
 *	@param	lParam [in]	a parameter of type LPARAM 
 *
 *	@return LRESULT
 */
template<class T>
LRESULT CALLBACK CMessageHook<T>::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
 	CMessageHook<T> *pThis = reinterpret_cast<CMessageHook<T> *>(hWnd);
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
      // the d'tor of the class that is derived from the derived class from CMessageHook will not be invoked
      //
      // ***solution found***
      //
      // template<class T> class CDerivedHook : public CMessageHook<T> { };
      // class CDerivedAgainHook : public CDerivedHook<CDerivedAgainHook> { };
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

/////////////////////////////////////////////////////////////////////////////

#endif // !defined(__MESSAGEHOOK_H__INCLUDED__)

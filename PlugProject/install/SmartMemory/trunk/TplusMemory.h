// TplusMemory.h : main header file for the TPLUSMEMORY application
//

#if !defined(AFX_TPLUSMEMORY_H__3673A4CF_7358_40FA_A35B_94B4089C8FEB__INCLUDED_)
#define AFX_TPLUSMEMORY_H__3673A4CF_7358_40FA_A35B_94B4089C8FEB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryApp:
// See TplusMemory.cpp for the implementation of this class
//

class CTplusMemoryApp : public CWinApp
{
public:
	CTplusMemoryApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTplusMemoryApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CTplusMemoryApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	virtual int ExitInstance();
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TPLUSMEMORY_H__3673A4CF_7358_40FA_A35B_94B4089C8FEB__INCLUDED_)

// AnyLoader.h : main header file for the ANYLOADER application
//

#if !defined(AFX_ANYLOADER_H__623EC8B4_FD4B_4938_AE98_CED9C587F741__INCLUDED_)
#define AFX_ANYLOADER_H__623EC8B4_FD4B_4938_AE98_CED9C587F741__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
#include "SCardManager.h"	// Added by ClassView
#include "Global.h"

extern SCardManager SCManager;
/////////////////////////////////////////////////////////////////////////////
// CAnyLoaderApp:
// See AnyLoader.cpp for the implementation of this class
//

class CAnyLoaderApp : public CWinApp
{
public:
	CAnyLoaderApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAnyLoaderApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CAnyLoaderApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANYLOADER_H__623EC8B4_FD4B_4938_AE98_CED9C587F741__INCLUDED_)

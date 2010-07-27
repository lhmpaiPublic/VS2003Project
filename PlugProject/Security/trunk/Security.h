// Security.h : main header file for the SECURITY application
//

#if !defined(AFX_SECURITY_H__1F677DFE_76D3_46AD_A271_A4A324C0609E__INCLUDED_)
#define AFX_SECURITY_H__1F677DFE_76D3_46AD_A271_A4A324C0609E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CSecurityApp:
// See Security.cpp for the implementation of this class
//
typedef struct monitor{
	int x;
	int y;
}monitor;

class CSecurityApp : public CWinApp
{
public:
	CSecurityApp();
	HACCEL m_hAccel;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSecurityApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);
	virtual void WinHelp(DWORD dwData, UINT nCmd = HELP_CONTEXT);
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSecurityApp)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECURITY_H__1F677DFE_76D3_46AD_A271_A4A324C0609E__INCLUDED_)

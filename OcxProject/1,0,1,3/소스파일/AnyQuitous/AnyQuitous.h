#if !defined(AFX_ANYQUITOUS_H__006E1193_A629_45CA_BA4A_E69C63E1FEBA__INCLUDED_)
#define AFX_ANYQUITOUS_H__006E1193_A629_45CA_BA4A_E69C63E1FEBA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// AnyQuitous.h : main header file for ANYQUITOUS.DLL

#if !defined( __AFXCTL_H__ )
	#error include 'afxctl.h' before including this file
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousApp : See AnyQuitous.cpp for implementation.

class CAnyQuitousApp : public COleControlModule
{
public:
	BOOL InitInstance();
	int ExitInstance();
};

extern const GUID CDECL _tlid;
extern const WORD _wVerMajor;
extern const WORD _wVerMinor;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANYQUITOUS_H__006E1193_A629_45CA_BA4A_E69C63E1FEBA__INCLUDED)

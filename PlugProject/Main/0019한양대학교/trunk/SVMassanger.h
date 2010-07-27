// SVMassanger.h : main header file for the SVMASSANGER application
//

#if !defined(AFX_SVMASSANGER_H__A57A25A5_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)
#define AFX_SVMASSANGER_H__A57A25A5_FAE8_11D5_81A8_00D0B790A174__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
#include "SVMassanger_i.h"

/////////////////////////////////////////////////////////////////////////////
// CSVMassangerApp:
// See SVMassanger.cpp for the implementation of this class
//

class CSVMassangerApp : public CWinApp
{
public:
	CSVMassangerApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSVMassangerApp)
	public:
	virtual BOOL InitInstance();
		virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSVMassangerApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	BOOL m_bATLInited;
private:
	BOOL InitATL();
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SVMASSANGER_H__A57A25A5_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)

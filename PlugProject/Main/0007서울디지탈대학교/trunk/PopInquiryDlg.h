#if !defined(AFX_POPINQUIRYDLG_H__6D23D500_1025_4935_B4B9_19D13011E51B__INCLUDED_)
#define AFX_POPINQUIRYDLG_H__6D23D500_1025_4935_B4B9_19D13011E51B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopInquiryDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopInquiryDlg dialog
#include "LBListBox.h"
#include "ScardInfo.h"	// Added by ClassView
#include "IdPassChage.h"	// Added by ClassView


class CPopInquiryDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg* SVdlg;
	GLDATA* GL;
	CPopInquiryDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopInquiryDlg)
	enum { IDD = IDD_DIALOG_INQUIRY };
	CLBListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopInquiryDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	IdPassChage m_IdPassChange;
	CScardInfo m_CardInfo;

	// Generated message map functions
	//{{AFX_MSG(CPopInquiryDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPINQUIRYDLG_H__6D23D500_1025_4935_B4B9_19D13011E51B__INCLUDED_)

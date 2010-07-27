#if !defined(AFX_SECONDIALOG_H__AE163CD0_E635_462F_BC12_2089207BA77C__INCLUDED_)
#define AFX_SECONDIALOG_H__AE163CD0_E635_462F_BC12_2089207BA77C__INCLUDED_

#include "Picture.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SeconDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SeconDialog dialog

class SeconDialog : public CDialog
{
// Construction
public:
	CPicture m_Picture;
	SeconDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SeconDialog)
	enum { IDD = IDD_DIALOG_DUALMONITOR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SeconDialog)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SeconDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECONDIALOG_H__AE163CD0_E635_462F_BC12_2089207BA77C__INCLUDED_)

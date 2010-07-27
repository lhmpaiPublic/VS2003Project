// ResistDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "ResistDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CResistDlg dialog


CResistDlg::CResistDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CResistDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CResistDlg)
	//}}AFX_DATA_INIT
}


void CResistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CResistDlg)
	DDX_Control(pDX, IDC_EDIT_PASSWORD, m_editPassword);
	DDX_Control(pDX, IDC_EDIT_RETRYPASS, m_editRetryPass);
	DDX_Control(pDX, IDC_EDIT_ANSWER, m_editAnswer);
	DDX_Control(pDX, IDC_COMBO_QUESTION, m_cbQuestion);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CResistDlg, CDialog)
	//{{AFX_MSG_MAP(CResistDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CResistDlg message handlers

BOOL CResistDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

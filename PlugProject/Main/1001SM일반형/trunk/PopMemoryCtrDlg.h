#pragma once
#include "afxwin.h"


// CPopMemoryCtrDlg 대화 상자입니다.

class CPopMemoryCtrDlg : public CDialog
{
	DECLARE_DYNAMIC(CPopMemoryCtrDlg)

public:
	CPopMemoryCtrDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPopMemoryCtrDlg();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MEMORY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
private:
	CSVMassangerDlg *SVdlg;
	GLDATA* GL;
public:
	BOOL m_RadioSpeed;
	afx_msg void OnBnClickedRadioLow();
	afx_msg void OnBnClickedRadioHigh();
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
private:
};

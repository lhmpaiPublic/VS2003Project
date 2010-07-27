#pragma once


// CSpeedMemoryDlg 대화 상자입니다.

class CSpeedMemoryDlg : public CDialog
{
	DECLARE_DYNAMIC(CSpeedMemoryDlg)

public:
	CSpeedMemoryDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSpeedMemoryDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MEMORY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	CSVMassangerDlg *SVdlg;
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	BOOL m_Speed;
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedRadioLow();
	afx_msg void OnBnClickedRadioHigh();
	BOOL bvisible;
};

#pragma once


// CProgreessDlg 대화 상자입니다.

#define PROGRESSTOTALSIZE 20
class CProgreessDlg : public CDialog
{
	DECLARE_DYNAMIC(CProgreessDlg)

public:
	CProgreessDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CProgreessDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PROGREESSDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bShow;
	virtual BOOL OnInitDialog();
	CSkinProgress* m_poSkinProgress;
	BOOL RunProgress(int size);
	BOOL StepProgress(int progress);
	void StopProgress();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnClose();
};

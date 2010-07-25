#pragma once


// CBaseDlg 대화 상자입니다.
class CBaseDlg : public CDialog
{
	DECLARE_DYNAMIC(CBaseDlg)

public:
	CBaseDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	CBaseDlg(UINT nID, CWnd* pParent = NULL);
	virtual ~CBaseDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_HMDLGBASEDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	DECLARE_MESSAGE_MAP()
public:
/******************dlg 메니저 접근변수*******************************************/
	//메니저 변수
	virtual void SetManager(CManager* Manager);
	virtual void SetParent(CBaseDlg* pP);
/*****************자식 재정의 함수들************************************************/
	virtual BOOL initActive();
	virtual void step(BYTE et=0);
	virtual void Draw();
	virtual void ShowDlg();
	virtual void Link(UINT link);
/*********************************************************************************/
};

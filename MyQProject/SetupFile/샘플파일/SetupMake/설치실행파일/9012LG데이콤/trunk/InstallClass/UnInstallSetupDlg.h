#pragma once

//진행 단계

// CUnInstallSetupDlg 대화 상자입니다.

class CUnInstallSetupDlg : public CBaseDlg
{
	DECLARE_DYNAMIC(CUnInstallSetupDlg)

public:
	CUnInstallSetupDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CUnInstallSetupDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_UNINSTALLSETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
/*************다이얼로그 초기화 함수******************************************************************/
	virtual BOOL OnInitDialog();
/**********변수**************************************************************/
	BOOL bany;
	int stepcount;
	int stepcountback;
	vector<short> mypos;
	deque<CImage*> MenuImage[UNINSTALL_PROGRESSIMAGENUM];
	deque<CImage*> MaskImage;
	deque<CImage*> SkinImage;
	deque<CImage*> AnyImage[ANYIMAGENUM];
	UINT ImageNum;
	UINT ImageNumback;
	UINT Anycount;
	UINT Anymyqcount;
	UINT Anycountback;
	UINT Anymyqcountback;
	int proLoopT;
	int memLoopT;
	int myqLoopT;
	vector<short> Imagelocalpos[IMAGELOCALPOSNUM];
/**********메니지 변수**************************************************************/
	CInstallClassManager* DlgManager;
	void SetManager(CManager* Manager);
/*************멤버 변수***************************************************************/
	CGenBase* DriverInstall;
	BOOL bWindowClose;
/*************이미지 변경 변수******************************************/

/***********재정의 함수******************************************************************/
	BOOL initActive();
	void step(BYTE et=0);
	void Draw();
	virtual void ShowDlg();
	void Link(UINT link);
/***********일반 함수**********************************************************************/
	void initLoadImage();
	void DeleteItemAll(void);
	BOOL DriverStatus(BOOL bInstall=TRUE);
	void GetCloseWindowMessage(BOOL b);
/*************메시지 함수***************************************************************/
	afx_msg void OnPaint();
	afx_msg LRESULT UnInstallMsg(WPARAM wParam, LPARAM lParam);
};

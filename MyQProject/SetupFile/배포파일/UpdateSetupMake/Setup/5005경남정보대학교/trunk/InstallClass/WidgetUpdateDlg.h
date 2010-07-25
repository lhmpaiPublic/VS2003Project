#pragma once


// CWidgetUpdateDlg 대화 상자입니다.

class CWidgetUpdateDlg : public CBaseDlg
{
	DECLARE_DYNAMIC(CWidgetUpdateDlg)

public:
	CWidgetUpdateDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWidgetUpdateDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WIDGETUPDATE };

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
	deque<CImage*> MenuImage;
	deque<CImage*> MaskImage;
	deque<CImage*> SkinImage;
	int proLoopT;
	vector<short> Imagelocalpos[IMAGELOCALPOSNUM];
/**********메니지 변수**************************************************************/
	CInstallClassManager* DlgManager;
	void SetManager(CManager* Manager);
/*************멤버 변수***************************************************************/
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
/*************메시지 함수***************************************************************/
	afx_msg void OnPaint();
	afx_msg LRESULT WidgetInstallMsg(WPARAM wParam, LPARAM lParam);
	CThreadBase* install;
	//메인 Stop Event
	HANDLE MainStopEvent;
	//메인 스타카운트
	int MainStopCount;
	BOOL bMainStop;
};

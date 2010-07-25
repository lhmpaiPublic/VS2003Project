// SetupDlg.h : 헤더 파일
//

#pragma once

#define MAINBUT_MAX		2
#define MAINBUT_SETUP   0
#define MAINBUT_CANCEL  1

#define MAINANI_MAXIMAGE 5

// CSetupDlg 대화 상자
class CSetupDlg : public CDialog
{
// 생성
public:
	CSetupDlg(CWnd* pParent = NULL);	// 표준 생성자
	virtual ~CSetupDlg();
// 대화 상자 데이터
	enum { IDD = IDD_SETUP_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	HICON m_hIcon;
/*********************************초기윈도우 투명 실행****************************************************/
	BOOL m_bSilentMode;
/***********************************이미지 변수***************************************************************/
	CImage* mask;
	CImage* skin;
	deque<CImage*> but;
	deque<CImage*> AniImage[MAINANI_MAXIMAGE];
	vector<short> Imagelocalpos;
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	afx_msg LRESULT SetupStartMsg(WPARAM wParam, LPARAM lParam);
	afx_msg void OnClose();
/*********************************일반 함수****************************************************/
	BOOL initActive();
	//설치 파일 실행 함수
	void Setup();
	//드라이버 파일이 있고 드라이버 통신이 정상적일 때
	BOOL IsDriverExamination(LPCTSTR sys,LPCTSTR DeviceName);
	//이미지 로드및 초기화
	void initLoadImage();
	//이미지 언로드 메모리에서 삭제
	void DeleteItemAll(void);
	//버튼 로드
	BOOL SettingButton(UINT ButInfo);
	//이미지 애니메이션
	BOOL SettingAnimation(UINT AniInfo,UINT count);
	//설치 상태 확인 작업
	BOOL FindSetup();
	//드라이버 설치
	void DriverSetup();
	//위젯 설치
	void WidgetSetup();
	CHoverButton but1;
	CHoverButton but2;
	afx_msg void OnBnClickedButSetup();
	afx_msg void OnBnClickedButCancel();
	//경로 버퍼
	//전체 경로
	char ph[MAX_PATH];
	//위젯 파일 이름
	TCHAR WidgetDllFile[MAX_PATH];
	//애니쿼터스 디바이스 이름
	TCHAR AnyQDeviceName[MAX_PATH];
	//드라이버 sys파일 이름
	TCHAR DriverSysFile[MAX_PATH];
	//드라이버 설치 진행 변수
	BOOL bDriverSetup;
	//위젯 설치 진행 변수
	BOOL bWidgetSetup;
	//ini파일 사용 클래스 변수
	CBIniFile inifile;
};

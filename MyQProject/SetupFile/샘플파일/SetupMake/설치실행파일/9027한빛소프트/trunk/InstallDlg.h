// InstallDlg.h : 헤더 파일
//

#pragma once


// CInstallDlg 대화 상자
class CInstallDlg : public CDialog
{
// 생성
public:
	CInstallDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_INSTALL_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	HICON m_hIcon;
/***********************재정의 함수************************************************************************/
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
/***********************메시지 함수************************************************************************/
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
/*********************************멤버변수****************************************************/
	BOOL m_bSilentMode;
/***********************클래스 초기화****************************************************************************/
	void initClass();
/***********************클래스 메모리 제거*****************************************************************/
	void DeleteClass();
/******************************클래스 선언***************************************************************/
	CManager* pDriverInstall;
/*****************메인 스래드 생성******************************************************************/
/*****스래드 객체, 변수****/
	//윈스래드 객체
	CWinThread* pThread;
	//이벤트 객체
	HANDLE threadEvent;
	//딜레이 타임
	static DWORD threaddelay;
/*******함수********************/
	//스래드 this 루프
	BOOL ThreadLoop();
	//스래드 설정
	BOOL SetThread();
	//스래드 제거
	BOOL StopDevFind();
	//스래드 함수
	static UINT ThreadProc(LPVOID param);
	void step();
	void Draw();
/***********************메시지 함수************************************************************************/
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	afx_msg void OnClose();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg LRESULT InstallStartMsg(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT WindowCloseMsg(WPARAM wParam, LPARAM lParam);
};

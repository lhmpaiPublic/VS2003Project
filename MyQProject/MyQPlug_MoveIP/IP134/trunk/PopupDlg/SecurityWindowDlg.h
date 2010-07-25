#ifndef __SECURITYWINDOWDLG_H__
#define __SECURITYWINDOWDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


// CSecurityWindowDlg 대화 상자입니다.
class CDlgControl;
class CSecurityWindowDlg : public CDialog
{
	DECLARE_DYNAMIC(CSecurityWindowDlg)
	typedef int (WINAPI *FuncSetHookingMode)(BOOL command);
public:
	CSecurityWindowDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSecurityWindowDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SECURITYWINDOWDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();

	void (CDlgControl::*pfunc)(DWORD flag, RECT* r);
	void initActive(void (CDlgControl::*f)(DWORD,RECT*));
	BOOL bEnableDlg;
	CImage SkinImage;
	int Width;
	int Height;

	//보안설정 DLL로드 함수
	FuncSetHookingMode SetHookingMode_TaskSwitching;
	FuncSetHookingMode SetHookingMode_TaskManager;
	FuncSetHookingMode SetHookingMode_Taskbar;
	//모니터 정보 콜백 함수
	static BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor,HDC hdcMonitor,LPRECT lprcMonitor,LPARAM dwData);
	// 모니터 정보를  알아보는 함수
	void GetMonitorsDisplay();
	//가상화면 크기
	RECT VitualScreen;
	//보안설정 DLL
	HINSTANCE m_hDll;
	//모니터 크기
	static deque<RECT*> Monitor;
	deque<POINT> coordinate;
	//보안 해제
	void absolution();
	//조표 설정함수
	void coordinates();
	//hotkey 만들 함수
	void SetHotkey();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
#endif //__SECURITYWINDOWDLG_H__
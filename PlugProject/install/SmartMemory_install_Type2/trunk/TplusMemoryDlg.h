// TplusMemoryDlg.h : header file
//

#include "afxwin.h"
#include "hoverbutton.h"
#if !defined(AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_)
#define AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  WM_SMARTCONNECT WM_USER+107  
#define  WM_TRAYMESSAGE  WM_USER+108  
/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryDlg dialog

#define TRAY_UDATE			100
#define TRAY_UDATE2			200

class CTplusMemoryDlg : public CDialog
{
// Construction
public:
	PCSCControl m_ScardCtl;
	CTplusMemoryDlg(CWnd* pParent = NULL);	// standard constructor
	bool SecurityRegFunc(CString cooper);
	void KillDriveWindow(void);

	BOOL DriverExecution();
	BOOL PlugExecution();
	BOOL PokoExecution();
// Dialog Data
	//{{AFX_DATA(CTplusMemoryDlg)
	enum { IDD = IDD_TPLUSMEMORY_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTplusMemoryDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
	OSVERSIONINFO osi;
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CTplusMemoryDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	//USER 메시지 처리 함수 
	//디바이스 또는 장치를 올라오거나 빠질때 작동하는 메시지 함수이다
	DECLARE_MESSAGE_MAP()
private:
	CString cooper;
	HANDLE m_hMutex;
	int driverfindcount;
	int count;
	RECT pos;
protected:
	virtual void OnOK();
public:
	afx_msg void OnBnClickedDriverInstall();
	afx_msg void OnBnClickedPlugInstall();
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
public:
	BOOL bDriver;
	BOOL bPlug;
	DWORD step;
	// install Driver Plug 걈시 
	static DWORD WINAPI  keep_an_eye_threadfunc(PVOID param);
	void keep_an_eye_func(void);

	static DWORD WINAPI  Multiple_threadfunc(PVOID param);
	BOOL multiple_func(DWORD result);
	//임시 생성
	CThreadClass Temp;
	CThreadClass Temp2;
	//플러그 드라이버 설치 되어져 있는가
	BOOL Plug_Driver_installation();

	//설치 중인가를 감시 한다
	BOOL Driver_installation();
	BOOL Plug_installation();

	void MoveRect(BOOL b=TRUE);
	BOOL bMoveRect;
protected:
	virtual void OnCancel();
private:
	//실행시 버전정보를 로드하고 있는 저장소
	typedef std::map<CString, CString> mapf;
	typedef std::map<CString, CString>::iterator mapit;
	mapf verinf;
	//실행시 버전정보를 읽어 들인다
	bool ReadVersion();
	//업데이트를 하면 버전 inf파일을 갱신한다
	bool WriteVersion();

	void Ready_plug_installation(void);
	BOOL FindAQDriver();
public:
	afx_msg void OnBnClickedCheckNoplug();

	// 드라이버 버튼 콘트롤 변수
	CHoverButton buttondriver;
	// 플러그버튼 콘트롤 변수
	CHoverButton buttonplug;
	// 체크 콘트롤 변수
	CHoverButton m_CheckNoPlug;
	CHoverButton End_OK;

	CImage image;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_)

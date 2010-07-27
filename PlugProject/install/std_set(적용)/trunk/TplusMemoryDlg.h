// TplusMemoryDlg.h : header file
//

#if !defined(AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_)
#define AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  WM_SMARTCONNECT WM_USER+107  
#define  WM_TRAYMESSAGE  WM_USER+108  
/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryDlg dialog
#include "PCSCControl.h"
#include "installdata.h"
#define TRAY_UDATE			100
#define TRAY_UDATE2			200

class CTplusMemoryDlg : public CDialog
{
// Construction
public:
	PCSCControl m_ScardCtl;
	CTplusMemoryDlg(CWnd* pParent = NULL);	// standard constructor
	bool SecurityRegFunc();
	void KillDriveWindow(void);

	//쓰래드 이벤트
	HANDLE EVent;
	DWORD  loopTime;
	BYTE    step;
	static DWORD WINAPI DevinstallThreadProc(LPVOID param);
	BOOL SetDevinstall();
	BOOL Devinstall();
	BOOL StopDevinstall();

	BOOL DriverExecution();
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
	afx_msg HRESULT GetUserMessage(WPARAM wParam, LPARAM lParam);
	//디바이스 또는 장치를 올라오거나 빠질때 작동하는 메시지 함수이다
	DECLARE_MESSAGE_MAP()
private:
	CString cooper;
	CInstalldata* m_Installdata;
	HANDLE m_hMutex;
	int driverfindcount;
	int count;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TPLUSMEMORYDLG_H__95FE929A_B304_4473_AE22_5A7260D15B65__INCLUDED_)

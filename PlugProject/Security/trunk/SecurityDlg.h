// SecurityDlg.h : header file
//

#if !defined(AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_)
#define AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_

#include "PasswordDlg.h"	// Added by ClassView
#include "Security.h"
#include "PCSCControl.h"	// Added by ClassView
#include "Picture.h"
#include "PictureEx.h"
#include "LostPass.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CSecurityDlg dialog

class CSecurityDlg : public CDialog
{
// Construction
public:
	CLostPass m_LostPassDlg;
	CPicture m_Picture;
	//void RegFunc();
	CSecurityDlg(CWnd* pParent = NULL);	// standard constructor
	HBRUSH m_hBrushBackground;
	HINSTANCE m_hDll;
	CPictureEx	m_staticBack;
	HANDLE m_hMutex;
	//이미지 DLL 모듈
	static  HMODULE  hUse;
	//레지스트리 등록 제휴사코드
	static CString cooper;
	static PCSCControl* Card;
	//스마트카드 타입 //"0000" none "0001":"PokoUSB";"0003":"Smart Memory";"0004":"PokoUSBPlus";
	CString SmartType;
	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
	BOOL UserPinActivity();
	BOOL CardConnect();
	BOOL foInfoset();
	void RegisterForDeviceNotifications();
	//메모리 시스템 팝업창을 죽인다
	void KillDriveWindow(void);
// Dialog Data
	//{{AFX_DATA(CSecurityDlg)
	enum { IDD = IDD_SECURITY_DIALOG };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSecurityDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CPasswordDlg m_PassDlg;
	HICON m_hIcon;
	OSVERSIONINFO osi;
	// Generated message map functions
	//{{AFX_MSG(CSecurityDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	INT_PTR nDesktopWidth;
	INT_PTR nDesktopHeight;
	//PCSCControl m_SCardControl;
	afx_msg void OnTimer(UINT nIDEvent);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_)

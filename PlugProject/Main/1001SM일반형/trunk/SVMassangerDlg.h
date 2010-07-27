// SVMassangerDlg.h : header file
//

#if !defined(AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)
#define AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  LIsT_NON		0x00000080
#define  LIsT_TRAFFIC	0x00000001
#define  LIsT_CERTI		0x00000002
#define  LIST_PEACE		0x00000004
#define  LIsT_LAND		0x00000008
#define  LIsT_ANYQ		0x00000010

/////////////////////////////////////////////////////////////////////////////
// CSVMassangerDlg dialog
#include "LBListBox.h"
#include "HoverButton.h"

#include "PinDlg.h"	// Added by ClassView
#include "PopCardDlg.h"	// Added by ClassView
#include "PopPointDlg.h"	// Added by ClassView
#include "PopAutoLoginDlg.h"	// Added by ClassView
#include "PopInquiryDlg.h"	// Added by ClassView
#include "PopSecurityDlg.h"	// Added by ClassView
#include "PopCustomDlg.h"	// Added by ClassView
#include "PopSecurityOptDlg.h"	// Added by ClassView
#include "PopCardInfoDlg.h"	// Added by ClassView
#include "ScardInfo.h"	// Added by ClassView
#include "PictureEx.h"
#include "PopCertiGuide.h"	// Added by ClassView
#include "PopupDlg.h"	// Added by ClassView
#include "PopMemoryCtrDlg.h"

#define  WM_TRAYICON_MSG WM_USER + 1

#define  WM_SMARTCONNECT WM_USER+107  
#define  WM_TRAYMESSAGE  WM_USER+108  

struct _globaldata;
struct _spos;
class CSVMassangerDlg : public CDialog
{
// Construction
public:
	//각 클래스에서 공통으로 쓸 객체를 구조체로 만들어 설정하였다
	GLDATA* GL;
	//복호화 함수 (seedx)
	CString PinDeCrypt(CString pin);
	//오토로그인 상태인가를 체크하는 함수
	void AutoLoginCheck();
	//메인창을 Hide시킨다
	void DlgHide();
	//리스트 메뉴
	void SetListMenu(DWORD flag);
	//교통카드에 대한 사용 함수
	void MenuTmoney();
	//공인증서 관련 함수
	void MenuCerti();
	//보안창 설정 함수
	void MenuPeace();
	//제휴사별 관련 사이트 링크 함수
	void MenuAnyQland();
	//AnyQ 제품, 소개 및 관련 싸이트
	void MenuHelp();
	//스마트 카드 컨넥션
	BOOL CardConnect();
	//스마트 카드에서 제휴사 정보를 가지고 온다
	BOOL foInfoset();
	//세큐리티가 설정 되어져 있는가를 알기 위한 함수
	bool SecurityRegFunc();
	//메모리 관련 윈도우가 뛰우는 팝업창을 제거 한다
	void KillDriveWindow(void);
	CSVMassangerDlg(CWnd* pParent = NULL);	// standard constructor
	NOTIFYICONDATA  m_tnd;
	CPictureEx	m_staticBack;
	CString mycooper;
	bool autologin;
	DWORD Lflag;
	bool flag;
	int seconmenuidx;
	POS SVrc;
// Dialog Data
	//{{AFX_DATA(CSVMassangerDlg)
	enum { IDD = IDD_SVMASSANGER_DIALOG };
	CHoverButton	m_ButtonTm;
	CHoverButton	m_ButtonPeace;
	CHoverButton	m_ButtonCerti;
	CHoverButton	m_ButtonAnyq;
	CHoverButton	m_ButtonMin;
	CHoverButton	m_ButtonHelp;
	CLBListBox	m_List;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSVMassangerDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
	void RegisterForDeviceNotifications();
protected:
	CPopMemoryCtrDlg m_PopMemoryDlg;
	CPopCertiGuide m_PopCertiGuide;
	CPopSecurityOptDlg m_PopSecuOptDlg;
	CPopSecurityDlg m_PopSecuDlg;
//	CScardInfo m_CardInfo;
	CPopCardInfoDlg m_PopCardInfoDlg;
	CPopAutoLoginDlg m_PopAutoLoginDlg;
	
	CPopCustomDlg m_PopCustomDlg;
	CPopPointDlg m_PopPointDlg;
	CPopCardDlg m_PopCardDlg;
	CPopInquiryDlg m_PopInquDlg;
	CPinDlg m_Pindlg;

	DWORD  m_dwLastError;
	HANDLE m_hMutex;
	BOOL m_PinDlgflag;
	HICON m_hIcon;
	BOOL  m_bIsTrayIcon;
	OSVERSIONINFO osi;
	// Generated message map functions
	//{{AFX_MSG(CSVMassangerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnButtonMin();
	afx_msg void OnMenuMin();
	afx_msg void OnMenuExit();
	afx_msg void OnMenuOpen();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	afx_msg LRESULT TrayIconMsg(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
	DECLARE_MESSAGE_MAP()
private:
	//CPopupDlg m_PopupDlg;
	void RegistTrayIcon();
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)

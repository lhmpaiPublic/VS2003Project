// UpgradeServerDlg.h : header file
//

#if !defined(AFX_UPGRADESERVERDLG_H__65FB7A39_EAFC_4179_9D7E_6C2E13C60BD4__INCLUDED_)
#define AFX_UPGRADESERVERDLG_H__65FB7A39_EAFC_4179_9D7E_6C2E13C60BD4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include ".\\Control\\TrayIcon.h"
#include ".\\Control\\XListCtrl.h"
#include ".\\Control\\EasySize.h"


#include ".\\include\\com_define.h"

#define PGM_NAME	"Program Upgrade - 업그레이드 서버"

#define SEND_FILE	"PCcomm.dll"

#define WM_DISPLAY_DATA			WM_USER+10
#define	WM_ICON_NOTIFY			WM_USER+11

/////////////////////////////////////////////////////////////////////////////
// CUpgradeServerDlg dialog

class CUpgradeServerDlg : public CDialog
{	
DECLARE_EASYSIZE
// Construction
public:
	HANDLE m_hMutex;
	void UpdateFileName();
	BOOL SendFileSetting(CString szUVer,CString sFName,CString sFVer);
	CString DBSearch(CString szFileName);
	CString Convert_Variant_To_String(_variant_t &varString);
	void DB_Init();
	BOOL ConnectDB(CString strFilePath);
	BOOL IsDBOpen;
	_ConnectionPtr m_pCON ; // 연결 포인터
	_RecordsetPtr m_pRS;   // 레코드셋 포인터
	_CommandPtr m_pCOM ;    // 명령 포인터


	CUpgradeServerDlg(CWnd* pParent = NULL);	// standard constructor
	~CUpgradeServerDlg();

	CString m_sPGMName;
	CString m_strFileToSend;	// 보낼 파일 이름(경로포함)

    CString g_strFileVer;		// 보낼 파일 버전
	CString g_strFileName;		// 보낼 파일 이름
	CString g_strFileType;		// 보낼 파일 타입

	
	BOOL GetFileSize();

	int StartSockServer();
	void FileUpdateProc();

// Dialog Data
	//{{AFX_DATA(CUpgradeServerDlg)
	enum { IDD = IDD_UPGRADESERVER_DIALOG };

	int		m_nPort;
	int		m_iFd;

	CEdit	m_ctrlEditSendFile;

	double	 m_dFSSize;
	CString  m_sVerNo;

	CXListCtrl	m_List;

	// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUpgradeServerDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	CTrayIcon	m_TrayIcon;

	static UINT DoThread(LPVOID pParam);
	static UINT Th_From_TCP_Proc(LPVOID pParam);

	void InitListCtrl(CXListCtrl& list);

	void InsertListItem(int nItem, CString str);
	void UpdateProgressItem(int nItem, int pos);
	void UpdateListItem(int nItem, int nRet);


	////////////////////////////////////////
	// WINDOW SIZE 관련 변수
	////////////////////////////////////////
	int	m_minWidth, m_minHeight;
    bool m_bMinInfo;			// flag that GetMinMax wasn't called yet

	// Generated message map functions
	//{{AFX_MSG(CUpgradeServerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* pMMI);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSizing(UINT fwSide, LPRECT pRect);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnButtonFileopen();
	afx_msg void OnChangeEditVerno();
	afx_msg void OnMenuAbout();
	afx_msg void OnMenuExit();
	afx_msg void OnMenuOpen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg LONG OnTrayNotification(UINT wParam, LONG lParam);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UPGRADESERVERDLG_H__65FB7A39_EAFC_4179_9D7E_6C2E13C60BD4__INCLUDED_)

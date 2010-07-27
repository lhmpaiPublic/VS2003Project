// SVMassangerDlg.h : header file
//

#if !defined(AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)
#define AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  LIST_NON		0x00000080
#define  LIST_TRAFFIC	0x00000001
#define  LIST_CERTI		0x00000002
#define  LIST_PEACE		0x00000004
#define  LIST_LAND		0x00000008
#define  LIST_ANYQ		0x00000010

/////////////////////////////////////////////////////////////////////////////
// CSVMassangerDlg dialog
#define  MOUSE_COUNT	5
#define  WM_TRAYICON_MSG WM_USER + 1
#define  WM_FIND_CERTIFICATE WM_USER + 2

class CUDLLControl;
struct _globaldata;
struct _spos;
class CSVMassangerDlg : public CDialog
{
// Construction
public:
	//º¹È£È­ ÇÔ¼ö (seedx)
	CString PinDeCrypt(CString pin);
	//¸ÞÀÎÃ¢À» Hide½ÃÅ²´Ù
	//¸®½ºÆ® ¸Þ´º
	void SetListMenu(DWORD flag);
	//±³ÅëÄ«µå¿¡ ´ëÇÑ »ç¿ë ÇÔ¼ö
	bool MenuTraffic();
	//°øÀÎÁõ¼­ °ü·Ã ÇÔ¼ö
	bool MenuCerti();
	//º¸¾ÈÃ¢ ¼³Á¤ ÇÔ¼ö
	bool MenuPeace();
	//Á¦ÈÞ»çº° °ü·Ã »çÀÌÆ® ¸µÅ© ÇÔ¼ö
	bool MenuAnyQland();
	//AnyQ Á¦Ç°, ¼Ò°³ ¹× °ü·Ã ½ÎÀÌÆ®
	bool MenuHelp();
	//½º¸¶Æ® Ä«µå ÄÁ³Ø¼Ç
	BOOL CardConnect();
	//½º¸¶Æ® Ä«µå¿¡¼­ Á¦ÈÞ»ç Á¤º¸¸¦ °¡Áö°í ¿Â´Ù
	BOOL foInfoset();
	//¼¼Å¥¸®Æ¼°¡ ¼³Á¤ µÇ¾îÁ® ÀÖ´Â°¡¸¦ ¾Ë±â À§ÇÑ ÇÔ¼ö
	static bool SecurityRegFunc();
	//¸Þ¸ð¸® °ü·Ã À©µµ¿ì°¡ ¶Ù¿ì´Â ÆË¾÷Ã¢À» Á¦°Å ÇÑ´Ù
	void KillDriveWindow(void);
	CSVMassangerDlg(CWnd* pParent = NULL);	// standard constructor
	CPictureEx	m_staticBack;
	DWORD Lflag;
	bool flag;
	int seconmenuidx;
	static	CString mycooper;
	static POS SVrc;
	std::vector<int> Mousedata[MOUSE_COUNT];
	//ÇÁ·Î¼¼¼­ ½ÇÇàÇÏ±â À§ÇÑ ±ÇÇÑ ¼¼ÆÃ °ª
	static STARTUPINFO   sInfo; 
	//ÀÌ¹ÌÁö DLL ¸ðµâ
	static  HMODULE  hUse;
	//½º¸¶Æ®Ä«µå °´Ã¼
	//SmartCard °´Ã¤
	static PCSCControl* Card;
	//AQ20A¸Þ¸ð¸®,½º¸¶Æ®Ä«µå ¯… ÄÜÆ®·Ñ
	static CUDLLControl* UDll;
	//°¢ Å¬·¡½º¿¡¼­ °øÅëÀ¸·Î ¾µ °´Ã¼¸¦ ±¸Á¶Ã¼·Î ¸¸µé¾î ¼³Á¤ÇÏ¿´´Ù
	static GLDATA* GL;
	//¸Þ¸ð¸® Speed¼³Á¤À» Çß¾ú³ª, TRUE, FALSEµÑ´Ù ....
	static BOOL bMemorySpeed;
// Dialog Data
	//{{AFX_DATA(CSVMassangerDlg)
	enum { IDD = IDD_SVMASSANGER_DIALOG };
	CHoverButton	m_ButtonMin;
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
public:
	void RegisterForDeviceNotifications();
	CPopCertiGuide m_PopCertiGuide;
	CPopSecurityOptDlg m_PopSecuOptDlg;
	CPopSecurityDlg m_PopSecuDlg;
	CPopCardInfoDlg m_PopCardInfoDlg;
	CPinDlg m_Pindlg;
	CSpeedMemoryDlg m_SpeedMemoryDlg;
	CSecurityDlg m_SecurityDlg;
	CString SecuOpt;
protected:
	HANDLE m_hMutex;
	HICON m_hIcon;
	BOOL  m_bIsTrayIcon;
	HANDLE hSmartEvent;
	HANDLE hSmartBreak;
	BOOL SmartCardCommunication();
	static DWORD WINAPI ThreadProc(LPVOID param);
	int SCConnectCount;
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
	void RegistTrayIcon();
public:
	BOOL SmartCardThread();
	CRgn m_Rgn;
	void MessageActive();
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	void ModalKill();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SVMASSANGERDLG_H__A57A25A7_FAE8_11D5_81A8_00D0B790A174__INCLUDED_)

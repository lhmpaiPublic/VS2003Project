// AnyLoaderDlg.h : header file
//

#if !defined(AFX_ANYLOADERDLG_H__C643F8CA_54DA_4D8C_8E0C_2D9D89648E58__INCLUDED_)
#define AFX_ANYLOADERDLG_H__C643F8CA_54DA_4D8C_8E0C_2D9D89648E58__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define LOAD_MAXBUFFER        30720 

struct COMPONENT_DATA
{
	int nTag ;
	int nLen ;
	BYTE szData[LOAD_MAXBUFFER] ;
};

/////////////////////////////////////////////////////////////////////////////
// CAnyLoaderDlg dialog

class CAnyLoaderDlg : public CDialog
{
// Construction
public:
	void Auth_Delete(BYTE szAppAID[], int nLen1, BYTE szPkgAID[], int nLen2);
	CString g_szLogType;
	CString g_szKeyType;
	void procMainWindowTitleChange(CString sTitle);
	int procAuthCheck(int nFlag);
	int intAuthFlag;
	int activeReaderConnect(CString rName);
	CAnyLoaderDlg(CWnd* pParent = NULL);	// standard constructor

	CString FindDbData(int nIndex, CString szInput);
	int ReadCardData();
	int InsertCardData(CString szData);
	int ReadConfigValue();
	CString Convert_Variant_To_String(_variant_t &varString);
	int ConfigInitValue();
	BOOL Open_DB(CString strFilePath);
	~CAnyLoaderDlg();
	void MsgDisplayAndWriteLog(CString sMsg, int nCount, BYTE byData[]);
	int CardInit();
	int procLoadInstallRegister();
	int CardListConnect();
	int FindApplet();
	void MsgDisplay(CString szData);
	//void OnDisplay(WPARAM wParam , LPARAM lParam);
	int OnLoadMultipleLine(COMPONENT_DATA &pComponent , int P2 , int P1 );
	int read_CapFileInfo();
	void File_FindInformation(CString sFName);
	CString g_szReaderName;

	BOOL IsDBOpen;  //DB연결용
	_ConnectionPtr m_pCON ; // 연결 포인터
	_RecordsetPtr  m_pRS;   // 레코드셋 포인터
	_CommandPtr    m_pCOM; // 명령 포인터

	CString m_szCMKkek;
	CString m_szCMKmac;
	CString m_szCMKenc;

	BOOL IsKeyFile;  //Key File Check용
	int     g_CapFileCount;				//Load할 Cap화일 카운트

	CString g_Path1, g_Path2, g_Path3, g_Path4, g_Path5;
	COMPONENT_DATA pComponent1 ;
	COMPONENT_DATA pComponent2 ;
	COMPONENT_DATA pComponent3 ;
	COMPONENT_DATA pComponent4 ;
	COMPONENT_DATA pComponent5 ;
	COMPONENT_DATA pComponent6 ;
	COMPONENT_DATA pComponent7 ;
	COMPONENT_DATA pComponent8 ;
	COMPONENT_DATA pComponent9 ;
	COMPONENT_DATA pComponent10 ;
	COMPONENT_DATA pComponent11 ;

	int FindInformation( CString szToken , int nPos , BYTE szReadFile[] , long lDataSize , COMPONENT_DATA &pComponent );

	afx_msg void OnDelete();
// Dialog Data
	//{{AFX_DATA(CAnyLoaderDlg)
	enum { IDD = IDD_ANYLOADER_DIALOG };
	CComboBox	m_cbMType;
	CComboBox	m_cbServiceType;
	CComboBox	m_cbPP;
	CComboBox	m_cbIssueAuth;
	CComboBox	m_cbComp;
	CComboBox	m_cbChip;
	CComboBox	m_cbCardType;
	CComboBox	m_cbBra;
	CProgressCtrl	m_Prog;
	CListBox	m_lsListCommand;
	CComboBox	m_cbReaderName;
	CString	m_szReaderName;
	CString	m_szFilePath;
	CString	m_szListCommand;
	CString	m_szFilePath_1;
	CString	m_szFilePath_2;
	CString	m_szFilePath_3;
	CString	m_szFilePath_4;
	CString	m_szFileCount;
	CString	m_szStep_1;
	CString	m_szStep_2;
	CString	m_szStep_3;
	CString	m_szStep_4;
	CString	m_szCSN;
	CString	m_szBra;
	CString	m_szCardType;
	CString	m_szChip;
	CString	m_szComp;
	CString	m_szIssueAuth;
	CString	m_szPP;
	CString	m_szServiceType;
	BOOL	m_blFileCheck1;
	BOOL	m_blFileCheck2;
	BOOL	m_blFileCheck3;
	BOOL	m_blFileCheck4;
	BOOL	m_blFileCheck5;
	CString	m_szFilePath_5;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAnyLoaderDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;
	static UINT DoThread(LPVOID pParam);
	static UINT Th_From_TCP_Proc(LPVOID pParam);


	// Generated message map functions
	//{{AFX_MSG(CAnyLoaderDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLoadCapfile();
	afx_msg void OnLoadInstall();
	afx_msg void OnSelectReader();
	afx_msg void OnClose();
	afx_msg void OnLoadKeyset2();
	afx_msg HRESULT OnDisplay(WPARAM , LPARAM);
	afx_msg void OnRadioTmoney();
	afx_msg void OnRadioCerti();
	afx_msg void OnRadioManage();
	afx_msg void OnLoadDevice();
	afx_msg void OnReadCarddata();
	afx_msg void OnSelchangeComboReader();
	afx_msg void OnRadioCerti2();
	afx_msg void OnRadioTtown();
	afx_msg void OnUpdateCarddata();
	afx_msg void OnForceDelete();
	afx_msg void OnCardAuth();
	afx_msg void OnRadioMybi();
	afx_msg void OnCheckFileCheck1();
	afx_msg void OnRadioHsm();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANYLOADERDLG_H__C643F8CA_54DA_4D8C_8E0C_2D9D89648E58__INCLUDED_)

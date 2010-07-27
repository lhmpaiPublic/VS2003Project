// AnyLoaderDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AnyLoader.h" 
#include "AnyLoaderDlg.h"
#include "CardHeader.h"
#include ".\anyloaderdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

typedef struct READER_INFO
{
	CString strReaderName;
	CAnyLoaderDlg *dlg;
} READER_INFO;

#define WM_MESSAGEJOB WM_USER+1

void SeedEncRoundKey(DWORD *pdwRoundKey, BYTE *pbUserKey);
void SeedEncrypt(BYTE *pbData, DWORD *pdwRoundKey);
void SeedDecrypt(BYTE *pbData, DWORD *pdwRoundKey);

/////////////////////////////////////////////////////////////////////////////
// Data 변환 함수
void StrToBCD0(LPSTR&StrData, int BCDNum, BYTE* Result)
{
	BYTE Tmp = 0x00;
	// 31 32 -> 12 , 31 45 -> 1E
	for ( int StrIndex = 0, ResIndex = 0 ; ResIndex < BCDNum ; ResIndex++ )
	{
		Tmp = StrData[StrIndex++] ;
		if ( Tmp > 0x39 )	// A : 0x41 -> 0x0a
			Tmp = Tmp - 0x37 ;
		else
			Tmp = Tmp - 0x30;
		Result[ResIndex] = Tmp << 4;
		Tmp = StrData[StrIndex++] ;
		if ( Tmp > 0x39 )	// A : 0x41 -> 0x0a
			Tmp = Tmp - 0x37 ;
		else
			Tmp = Tmp - 0x30;
		Result[ResIndex] |= Tmp;
	}
}

void BCDToStr0(BYTE* BCDData, int BCDNum, BYTE* Result)
{
	BYTE Tmp = 0x00;
	int BCDIndex = 0, ResIndex = 0 ;
	for ( BCDIndex = 0, ResIndex = 0 ; BCDIndex < BCDNum ; BCDIndex++ )
	{
		Tmp = BCDData[BCDIndex] >> 4;
		if ( Tmp > 9 )
			Tmp += 0x37 ;
		else
			Tmp += 0x30 ;
		Result[ResIndex++] = Tmp;
		Tmp = BCDData[BCDIndex] & 0x0F;
		if ( Tmp > 9 )
			Tmp += 0x37 ;
		else
			Tmp += 0x30 ;
		Result[ResIndex++] = Tmp;
	}

	Result[ResIndex] = 0x00;
}

int BinaryToken( int nPos , BYTE Source[] , LPSTR& FindData , int nCmpLen , int nTotal )
{
	int nNewPos = 0 ; 
	int nSearch = -1 ;
	int j = 0 ;
	for ( int i = nPos ; i < nTotal ; i++ )
	{
		nSearch = memcmp( &Source[i] , &FindData[0] , nCmpLen ) ;
		if ( nSearch == 0 ) // Find 
		{
			nNewPos = i + nCmpLen ;
			return nNewPos ;
		}
	}
	return -1 ;
}
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAnyLoaderDlg dialog

CAnyLoaderDlg::CAnyLoaderDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAnyLoaderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAnyLoaderDlg)
	m_szReaderName = _T("");
	m_szFilePath = _T("");
	m_szListCommand = _T("");
	m_szFilePath_1 = _T("");
	m_szFilePath_2 = _T("");
	m_szFilePath_3 = _T("");
	m_szFilePath_4 = _T("");
	m_szFileCount = _T("");
	m_szStep_1 = _T("");
	m_szStep_2 = _T("");
	m_szStep_3 = _T("");
	m_szStep_4 = _T("");
	m_szCSN = _T("");
	m_szBra = _T("");
	m_szCardType = _T("");
	m_szChip = _T("");
	m_szComp = _T("");
	m_szIssueAuth = _T("");
	m_szPP = _T("");
	m_szServiceType = _T("");
	m_blFileCheck1 = FALSE;
	m_blFileCheck2 = FALSE;
	m_blFileCheck3 = FALSE;
	m_blFileCheck4 = FALSE;
	m_blFileCheck5 = FALSE;
	m_szFilePath_5 = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	CoInitialize(NULL);  // COM관련 개체 초기화 
}

void CAnyLoaderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAnyLoaderDlg)
	DDX_Control(pDX, IDC_COMBO_MYBIISSUETYPE, m_cbMType);
	DDX_Control(pDX, IDC_COMBO_SERVICTYPE, m_cbServiceType);
	DDX_Control(pDX, IDC_COMBO_PP, m_cbPP);
	DDX_Control(pDX, IDC_COMBO_ISSUEAUTH, m_cbIssueAuth);
	DDX_Control(pDX, IDC_COMBO_COMP, m_cbComp);
	DDX_Control(pDX, IDC_COMBO_CHIP, m_cbChip);
	DDX_Control(pDX, IDC_COMBO_CARDTYPE, m_cbCardType);
	DDX_Control(pDX, IDC_COMBO_BRA, m_cbBra);
	DDX_Control(pDX, IDC_PROGRESS, m_Prog);
	DDX_Control(pDX, IDC_LIST_COMMAND, m_lsListCommand);
	DDX_Control(pDX, IDC_COMBO_READER, m_cbReaderName);
	DDX_CBString(pDX, IDC_COMBO_READER, m_szReaderName);
	DDX_LBString(pDX, IDC_LIST_COMMAND, m_szListCommand);
	DDX_Text(pDX, IDC_FILE_PATH_1, m_szFilePath_1);
	DDX_Text(pDX, IDC_FILE_PATH_2, m_szFilePath_2);
	DDX_Text(pDX, IDC_FILE_PATH_3, m_szFilePath_3);
	DDX_Text(pDX, IDC_FILE_PATH_4, m_szFilePath_4);
	DDX_Text(pDX, IDC_FILE_COUNT, m_szFileCount);
	DDX_Text(pDX, IDC_FILE_STEP_1, m_szStep_1);
	DDX_Text(pDX, IDC_FILE_STEP_2, m_szStep_2);
	DDX_Text(pDX, IDC_FILE_STEP_3, m_szStep_3);
	DDX_Text(pDX, IDC_FILE_STEP_4, m_szStep_4);
	DDX_Text(pDX, IDC_CSN, m_szCSN);
	DDV_MaxChars(pDX, m_szCSN, 8);
	DDX_CBString(pDX, IDC_COMBO_BRA, m_szBra);
	DDX_CBString(pDX, IDC_COMBO_CARDTYPE, m_szCardType);
	DDX_CBString(pDX, IDC_COMBO_CHIP, m_szChip);
	DDX_CBString(pDX, IDC_COMBO_COMP, m_szComp);
	DDX_CBString(pDX, IDC_COMBO_ISSUEAUTH, m_szIssueAuth);
	DDX_CBString(pDX, IDC_COMBO_PP, m_szPP);
	DDX_CBString(pDX, IDC_COMBO_SERVICTYPE, m_szServiceType);
	DDX_Check(pDX, IDC_CHECK_FILE_CHECK1, m_blFileCheck1);
	DDX_Check(pDX, IDC_CHECK_FILE_CHECK2, m_blFileCheck2);
	DDX_Check(pDX, IDC_CHECK_FILE_CHECK3, m_blFileCheck3);
	DDX_Check(pDX, IDC_CHECK_FILE_CHECK4, m_blFileCheck4);
	DDX_Check(pDX, IDC_CHECK_FILE_CHECK5, m_blFileCheck5);
	DDX_Text(pDX, IDC_FILE_PATH_5, m_szFilePath_5);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAnyLoaderDlg, CDialog)
	//{{AFX_MSG_MAP(CAnyLoaderDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_LOAD_CAPFILE, OnLoadCapfile)
	ON_BN_CLICKED(IDC_LOAD_INSTALL, OnLoadInstall)
	ON_BN_CLICKED(IDC_SELECT_READER, OnSelectReader)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_LOAD_KEYSET2, OnLoadKeyset2)
	ON_BN_CLICKED(IDC_RADIO_TMONEY, OnRadioTmoney)
	ON_BN_CLICKED(IDC_RADIO_CERTI, OnRadioCerti)
	ON_BN_CLICKED(IDC_RADIO_MANAGE, OnRadioManage)
	ON_BN_CLICKED(IDC_LOAD_DEVICE, OnLoadDevice)
	ON_BN_CLICKED(IDC_READ_CARDDATA, OnReadCarddata)
	ON_CBN_SELCHANGE(IDC_COMBO_READER, OnSelchangeComboReader)
	ON_BN_CLICKED(IDC_RADIO_CERTI2, OnRadioCerti2)
	ON_BN_CLICKED(IDC_RADIO_TTOWN, OnRadioTtown)
	ON_BN_CLICKED(IDC_UPDATE_CARDDATA, OnUpdateCarddata)
	ON_BN_CLICKED(IDC_FORCE_DELETE, OnForceDelete)
	ON_BN_CLICKED(IDC_CARD_AUTH, OnCardAuth)
	ON_BN_CLICKED(IDC_RADIO_MYBI, OnRadioMybi)
	ON_BN_CLICKED(IDC_CHECK_FILE_CHECK1, OnCheckFileCheck1)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_BN_CLICKED(IDC_RADIO_HSM, OnRadioHsm)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_MESSAGEJOB ,OnDisplay)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAnyLoaderDlg message handlers

BOOL CAnyLoaderDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon	

	//마이비 발급타입 설정 Real(0), Test(1)
	m_cbMType.SetCurSel(0);

	//Card Reader 찾기 AnyCardIssue.mdb
	OnLoadDevice();		

	//타이틀에 인증, 휴즈, 로그 표시
	char tempbuf[1024];
	TCHAR WinPath[1024];
	CString szTemp,szTemp1;

	//퓨즈 여부 표시
	GetSystemDirectory(WinPath,1024); 
	szTemp = WinPath;
	GetPrivateProfileString("FUSE", "FUSE", "", tempbuf, 1024,szTemp + "\\Any.ini");
	szTemp = tempbuf;
	g_szLogType = " , FUSE: " + szTemp;

	//LOG Display 여부 표시
	GetSystemDirectory(WinPath,1024); 
	szTemp = WinPath;
	GetPrivateProfileString("LOG", "LOG", "", tempbuf, 1024,szTemp + "\\Any.ini");
	szTemp = tempbuf;
	g_szLogType = g_szLogType + " , LOG: " + szTemp;

	//프로그램 인증처리 후 화면 상단 표시
	intAuthFlag = 0; //무조건 인증해야함
	procMainWindowTitleChange(" 인증: N ");
	intAuthFlag = 1; //무조건 인증 되어 있음
	procMainWindowTitleChange(" 인증: Y ");
	
	//DB Connect
	m_pCON = NULL; // 연결 포인터
	m_pRS = NULL;   // 레코드셋 포인터
	m_pCOM = NULL;    // 명령 포인터
	IsDBOpen = FALSE;

    m_pCON.CreateInstance(__uuidof(Connection));
    m_pRS.CreateInstance(__uuidof(Recordset));
	m_pCOM.CreateInstance(__uuidof(Command));

	if (1 != Open_DB(".\\AnyCardIssue.mdb"))
		MessageBox("DB 연결 에러");
	else
		ConfigInitValue();	//DB조회 후에 초기값 설정

//	//윈도위 최상위 표시하기 SWP_NOACTIVATE 
//	SetWindowPos(&wndTopMost, 0,0,0,0, SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CAnyLoaderDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CAnyLoaderDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CAnyLoaderDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CAnyLoaderDlg::OnLoadCapfile() 
{
	// TODO: Add your control notification handler code here
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	if (IsDlgButtonChecked(IDC_CHECK_INIT) == BST_CHECKED)
	{
		g_CapFileCount = 0;
		GetDlgItem(IDC_FILE_PATH_1)->SetWindowText("");
		GetDlgItem(IDC_FILE_PATH_2)->SetWindowText("");
		GetDlgItem(IDC_FILE_PATH_3)->SetWindowText("");
		GetDlgItem(IDC_FILE_PATH_4)->SetWindowText("");
		GetDlgItem(IDC_FILE_PATH_5)->SetWindowText("");
	}

	// Open File Dialog를 사용하기 위해 선언
	char  szFilterName[] = "CAP file (*.cap) | *.cap | all file(*.*)| *.*||";  
	CFileDialog   fFile( TRUE,"CAP","*.cap",OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT|
						 OFN_NODEREFERENCELINKS,szFilterName,NULL ) ;
	
	CFile pTempFile ;

	CString szFileName;			//Load된 CAP화일명
	CString szExtension;		//Load된 CAP화일 확장자
	CString szName;				

	//CAP File Load를 위한 OPEN Dialog 생성
	if ( fFile.DoModal() == IDOK )
	{   
		if ( fFile.GetFileName().GetLength() < 7 )
		{
			do 
			{
				if ( fFile.DoModal() == IDOK )
					szFileName = fFile.GetFileName() ;
				else
					return ;
			} while ( szFileName.GetLength() > 1  ) ;
		}
		else
			szFileName = fFile.GetFileName() ;
	}
	else
	{
		return ;
	}
	
	//File 확장자 검증
	szExtension = szFileName.Right(3) ;
	if ( szExtension != "cap" )
	{
		//확장자 에러 메시지 출력 필요함	
		return ;
	}
	
	//File 위치 경로 확인
	szName = fFile.GetPathName() ;

	if (g_CapFileCount == 0)
	{
		GetDlgItem(IDC_FILE_PATH_1)->SetWindowText(szName);
		g_CapFileCount +=1;
	}
	else if (g_CapFileCount == 1)
	{
		GetDlgItem(IDC_FILE_PATH_2)->SetWindowText(szName);
		g_CapFileCount +=1;
	}
	else if (g_CapFileCount == 2)
	{
		
		GetDlgItem(IDC_FILE_PATH_3)->SetWindowText(szName);
		g_CapFileCount +=1;
	}
	else if (g_CapFileCount == 3)
	{
		GetDlgItem(IDC_FILE_PATH_4)->SetWindowText(szName);
		g_CapFileCount +=1;
	}
	else if (g_CapFileCount == 4)
	{
		GetDlgItem(IDC_FILE_PATH_5)->SetWindowText(szName);
		g_CapFileCount +=1;
	}
	
	CString szTemp;

	szTemp.Format(" 로드된 File 갯수 :  %d 개", g_CapFileCount);
	GetDlgItem(IDC_FILE_COUNT)->SetWindowText(szTemp);
}

//  CAP File 정보 Load
int CAnyLoaderDlg::FindInformation(CString szToken, int nPos, BYTE szReadFile[], long lDataSize, COMPONENT_DATA &pComponent)
{
	int nLen = 0 , nNewPos = -1 , nTag = 0 , nInformLen = 0 , nCapPos = 0 ;
	BYTE szLen[4] ;

	memset( szLen , 0x00 , 4 ) ;
	
	nNewPos = nPos ;
	nNewPos = BinaryToken( nPos , szReadFile , (LPSTR&)szToken , szToken.GetLength() , lDataSize ) ;
	if ( nNewPos < 0 )
		return -1 ;
	memset( szLen , 0x00 , 4 ) ;
	pComponent.nTag = szReadFile[nNewPos] ;			// TAG -> 0x01
	szLen[0] = szReadFile[nNewPos+2] ;		// Length ( Header.cap 전체 길이 )
	szLen[1] = szReadFile[nNewPos+1] ;

//	nNewPos += 2 ;	
	memcpy( (char*)&nInformLen , szLen , 2 ) ;
	pComponent.nLen = nInformLen + 3 ;			// TAG -> 0x01

//	nNewPos += 2 ;
	memcpy( pComponent.szData , &szReadFile[nNewPos] , nInformLen+3 ) ;
	
	nNewPos = nNewPos + nInformLen + 3 ;	// 다음 cap 위치

	return nNewPos ;
}

void CAnyLoaderDlg::OnLoadInstall() 
{
	// TODO: Add your control notification handler code here
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	if (IsKeyFile == FALSE)
	{
		MessageBox("키, CAP파일 정보가 없습니다.");
		return;
	}
	
	// File Info Read
	int i = 0, nRet = 0;

	GetDlgItem(IDC_FILE_STEP_1)->SetWindowText("");
	GetDlgItem(IDC_FILE_STEP_2)->SetWindowText("");
	GetDlgItem(IDC_FILE_STEP_3)->SetWindowText("");
	GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("");

	CardListConnect();
	BYTE HostRandom[1];

	SCManager.wrt_logfile("",0,HostRandom);
	SCManager.wrt_logfile("==========================================================",0,HostRandom);
	SCManager.wrt_logfile("========================= START  =========================",0,HostRandom);
	SCManager.wrt_logfile("==========================================================",0,HostRandom);
	SCManager.wrt_logfile("",0,HostRandom);

	if (IsDlgButtonChecked(IDC_CHECK_CARD_INIT) == BST_CHECKED)
	{
		GetDlgItem(IDC_FILE_STEP_1)->SetWindowText("");
		nRet = CardInit();
		if (nRet < 1) 
		{
			GetDlgItem(IDC_FILE_STEP_1)->SetWindowText("1. Initialize Fail");
			return;
		}
		GetDlgItem(IDC_FILE_STEP_1)->SetWindowText("1. Initialize OK");
		CardListConnect();
		
		//Card Manager		
		CString szAppletAID;
		BYTE    byAppletAID[30];

		szAppletAID = CARD_MANAGER_AID;  
		memset(byAppletAID, 0x00, 30);
		StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;
		
		SelectFile(byAppletAID, 8);	
	}


	CString szAppletAID;
	BYTE    byAppletAID[30];

	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, 30);
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;
	
	SelectFile(byAppletAID, 8);

	GetDlgItem(IDC_FILE_STEP_2)->SetWindowText("");
	GetDlgItem(IDC_FILE_STEP_3)->SetWindowText("");
	GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("");

	for (i=0 ; i< g_CapFileCount; i++)
	{
		m_lsListCommand.ResetContent();
		if (i == 0) 
		{
			if (IsDlgButtonChecked(IDC_CHECK_FILE_CHECK1) == BST_CHECKED)
			{
				GetDlgItemText( IDC_FILE_PATH_1, szAppletAID );
				File_FindInformation(szAppletAID);
				nRet = procLoadInstallRegister();

				if (nRet < 1) 
				{
					PlaySound("error.wav",NULL, SND_FILENAME|SND_ASYNC);
					GetDlgItem(IDC_FILE_STEP_2)->SetWindowText("2. 1번 화일 로드 Fail");
					break;
				}
				GetDlgItem(IDC_FILE_STEP_2)->SetWindowText("2. 1번 화일 로드 OK");
			}
		}
		else if (i == 1)
		{
			if (IsDlgButtonChecked(IDC_CHECK_FILE_CHECK2) == BST_CHECKED)
			{
				GetDlgItemText( IDC_FILE_PATH_2, szAppletAID );
				File_FindInformation(szAppletAID);
				nRet = procLoadInstallRegister();
				if (nRet < 1) 
				{
					PlaySound("error.wav",NULL, SND_FILENAME|SND_ASYNC);
					GetDlgItem(IDC_FILE_STEP_3)->SetWindowText("3. 2번 화일 로드 Fail");
					break;
				}
				GetDlgItem(IDC_FILE_STEP_3)->SetWindowText("3. 2번 화일 로드 OK");
			}
		}
		else if (i == 2)
		{
			if (IsDlgButtonChecked(IDC_CHECK_FILE_CHECK3) == BST_CHECKED)
			{
				GetDlgItemText( IDC_FILE_PATH_3, szAppletAID );
				File_FindInformation(szAppletAID);
				nRet = procLoadInstallRegister();
				if (nRet < 1) 
				{
					PlaySound("error.wav",NULL, SND_FILENAME|SND_ASYNC);
					GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("4. 3번 화일 로드 Fail");
					break;
				}
				GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("4. 3번 화일 로드 OK");
			}
		}
		else if (i == 3)
		{
			if (IsDlgButtonChecked(IDC_CHECK_FILE_CHECK4) == BST_CHECKED)
			{
				GetDlgItemText( IDC_FILE_PATH_4, szAppletAID );
				File_FindInformation(szAppletAID);
				nRet = procLoadInstallRegister();
				if (nRet < 1) 
				{
					PlaySound("error.wav",NULL, SND_FILENAME|SND_ASYNC);
					GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("5. 4번 화일 로드 Fail");
					break;
				}
				GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("5. 4번 화일 로드 OK");
			}		
		}
		else if (i == 4)
		{
			if (IsDlgButtonChecked(IDC_CHECK_FILE_CHECK5) == BST_CHECKED)
			{
				GetDlgItemText( IDC_FILE_PATH_5, szAppletAID );
				File_FindInformation(szAppletAID);
				nRet = procLoadInstallRegister();
				if (nRet < 1) 
				{
					PlaySound("error.wav",NULL, SND_FILENAME|SND_ASYNC);
					GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("6. 5번 화일 로드 Fail");
					break;
				}
				GetDlgItem(IDC_FILE_STEP_4)->SetWindowText("6. 5번 화일 로드 OK");
			}		
		}
	}

	MsgDisplay("==========================================");
	MsgDisplay("==== Applet Load and Install 완료 ====");
	MsgDisplay("==========================================");

	PlaySound("ok.wav",NULL, SND_FILENAME|SND_ASYNC);

	FindApplet();

    SCManager.wrt_logfile("",0,HostRandom);
	SCManager.wrt_logfile("==========================================================",0,HostRandom);
	SCManager.wrt_logfile("=========================  END   =========================",0,HostRandom);
	SCManager.wrt_logfile("==========================================================",0,HostRandom);
	SCManager.wrt_logfile("",0,HostRandom);

}

void CAnyLoaderDlg::OnSelectReader() 
{
	// TODO: Add your control notification handler code here

	if (m_cbReaderName.GetCount() < 1 )
	{
		SCManager.ErrorMsg("장치가 연결되지 않았습니다..");
		return;
	}
	
	m_cbReaderName.GetLBText(m_cbReaderName.GetCurSel(), m_szReaderName);
	g_szReaderName = m_szReaderName;

	SCManager.m_SCardDisconnect();
	if (SCARD_S_SUCCESS != SCManager.m_SCardConnect(g_szReaderName))
	{
		SCManager.ErrorMsg("발급할 카드를 단말기에 삽입 해주시기 바랍니다.");
		return;
	}

	FindApplet();
	
}

void CAnyLoaderDlg::File_FindInformation(CString sFName)
{
	//Applet Load를 위한 메모리 생성용 선언
	BYTE *szReadFile ;			//화일정보 저장 메모리
	CString szTok ;				//화일명 저장
	int nInformLen = 0 ;

	CFile pFile ;
	CFileStatus pStatus ;		//File Size Read하기 위해 사용
	UINT lSize = 0 ;				//Load한 File Size 저정
	int nPos = 0 ;				//File에서 읽어야할 Position
	int nTotalSize = 0;			//Install하기 위해 필요한 데이터 사이즈
	int nNoFoundCount = 0 ;		//개별 File Read Error 시에 Return 결과값
	
	pFile.Open( sFName , CFile::modeRead ) ;
	
	pFile.GetStatus( pStatus ) ;
	
	//File 크기 저장
	lSize =(UINT) pStatus.m_size ;
	
	//File 크기 만큼 Memory에 File 정보 저장
	szReadFile = new BYTE[lSize+1] ;
	pFile.Read( szReadFile , lSize ) ;
	nPos = 0 ;

//////////////////////////////////////////////////////////////////////////////////
// pComponent 초기화
//////////////////////////////////////////////////////////////////////////////////
	pComponent1.nLen = 0;  pComponent1.nTag = 0;  memset(pComponent1.szData, 0x00, LOAD_MAXBUFFER);
	pComponent2.nLen = 0;  pComponent2.nTag = 0;  memset(pComponent2.szData, 0x00, LOAD_MAXBUFFER);
	pComponent3.nLen = 0;  pComponent3.nTag = 0;  memset(pComponent3.szData, 0x00, LOAD_MAXBUFFER);
	pComponent4.nLen = 0;  pComponent4.nTag = 0;  memset(pComponent4.szData, 0x00, LOAD_MAXBUFFER);
	pComponent5.nLen = 0;  pComponent5.nTag = 0;  memset(pComponent5.szData, 0x00, LOAD_MAXBUFFER);
	pComponent6.nLen = 0;  pComponent6.nTag = 0;  memset(pComponent6.szData, 0x00, LOAD_MAXBUFFER);
	pComponent7.nLen = 0;  pComponent7.nTag = 0;  memset(pComponent7.szData, 0x00, LOAD_MAXBUFFER);
	pComponent8.nLen = 0;  pComponent8.nTag = 0;  memset(pComponent8.szData, 0x00, LOAD_MAXBUFFER);
	pComponent9.nLen = 0;  pComponent9.nTag = 0;  memset(pComponent9.szData, 0x00, LOAD_MAXBUFFER);
	pComponent10.nLen = 0; pComponent10.nTag = 0; memset(pComponent10.szData, 0x00, LOAD_MAXBUFFER);
	pComponent11.nLen = 0; pComponent11.nTag = 0; memset(pComponent11.szData, 0x00, LOAD_MAXBUFFER);

//////////////////////////////////////////////////////////////////////////////////
// Cap File Information
//////////////////////////////////////////////////////////////////////////////////
	szTok = "Header.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent1 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}

	szTok = "Directory.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent2 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "Import.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent3 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "Applet.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent4 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "Class.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent5 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "Method.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent6 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "StaticField.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent7 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	
	szTok = "Export.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent8 ) ;
	if ( nPos < 1 )
		nNoFoundCount = 1 ;
	
	szTok = "ConstantPool.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent9 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
	

	szTok = "RefLocation.cap" ;
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent10 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}

	szTok = "Descriptor.cap" ;  //Descriptor
	nPos = FindInformation( szTok , 0 , szReadFile , lSize , pComponent11 ) ;
	if ( nPos < 1 )
	{
		pFile.Close() ;
		delete [] szReadFile ;
		MessageBox("Error") ; return ;
	}
//----------------------	
	nTotalSize = pComponent1.nLen + pComponent2.nLen + pComponent3.nLen ; 
	nTotalSize += pComponent4.nLen + pComponent5.nLen + pComponent6.nLen ; 
	nTotalSize += pComponent7.nLen + pComponent8.nLen + pComponent9.nLen ; 
	nTotalSize += pComponent10.nLen;
	//TotalSize += pComponent11.nLen;  
	
	//nTotalSize = nTotalSize + ( ( 10 - nNoFoundCount ) * 3 ) ;
	
	pFile.Close() ;
	delete [] szReadFile ;
}

void CAnyLoaderDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default	

    if (IsDBOpen)	m_pCON->Close();   // 현재 연결되어있다면 해제.

	DeleteFile("c:\\CapFileIno.txt");

	CString szTemp;
	szTemp.Format("%d",g_CapFileCount);
	SCManager.wrt_CapFileInfo(szTemp);

	GetDlgItemText( IDC_FILE_PATH_1, szTemp );
	SCManager.wrt_CapFileInfo(szTemp);

	GetDlgItemText( IDC_FILE_PATH_2, szTemp );
	SCManager.wrt_CapFileInfo(szTemp);

	GetDlgItemText( IDC_FILE_PATH_3, szTemp );
	SCManager.wrt_CapFileInfo(szTemp);

	GetDlgItemText( IDC_FILE_PATH_4, szTemp );
	SCManager.wrt_CapFileInfo(szTemp);

	GetDlgItemText( IDC_FILE_PATH_5, szTemp );
	SCManager.wrt_CapFileInfo(szTemp);

	CDialog::OnClose();
}

int CAnyLoaderDlg::read_CapFileInfo()
{
    CStdioFile file1, file2;
    CFileException e;
    CString strLineBuffer;
    CString strFlag;
	int nLineCount = 1;

	try{
		if(file1.Open("c:\\CapFileIno.txt", CFile::modeRead, &e))
		{
			while(file1.ReadString(strFlag))
			{
				strLineBuffer = strFlag;
				if (nLineCount == 1)
					{
						if (strLineBuffer.GetLength() > 0 )	g_CapFileCount = atoi(strLineBuffer.Mid(0,1));
					}
				else if (nLineCount == 2)
					{
						if (strLineBuffer.GetLength() > 0 )	
							g_Path1 = strLineBuffer.Mid(0,strLineBuffer.GetLength()-1);
					}
				else if (nLineCount == 3)
					{
						if (strLineBuffer.GetLength() > 0 )	
							g_Path2 = strLineBuffer.Mid(0,strLineBuffer.GetLength()-1);
					}
				else if (nLineCount == 4)
					{
						if (strLineBuffer.GetLength() > 0 )	
							g_Path3 = strLineBuffer.Mid(0,strLineBuffer.GetLength()-1);
					}
				else if (nLineCount == 5)
					{
						if (strLineBuffer.GetLength() > 0 )	
							g_Path4 = strLineBuffer.Mid(0,strLineBuffer.GetLength()-1);
					}
				else if (nLineCount == 6)
					{
						if (strLineBuffer.GetLength() > 0 )	
							g_Path5 = strLineBuffer.Mid(0,strLineBuffer.GetLength()-1);
					}
				nLineCount += 1;
			}
		}
		else
		{
			MessageBox("CAP파일 정보 파일이 없습니다");
			IsKeyFile = FALSE;
			return 0;
		}
	}
	catch(...)
	{
		MessageBox("CAP파일 정보 파일이 없습니다");
		IsKeyFile = FALSE;
		return 0;
	}
    file1.Close();
	
	//Key File Read
	CString szTemp, szKey;
	
	nLineCount = 1;
	/*
	szKey = "DA3D4E912B3A4C5D7E8D3B5A6A7C817A";	//일반
	szKey = "250C6806835B509405FD1D6B2D27EB3D"; //마이비
	*/
	
	try
	{
		if(file2.Open("c:\\Key.dat", CFile::modeRead, &e))
		{
			while(file2.ReadString(strFlag))
			{
				strLineBuffer = strFlag;
				
				if (strLineBuffer == "FB8E3ED6EB339BAC9CEF52BE9B7D6809")	//MYBi
				{
					szKey = "250C6806835B509405FD1D6B2D27EB3D"; //마이비
				}
				else if (strLineBuffer == "E989E8D65A2DA339F5643EA81D4764DF")	//Test
				{
					szKey = "DA3D4E912B3A4C5D7E8D3B5A6A7C817A";	//일반
				}
				else if (strLineBuffer == "A53FCC8C432433747275F9AEC1A19EC7")	//Real
				{
					szKey = "DA3D4E912B3A4C5D7E8D3B5A6A7C817A";	//일반
				}
				else	//T Money USIM Test를 위한 Key 추가 : 2009.05.22 - 정상배
				{
					szKey = "DA3D4E912B3A4C5D7E8D3B5A6A7C817A";	//일반
				}

				if (nLineCount == 1)
					{
						if (strLineBuffer.GetLength() > 0 )
						{
							szTemp = strLineBuffer.Mid(0,32);
							m_szCMKenc = SCManager.StrToEnc(szTemp, szKey, 1);
						}
					}
				
				else if (nLineCount == 2)
					{
						if (strLineBuffer.GetLength() > 0 )
						{
							szTemp = strLineBuffer.Mid(0,32);
							m_szCMKmac = SCManager.StrToEnc(szTemp, szKey, 1);
						}
					}
				else if (nLineCount == 3)
					{
						if (strLineBuffer.GetLength() > 0 )
						{
							szTemp = strLineBuffer.Mid(0,32);
							m_szCMKkek = SCManager.StrToEnc(szTemp, szKey, 1);
						}
					}
				nLineCount += 1;
			}
		}
		else
		{
			MessageBox("키파일이 없습니다");
			IsKeyFile = FALSE;
			return 0;
		}
	}
	catch(...)
	{
		MessageBox("키파일이 없습니다");
		IsKeyFile = FALSE;
		return 0;
	}
	

	if (m_szCMKenc == "404142434445464748494A4B4C4D4E4F")
		g_szKeyType = "Test";
	else if (m_szCMKenc == "4D59424926416E79517569746F757320")
		g_szKeyType = "MYBi";
	else if (m_szCMKenc == "414E5951542D504C5553495353554552")
		g_szKeyType = "Real";
	else
	{
		g_szKeyType = "키에러";
		IsKeyFile = false;
	}

    file2.Close();

	IsKeyFile = TRUE;
	return 1;

}

void CAnyLoaderDlg::OnLoadKeyset2() 
{
	//AfxBeginThread(Th_From_TCP_Proc, this);
	//return;
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	ReadConfigValue();
	return;
	//PlaySound("ok.wav",NULL, SND_FILENAME|SND_ASYNC);
	//sndPlaySound( "ArriveCar.wav", SND_ASYNC );
	//return;
	CString szSource, szKey, szResult;

	//szSource ="D023878A5C6B32185C658D4134687889";
	//szKey ="DA3D4E912B3A4C5D7E8D3B5A6A7C817A";
	//szResult = SCManager.StrToEnc(szSource, szKey, 0);
	//m_lsListCommand.AddString(szResult);
	
	//Test Key
	//BYTE pbData[16]    = {0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F};	
	//Issuer Key
	//BYTE pbData[16]    = {0x54, 0x2D, 0x50, 0x4C, 0x55, 0x53, 0x20, 0x41, 0x4E, 0x59, 0x51, 0x20, 0x5A, 0x45, 0x52, 0x4F};
	BYTE pbData[16]    = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	//{0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	//User Key
	//BYTE pbData[16]    = {0x55, 0x53, 0x45, 0x52, 0x20, 0x50, 0x55, 0x42, 0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x20};
	Man_Authentication(pbData);
	return;
	// TODO: Add your control notification handler code here
	
	DWORD pdwRoundKey[32];
	//BYTE pbUserKey[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	BYTE pbUserKey[16]    = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};	
	//BYTE pbData[16]    = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};	

	//Key Schedule Algorithm
	SeedEncRoundKey(pdwRoundKey, pbUserKey);
	
		
	//Encryption Algorithm 
	SeedEncrypt(pbData, pdwRoundKey);
	CString cResult, s;
	
	s = "";
	int i;
	for (i=0;i<16;i++)
	{
		cResult.Format("%0.2x",pbData[i]);
		s = s + cResult + " ";
	}
	AfxMessageBox(s);

	//Decryption Algorithm
	SeedDecrypt(pbData, pdwRoundKey);
	s = "";
	for (i=0;i<16;i++)
	{
		cResult.Format("%0.2x",pbData[i]);
		s = s + cResult + " ";
	}
	AfxMessageBox(s);
	//Seed_Encrypt(int Mode, 
}

int CAnyLoaderDlg::OnLoadMultipleLine(COMPONENT_DATA &pComponent, int P2, int P1)
{

	int nLen = 0 , j = 0 , nRet = 0 ;
	BYTE szCardData[156] ;
	CString szTemp;

	nLen = pComponent.nLen ;
	if ( nLen == 0 )
		return P2 ;
	else if ( P1 == 1 )
	{
		for (  j = 0 ; ; j++ )
		{
			memset( szCardData , 0x00 , 152 ) ;
			if ( nLen > 0x80 )
			{
				szTemp.Format("%0.2d",j);
				MsgDisplay("Inner Step - " + szTemp);
				memcpy( &szCardData[0] , &pComponent.szData[j*0x80] , 0x80 ) ;
				nRet = Load( szCardData , 0x00 , P2+j, 0x80 ) ;
				nLen = nLen - 0x80 ;
			}
			else if ( nLen > 0 )
			{
				szTemp.Format("%0.2d",j);
				MsgDisplay("Inner Step - " + szTemp);
				memcpy( &szCardData[0] , &pComponent.szData[j*0x80] , nLen+3 ) ;
				nRet = Load( szCardData , 0x80 , P2+j , nLen ) ;
				j++ ;
				break ;
			}
			else
				break ;
		}
	}
	else
	{
		for (  j = 0 ; ; j++ )
		{
			memset( szCardData , 0x00 , 152 ) ;
			if ( nLen >= 0x80 )
			{
				szTemp.Format("%0.2d",j);
				MsgDisplay("Inner Step - " + szTemp);
				memcpy( &szCardData[0] , &pComponent.szData[j*0x80] , 0x80 ) ;
				nRet = Load( szCardData , 0x00 , P2+j, 0x80 ) ;
				nLen = nLen - 0x80 ;
			}
			else if ( nLen > 0 )
			{
				szTemp.Format("%0.2d",j);
				MsgDisplay("Inner Step - " + szTemp);
				memcpy( &szCardData[0] , &pComponent.szData[j*0x80] , nLen ) ;
				nRet = Load( szCardData , 0x00 , P2+j , nLen ) ;
				j++ ;
				break ;
			}
			else
				break ;
		}
	}
	return j+P2 ;
}

HRESULT CAnyLoaderDlg::OnDisplay(WPARAM wParam, LPARAM lParam)
{
	CString s = (LPCSTR)lParam;
	
	m_lsListCommand.AddString(s);
	m_lsListCommand.SendMessage(WM_VSCROLL, SB_BOTTOM, NULL); 
	return S_OK;
}

void CAnyLoaderDlg::OnDelete() 
{
	// TODO: Add your control notification handler code here
	// delete applet and delete pakcage
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	int nLen1 = 0 , nLen2 = 0 , i = 0;
	BYTE szPkgAID[20],szAppAID[20] ;
	CString szAppID, szPkgID, szAppletName;

	CardListConnect();
	m_lsListCommand.ResetContent();

	if (IsDlgButtonChecked(IDC_CHECK_CARD_ALL_DELETE) == BST_CHECKED) //일괄 삭제
	{
		memset( szAppAID , 0x00 , 20 ) ;
		memset( szPkgAID , 0x00 , 20 ) ;

		for (i=0; i<6; i++)
		{
			switch (i)
			{
				case 0:	//T-Money
					szAppID = T_MONEY_APP_AID;
					szPkgID = T_MONEY_PKG_AID;
					szAppletName = "T-Money";
					break;
				case 1:	//공인인증서 서명용
					szAppID = CERTI_SIGN_APP_AID;
					szPkgID = CERTI_SIGN_PKG_AID;
					szAppletName = "공인인증서 서명용";
					break;
				case 2:	//공인인증서 키 분배용
					szAppID = CERTI_KEY_APP_AID;
					szPkgID = CERTI_KEY_PKG_AID;
					szAppletName = "공인인증서 키 분배용";
					break;
				case 3:	//매니지 Applet
					szAppID = CERTI_MANG_APP_AID;
					szPkgID = CERTI_MANG_PKG_AID;
					szAppletName = "매니지 Applet";
					break;
				case 4:	//T Town
					szAppID = TTOWN_APP_AID;
					szPkgID = TTOWN_PKG_AID;
					szAppletName = "T Town";
					break;
				case 5:	//MYbi
					if (m_cbMType.GetCurSel() == 0) //Real
					{
						szAppID = MYBI_APP_REAL;
	    			    szPkgID = MYBI_PKG_REAL;
					}
					else							//Test
					{
						szAppID = MYBI_APP_TEST;
						szPkgID = MYBI_PKG_TEST;
					}
					szAppletName = "MYbi";
					break;
				case 6:	//T Town
					szAppID = E_HSM_APP_AID;
					szPkgID = E_HSM_PKG_AID;
					szAppletName = "보안토큰 Applet";
					break;

			}

			MsgDisplay("====================================");
			MsgDisplay("==== " + szAppletName + " =====");
			MsgDisplay("====================================");

			nLen1 = szAppID.GetLength()/2;
			StrToBCD0( (LPSTR&)szAppID , nLen1 , szAppAID ) ;

			nLen2 = szPkgID.GetLength()/2;	
			StrToBCD0( (LPSTR&)szPkgID , nLen2 , szPkgAID ) ;
			
			//Auth and Delete
			Auth_Delete( szAppAID, nLen1, szPkgAID , nLen2);
		}
		//작업 완료 후 전체 삭제 체크 초기화
		//m_blAllDelete = 0;
		//UpdateData(FALSE);
	}
	else					//개별 삭제
	{
		//if (m_t == 0 )			//T-Money
		if (IsDlgButtonChecked(IDC_RADIO_TMONEY) == BST_CHECKED)
		{
			szAppID = T_MONEY_APP_AID;		
			szPkgID = T_MONEY_PKG_AID;
		}
		//else if (m_c == 0 )		//공인인증서 서명용
		else if (IsDlgButtonChecked(IDC_RADIO_CERTI) == BST_CHECKED)
		{
			szAppID = CERTI_SIGN_APP_AID;		
			szPkgID = CERTI_SIGN_PKG_AID;
		}
		//else if (m_c2 == 0 )	//공인인증서 키 분배용
		else if (IsDlgButtonChecked(IDC_RADIO_CERTI2) == BST_CHECKED)
		{
			szAppID = CERTI_KEY_APP_AID;		
			szPkgID = CERTI_KEY_PKG_AID;
		}
		//else if (m_m == 0 )		//매니지 Applet
		else if (IsDlgButtonChecked(IDC_RADIO_MANAGE) == BST_CHECKED)
		{
			szAppID = CERTI_MANG_APP_AID;		
			szPkgID = CERTI_MANG_PKG_AID;
		}
		//else if (m_tt == 0 )	//T Town
		else if (IsDlgButtonChecked(IDC_RADIO_TTOWN) == BST_CHECKED)
		{
			szAppID = TTOWN_APP_AID;		
			szPkgID = TTOWN_PKG_AID;
		}
		// 설명: 보안토큰  
		else if (IsDlgButtonChecked(IDC_RADIO_HSM) == BST_CHECKED)
		{
			szAppID = E_HSM_APP_AID;		
			szPkgID = E_HSM_PKG_AID;
		}
		//else if (m_mybi == 0 )	//MYbi
		else if (IsDlgButtonChecked(IDC_RADIO_MYBI) == BST_CHECKED)
		{
			if (m_cbMType.GetCurSel() == 0) //Real
			{
				szAppID = MYBI_APP_REAL;
				szPkgID = MYBI_PKG_REAL;
			}
			else							//TEST
			{
				szAppID = MYBI_APP_TEST;
				szPkgID = MYBI_PKG_TEST;
			}
		}
		
		memset( szAppAID , 0x00 , 20 ) ;
		nLen1 = szAppID.GetLength()/2;
		StrToBCD0( (LPSTR&)szAppID , nLen1 , szAppAID ) ;

		memset( szPkgAID , 0x00 , 20 ) ;
		nLen2 = szPkgID.GetLength()/2;
		StrToBCD0( (LPSTR&)szPkgID , nLen2 , szPkgAID ) ;

		//Auth and Delete
		Auth_Delete( szAppAID, nLen1, szPkgAID , nLen2);
	}


	MsgDisplay("====================================");
	MsgDisplay("==== Applet Delete 작업 완료 =====");
	MsgDisplay("====================================");
	FindApplet();
}

void CAnyLoaderDlg::MsgDisplay(CString szData)
{

	#if defined( _WINDOWS )
	MSG msg;
	while ( PeekMessage( &msg, NULL, 0, 0, PM_REMOVE ) ) {
		TranslateMessage( &msg );
		DispatchMessage( &msg );
	}
	#endif
	
	szData.MakeUpper();
	m_lsListCommand.AddString(szData);
	m_lsListCommand.SendMessage(WM_VSCROLL, SB_BOTTOM, NULL); 
}

int CAnyLoaderDlg::FindApplet()
{
	CString szAppletAID;
	BYTE    byAppletAID[60];

	MsgDisplayAndWriteLog("========================", 0, byAppletAID);
	MsgDisplayAndWriteLog("===== Find Applet =====", 0, byAppletAID);
	MsgDisplayAndWriteLog("========================", 0, byAppletAID);

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);
	
	//T-Money 
	szAppletAID = T_MONEY_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 7 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, 7))
	{
		GetDlgItem(IDC_RADIO_TMONEY)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_TMONEY)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//CERTI
	szAppletAID = CERTI_SIGN_APP_AID ;
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 7 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, 7))
	{
		GetDlgItem(IDC_RADIO_CERTI)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_CERTI)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//CERTI 공인 인증서 키 분배용
	szAppletAID = CERTI_KEY_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 7 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, 7))
	{
		GetDlgItem(IDC_RADIO_CERTI2)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_CERTI2)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//Manager
	szAppletAID = CERTI_MANG_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 7 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, 7))
	{
		GetDlgItem(IDC_RADIO_MANAGE)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_MANAGE)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//TTOWN
	szAppletAID = TTOWN_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , szAppletAID.GetLength()/2 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, szAppletAID.GetLength()/2))
	{
		GetDlgItem(IDC_RADIO_TTOWN)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_TTOWN)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//HSM
	szAppletAID = E_HSM_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , szAppletAID.GetLength()/2 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, szAppletAID.GetLength()/2))
	{
		GetDlgItem(IDC_RADIO_HSM)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_HSM)->EnableWindow(FALSE)  ;
	}

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//MYBI
	if (m_cbMType.GetCurSel() == 0)
		szAppletAID = MYBI_APP_REAL; 
	else
		szAppletAID = MYBI_APP_TEST;  
	
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , szAppletAID.GetLength()/2 , byAppletAID ) ;
	
	if ( 1 == SelectFile(byAppletAID, szAppletAID.GetLength()/2))
	{
		GetDlgItem(IDC_RADIO_MYBI)->EnableWindow(TRUE)  ;
	}
	else
	{
		GetDlgItem(IDC_RADIO_MYBI)->EnableWindow(FALSE)  ;
	}

	MsgDisplay("============================");
	MsgDisplayAndWriteLog("===== Applet 조회 완료 ====", 0, byAppletAID);
	MsgDisplay("============================");

	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	return 1;
}

void CAnyLoaderDlg::OnRadioTmoney() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioCerti() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioManage() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioCerti2() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioTtown() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioMybi() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(1);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(0);
}

void CAnyLoaderDlg::OnRadioHsm() 
{
	// TODO: Add your control notification handler code here
	((CButton*)GetDlgItem(IDC_RADIO_TMONEY))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_TTOWN))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MANAGE))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CERTI2))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MYBI))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HSM))->SetCheck(1);	
}


int CAnyLoaderDlg::CardListConnect()
{
	// TODO: Add extra initialization here
	int nCount =0, nPos;

	nPos = m_cbReaderName.GetCurSel();
	m_cbReaderName.ResetContent();
	nCount = SCManager.m_FillReaderComboBox(&m_cbReaderName);
	if (SCManager.m_csResult == "OK" )
	{
		if (nPos == 0xffffffff) 
			m_cbReaderName.SetCurSel(0);
		else
			m_cbReaderName.SetCurSel(nPos);

		OnSelectReader();
	}
	else
	{
		SCManager.ErrorMsg("장치가 연결되지 않았습니다..");
	}
	return 1;
}

int CAnyLoaderDlg::procLoadInstallRegister()
{
	// Load and Install
	BYTE Kenc[20] , Kmac[20] ;
	BYTE Dest[128] , szTemp[10] ;

	int nRet = 0 ;
	int nTotalSize = 0 ;

	CString szAppletAID, szString;
	BYTE    byAppletAID[30];

	//Card Manager Select
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, 30);
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;	
	SelectFile(byAppletAID, 8);

	//초기화
	memset( Kenc , 0x00 , 20 ) ;
	memset( Kmac , 0x00 , 20 ) ;
	memset( Dest , 0x00 , 128 ) ;

	StrToBCD0( (LPSTR&)m_szCMKenc , 16 , Kenc ) ;
	StrToBCD0( (LPSTR&)m_szCMKmac , 16 , Kmac ) ;

    m_Prog.SetRange(0, 13);
    m_Prog.SetStep(1);
    Sleep(50);

	MsgDisplay("Init Update");
	SCManager.wrt_logfile("Init Update", 0, Kenc);
	nRet = InitUpdateAandExternalAuth(Kenc,Kmac,Dest) ;
	if ( nRet < 1 )
	{
		MessageBox( "Init Update Error" ) ;
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);

	BYTE szAID[20] ;
	BYTE szCardData[152] ;
	int nLen = 0 , nNewLen = 0 , nMaxLen = 0x80 , nRLen = 0;

    //--------------------------------------------------------------------
    // Install For Load
    //--------------------------------------------------------------------
	MsgDisplay("Install For Load");
	SCManager.wrt_logfile("Install For Load", 0, Kenc);

	memset( szAID , 0x00 , 20 ) ;
	nLen = pComponent1.szData[12] + 1;
	memcpy( &szAID[0] , &pComponent1.szData[12] , nLen ) ;

	//0003000000000000
	if ((szAID[0] == 0x08) && (szAID[1] == 0xD4) && (szAID[2] == 0x10) &&
        (szAID[3] == 0x65) && (szAID[4] == 0x09) && (szAID[5] == 0x90))
	{
		szString = "08A000000003000000000000";	
		szString.MakeUpper();
		memset( szCardData , 0x00 , sizeof(szCardData) ) ;
		StrToBCD0( (LPSTR&)szString , 12 , szCardData ) ;
		memcpy( &szAID[nLen] , &szCardData[0] , 12 ) ;   

		nRet = InstallForLoad( szAID , nLen + 4 + 8) ;	// 61 xx
	}
	else
	{
		nRet = InstallForLoad( szAID , nLen + 4) ;	// 61 xx
	}

	if ( nRet < 1 )
	{
		MessageBox("Install For Load Error");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	
    //----------------- Load
	memset( szCardData , 0x00 , 152 ) ;
	nTotalSize = pComponent1.nLen + pComponent2.nLen + pComponent3.nLen ; 
	nTotalSize += pComponent4.nLen + pComponent5.nLen + pComponent6.nLen ; 
	nTotalSize += pComponent7.nLen + pComponent8.nLen + pComponent9.nLen ; 
	nTotalSize += pComponent10.nLen ; 
	//nTotalSize += pComponent11.nLen ; 
	
	memset( szTemp , 0x00 , 10 ) ;
	memcpy( szTemp , (unsigned char*)&nTotalSize , 2 ) ;
	memset( szCardData , 0x00 , 152 ) ;
	szCardData[0] = 0xc4 ;	// tag
	szCardData[1] = 0x82 ;	// applet size > 0xff
	szCardData[2] = szTemp[1] ;
	szCardData[3] = szTemp[0] ;

	//--------------------------------------------------------------------
	// Header
	//--------------------------------------------------------------------
	MsgDisplay("Header");
	SCManager.wrt_logfile("Header", 0, Kenc);
	memcpy( &szCardData[4] , &pComponent1.szData[0] , pComponent1.nLen ) ;
	nRet = Load( szCardData , 0x00 , 0, pComponent1.nLen+4 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Header Error");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Directory
	//--------------------------------------------------------------------
	MsgDisplay("Directory");
	SCManager.wrt_logfile("Directory", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent2 , nRet , 0 ) ;
	if ( nRet < 0 )
	{
		MessageBox("Load Error:Component_Directory");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Import
	//--------------------------------------------------------------------
	MsgDisplay("Import");
	SCManager.wrt_logfile("Import", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent3 , nRet , 0 ) ;
	if ( nRet < 0 )
	{
		MessageBox("Load Error:Component_Import");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Applet
	//--------------------------------------------------------------------
	MsgDisplay("Applet");
	SCManager.wrt_logfile("Applet", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent4 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_Applet");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Class
	//--------------------------------------------------------------------
	MsgDisplay("Class");
	SCManager.wrt_logfile("Class", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent5 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_Class");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Method
	//--------------------------------------------------------------------
	MsgDisplay("Method");
	SCManager.wrt_logfile("Method", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent6 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_Method");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// StaticField
	//--------------------------------------------------------------------
	MsgDisplay("StaticField");
	SCManager.wrt_logfile("StaticField", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent7 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_StaticField");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// Export
	//--------------------------------------------------------------------
	MsgDisplay("Export");
	SCManager.wrt_logfile("Export", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent8 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_Export");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// ConstantPool
	//--------------------------------------------------------------------
	MsgDisplay("ConstantPool");
	SCManager.wrt_logfile("ConstantPool", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent9 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_ContantPool");
		m_Prog.SetPos(0);
		return 0;
	}
	m_Prog.StepIt(); Sleep(50);
	//--------------------------------------------------------------------
	// RefLocation
	//--------------------------------------------------------------------
	MsgDisplay("RefLocation");
	SCManager.wrt_logfile("RefLocation", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent10 , nRet , 0 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_RefLocation");
		m_Prog.SetPos(0);
		return 0;
	}
    m_Prog.StepIt(); Sleep(50);

	//--------------------------------------------------------------------
	// Descriptor
	//--------------------------------------------------------------------
	
	MsgDisplay("Descriptor");
	SCManager.wrt_logfile("Descriptor", 0, Kenc);
	nRet = OnLoadMultipleLine( pComponent11 , nRet , 1 ) ;
	if ( nRet < 1 )
	{
		MessageBox("Load Error:Component_RefLocation");
		return 0;
	}

	//--------------------------------------------------------------------
	// Register
	//--------------------------------------------------------------------
	MsgDisplay("Register");
	SCManager.wrt_logfile("Register", 0, Kenc);
	memset( szCardData , 0x00 , 152 ) ;
	int nPos = 0 ;
	nLen = pComponent1.szData[12] + 1 ;
	nRLen = nLen - 1;
	memcpy( szCardData , &pComponent1.szData[12] , nLen ) ; // Package AID
	nPos += nLen ;

	// Appelt aid
	nLen = pComponent4.szData[4] + 1 ;
	memcpy( &szCardData[nPos] , &pComponent4.szData[4] , nLen ) ; // Package AID
	nPos += nLen ;
	nLen = pComponent4.szData[4] + 1 ;
	memcpy( &szCardData[nPos] , &pComponent4.szData[4] , nLen ) ; // Package AID
	nPos += nLen ;

	
	CString  szAIDTemp,s;
	BYTE byAIDTemp[30];

	s ="";
	for (int i=0;i<nRLen;i++)
	{
		szAIDTemp.Format("%0.2x",szCardData[i+1]);
		s = s + szAIDTemp;
	}
	
	s.MakeUpper();

	//Applet별 파라미터 등록
	if (s == CERTI_SIGN_PKG_AID) //공인인증서 서명용
	{                   
     	//01 00 0B C9 09 05 01 02 03 04 05 06 07 08 00 -공인인증서	
		//01 00 0B C9 09 2F 00 00 00 00
		//szAIDTemp = "01000BC9095F000000000000000000";  //비밀번호 오류횟수 95회
		szAIDTemp = "01000BC90905000000000000000000";  //비밀번호 오류횟수 05회  
		memset(byAIDTemp, 0x00, sizeof(byAIDTemp));
		StrToBCD0( (LPSTR&)szAIDTemp , szAIDTemp.GetLength()/2 , byAIDTemp ) ;
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if (s == CERTI_KEY_PKG_AID) //공인인증서 키 분배용 배포
	{
     	//01 00 0B C9 09 05 01 02 03 04 05 06 07 08 00 -공인인증서
		//szAIDTemp = "01000BC9095F000000000000000000";    //비밀번호 오류횟수 95회
		szAIDTemp = "01000BC90905000000000000000000";    //비밀번호 오류횟수 05회
		memset(byAIDTemp, 0x00, sizeof(byAIDTemp));
		StrToBCD0( (LPSTR&)szAIDTemp , szAIDTemp.GetLength()/2 , byAIDTemp ) ;
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if (s == E_HSM_PKG_AID) //보안토큰 Applet
	{
		//08D41065099000500107D410650990005007D4106509900050010002C90000
		szAIDTemp = "010002C90000";
		//szAIDTemp = "010005C90304050500";    //비밀번호 오류횟수 05회
		memset(byAIDTemp, 0x00, sizeof(byAIDTemp));
		StrToBCD0( (LPSTR&)szAIDTemp , szAIDTemp.GetLength()/2 , byAIDTemp ) ;
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
    else if (s == T_MONEY_PKG_AID) //T-Money
	{
	    //01 04 06 C9 04 00 00 14 14 00 - TMoney
		szAIDTemp = "010406C9040000141400";  //9
		memset(byAIDTemp, 0x00,  sizeof(byAIDTemp));
		StrToBCD0( (LPSTR&)szAIDTemp , 15 , byAIDTemp ) ;
		memcpy(&szCardData[nPos], &byAIDTemp[0],15);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else if ((s == MYBI_PKG_TEST) || (s == MYBI_PKG_REAL))//Mybi
	{
	    //01 00 06 C9 04 03 03 14 34 00 - MYBi
		szAIDTemp = "010006C9040303143400";  //9
		memset(byAIDTemp, 0x00,  sizeof(byAIDTemp));
		StrToBCD0( (LPSTR&)szAIDTemp , szAIDTemp.GetLength()/2 , byAIDTemp ) ;
		memcpy(&szCardData[nPos], &byAIDTemp[0],szAIDTemp.GetLength()/2);
		nPos = nPos + szAIDTemp.GetLength()/2;
	}
	else
	{
		//D4106509900030  - 매니지 Applet
		szCardData[nPos] = 0x01 ;
		nPos += 1 ;
		szCardData[nPos] = 0x00 ;
		nPos += 1 ;
		szCardData[nPos] = 0x02 ;
		nPos += 1 ;
		szCardData[nPos] = 0xc9 ;
		nPos += 1 ;
		szCardData[nPos] = 0x00 ;
		nPos += 1 ;
		szCardData[nPos] = 0x00 ;
		nPos += 1 ;
	}

	//01 04 06 C9 04 00 00 14 14 00 00 - TMoney
	nRet = Register( szCardData , nPos ) ;
	if ( nRet < 1 )
	{
		MessageBox("Register Failed");
		m_Prog.SetPos(0);
		return 0;
	}	
	m_Prog.StepIt(); Sleep(50);
	//MessageBox( "Success Load and Install , Register" ) ;

	//Applet별 파라미터 등록
	if ((s == CERTI_SIGN_PKG_AID)   || //*공인인증서 서명용
		(s == CERTI_KEY_PKG_AID))      //*공인인증서 키 분배용 배포
	{ 
		//Register 다음 1
		szString = "80F28000024F00";	
		szString.MakeUpper();
		memset( szCardData , 0x00 , sizeof(szCardData) ) ;
		MsgDisplayAndWriteLog("Register 다음 단계 1", 0, szCardData);
		StrToBCD0( (LPSTR&)szString , 7 , szCardData ) ;
		nRet = SendCommand(szCardData, 7) ;
		if ( nRet < 1 )
		{
			MessageBox("다음 단계 1 Failed");
			return 0;
		}	

		//Register 다음 2
		szString = "80F24000024F00";	
		szString.MakeUpper();
		memset( szCardData , 0x00 , sizeof(szCardData) ) ;
		MsgDisplayAndWriteLog("Register 다음 단계 2", 0, szCardData);
		StrToBCD0( (LPSTR&)szString , 7 , szCardData ) ;
		nRet = SendCommand(szCardData, 7) ;
		if ( nRet < 1 )
		{
			MessageBox("다음 단계 2 Failed");
			return 0;
		}	

		//Register 다음 3
		szString = "80F21000024F00";	
		szString.MakeUpper();
		memset( szCardData , 0x00 , sizeof(szCardData) ) ;
		MsgDisplayAndWriteLog("Register 다음 단계 3", 0, szCardData);
		StrToBCD0( (LPSTR&)szString , 7 , szCardData ) ;
		nRet = SendCommand(szCardData, 7) ;
		if ( nRet < 1 )
		{
			MessageBox("다음 단계 3 Failed");
			return 0;
		}	
	}

	//Manage Applet의 경우 별도의 초기 데이터 입력
//	if ((s == CERTI_MANG_PKG_AID) && (m_blCheckLoad == 1))
	if ((s == CERTI_MANG_PKG_AID) && 
		((((CButton*)GetDlgItem(IDC_CHECK_INIT2))->GetCheck()) == 1))
	{
		//======================================================	
		//발급 일자 지정
		CString sFilecontent;
		CTime curTime= CTime::GetCurrentTime();

		sFilecontent.Format("%04d%02d%02d%02d%02d",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay(),curTime.GetHour(),curTime.GetMinute());

		GetDlgItem(IDC_ISSUE_DATE)->SetWindowText(sFilecontent);
		ReadConfigValue();
	}
	return 1;
}

void CAnyLoaderDlg::OnLoadDevice() 
{
	// TODO: Add your control notification handler code here
	CardListConnect();
	
	// Load할 Cap 화일 정보 Read후 설정
	g_CapFileCount = 0;

	read_CapFileInfo();
		
	CString szTemp;
	szTemp.Format(" 로드된 File 갯수 :  %d 개", g_CapFileCount);
	GetDlgItem(IDC_FILE_COUNT)->SetWindowText(szTemp);

	GetDlgItem(IDC_FILE_PATH_1)->SetWindowText(g_Path1);
	GetDlgItem(IDC_FILE_PATH_2)->SetWindowText(g_Path2);
	GetDlgItem(IDC_FILE_PATH_3)->SetWindowText(g_Path3);
	GetDlgItem(IDC_FILE_PATH_4)->SetWindowText(g_Path4);
	GetDlgItem(IDC_FILE_PATH_5)->SetWindowText(g_Path5);		
}

int CAnyLoaderDlg::CardInit()
{
	CString szString, szTemp, szData;
	BYTE    bySendCmd[1024];
	int     nRet = 0;
	
    m_Prog.SetRange(0, 14);
    m_Prog.SetStep(1);

	m_lsListCommand.ResetContent();
	MsgDisplayAndWriteLog("===================================", 0, bySendCmd);
	MsgDisplayAndWriteLog("== Card Init ", 0, bySendCmd);
	MsgDisplayAndWriteLog("Initialize Start", 0, bySendCmd);
	
/////////////////////////////////////////////////////////////////////


//    szString = "00A4040007D4106509900030";	            
//	szString.MakeUpper();
//	memset( bySendCmd , 0x00 , sizeof(bySendCmd) ) ;
//	MsgDisplayAndWriteLog("Initialize Step 1", 0, bySendCmd);
//	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
//	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
//	if (nRet < 1)
//	{
//		MessageBox("Initialize Step 1 Error");
//		m_Prog.SetStep(0);
//		return 0;
//	}
//
//    szString = "00200001083030303030303030";	            
//	szString.MakeUpper();
//	memset( bySendCmd , 0x00 ,  sizeof(bySendCmd) ) ;
//	MsgDisplayAndWriteLog("Initialize Step 1", 0, bySendCmd);
//	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
//	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
//	if (nRet < 1)
//	{
//		MessageBox("Initialize Step 1 Error");
//		m_Prog.SetStep(0);
//		return 0;
//	}
//
//    szString = "00DC01243401320502308204FE308203E6A0030201020204079C9681300D06092A864886F70D0101050500304A310B3009060355040613026B";	            
//	szString.MakeUpper();
//	memset( bySendCmd , 0x00 ,  sizeof(bySendCmd) ) ;
//	MsgDisplayAndWriteLog("Initialize Step 1", 0, bySendCmd);
//	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
//	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
//	if (nRet < 1)
//	{
//		MessageBox("Initialize Step 1 Error");
//		m_Prog.SetStep(0);
//		return 0;
//	}
//////////////////////////////////////////////////////////////////////

	//DB 정보로 칩구분
	m_cbChip.GetLBText(m_cbChip.GetCurSel(), m_szChip);
	szTemp = m_szChip.Mid(m_szChip.GetLength() - 2, 2);
	szData = szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("칩구분 에러");
		return 0;
	}

	//Step 1 - # transparent key 인증
	if (szData == "01" )		//MQ350
		szString = "00a4040010243150a8197090c432597cb7e3ec050d";	
	else if (szData == "02")	//AQ20
		szString = "00a404001070AB81AADB2318AE04D794A77CD4106F";
	else if (szData == "03")	//AQ20A
		szString = "00A40400101c9caed1a91619b0d38cc08461f4ccd2";
//	else if (szData == "04")	//AQ20A - 2010년 신규칩(조달 납품) - 10년 2월 9일자 버전
//		szString = "00A4040010b10a9e5caa04f10df1522e6fb5cf3a80";
	else if (szData == "04")	//AQ20A - 2010년 신규칩(조달 납품) - 10년 3월 29일자 버전
		szString = "00A40400107352decac295a236d6fbcc8daadbea81";
	            
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 1", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 21 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 21) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 1 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 2 - #BOOT Command
	m_Prog.StepIt(); Sleep(50);
	szString = "00F00000";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 2", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 4 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 4) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 1 Error");
		m_Prog.SetStep(0);
		return 0;
	}
	
	//Step 3 - #칩 메모리 설정 1
	m_Prog.StepIt(); Sleep(50);
	
	if (szData == "01")
		szString = "C0D601200102";
	else if (szData == "02")
		szString = "C0D601220102";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D601220102";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 3", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 6 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 6) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 3 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 4 - #칩 메모리 설정 2
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D601430102";
	else if (szData == "02")
		szString = "C0D601450102";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D601450102";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 4", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 4 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 5 - #칩 메모리 설정 3
	m_Prog.StepIt(); Sleep(50);
	
	if (szData == "01")
		szString = "C0D6012204036900FF";	
	else if (szData == "02")
		szString = "C0D6012404036900FF";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D6012404036900FF";
	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 5", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 5 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 6 - #칩 메모리 설정 4
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D6014504036900FF";	
	else if (szData == "02")
		szString = "C0D6014704036900FF";	
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D6014704036900FF";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 6", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 6 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	
	if ((szData =="02") || (szData =="03") || (szData =="04"))
	{
		//Step 6-1		
		if (szData =="02")
			szString = "C0D601340B0A416E7951343156323231";
		else
			szString = "C0D601340B0A416E7951343156323331";

		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-1", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-1 Error");
			m_Prog.SetStep(0);
			return 0;
		}
		//Step 6-2
		if (szData =="02")               
			szString = "C0D601340B0A416E7951343156323231";
		else
			szString = "C0D601340B0A416E7951343156323331";

		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-2", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-2 Error");
			m_Prog.SetStep(0);
			return 0;
		}
		//Step 6-3
		if (szData =="02")            
			szString = "C0D601570B0A416E7951343156323231";
		else
			szString = "C0D601570B0A416E7951343156323331";

		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-3", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-3 Error");
			m_Prog.SetStep(0);
			return 0;
		}
		//Step 6-4
		if (szData =="02")            
			szString = "C0D601570B0A416E7951343156323231";
		else
			szString = "C0D601570B0A416E7951343156323331";

		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-4", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-4 Error");
			m_Prog.SetStep(0);
			return 0;
		}
		//Step 6-5
		szString = "C0B0013501";
		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-5", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-5 Error");
			m_Prog.SetStep(0);
			return 0;
		}
		//Step 6-6
		szString = "C0B0015801";
		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 6-6", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, szString.GetLength()/2) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 6-6 Error");
			m_Prog.SetStep(0);
			return 0;
		}	
	}

	//Step 7 - #키 메모리 설정 1
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603C110" + m_szCMKenc;	
	else if (szData == "02")
		szString = "C0D603C510" + m_szCMKenc;	
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D603CD10" + m_szCMKenc;

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 7", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 21 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 21) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 7 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 8 - #키 메모리 설정 2
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603DD10" + m_szCMKmac;	
	else if (szData == "02")
		szString = "C0D603E110" + m_szCMKmac;
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D603E910" + m_szCMKmac;

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 8", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 21 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 21) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 8 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 9 - #키 메모리 설정 3
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603F910" + m_szCMKkek;	
	else if (szData == "02")
		szString = "C0D603FD10" + m_szCMKkek;
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D6040510" + m_szCMKkek;

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 9", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 21 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 21) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 9 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 10 - #key set version 1
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603BD01FF";	
	else if (szData == "02")
		szString = "C0D603C101FF";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D603C901FF";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 10", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 6 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 6) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 10 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 11 - #key set version 2
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603D901FF";	
	else if (szData == "02")
		szString = "C0D603DD01FF";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D603E501FF";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 11", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 6 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 6) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 11 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	//Step 12 - #key set version 3
	m_Prog.StepIt(); Sleep(50);

	if (szData == "01")
		szString = "C0D603F501FF";	
	else if (szData == "02")
		szString = "C0D603F901FF";
	else if ((szData == "03") || (szData == "04"))
		szString = "C0D6040101FF";

	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	MsgDisplayAndWriteLog("Initialize Step 12", 0, bySendCmd);
	StrToBCD0( (LPSTR&)szString , 6 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 6) ;
	if (nRet < 1)
	{
		MessageBox("Initialize Step 12 Error");
		m_Prog.SetStep(0);
		return 0;
	}

	// Ini File Read
	char tempbuf[1024];
	TCHAR WinPath[1024];

	szTemp ="";
	memset(WinPath, 0x00, sizeof(WinPath));
	memset(tempbuf, 0x00, sizeof(tempbuf));
	GetSystemDirectory(WinPath,1024); 
	szTemp = WinPath;

	GetPrivateProfileString("FUSE", "FUSE", "", tempbuf, 1024,szTemp + "\\Any.ini");

	szTemp = tempbuf;

	//if ((szData == "01") || (szData == "02")){

    if ((szTemp == "Y")){			//Step 13 - Protect		
		m_Prog.StepIt(); Sleep(50);
		szString = "00100000";	
		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 13", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , 4 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, 4) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 13 Error");
			m_Prog.SetStep(0);
			return 0;
		}

		//Step 14 - Fuse
		m_Prog.StepIt(); Sleep(50);
		szString = "00000000";	
		szString.MakeUpper();
		memset( bySendCmd , 0x00 , 40 ) ;
		MsgDisplayAndWriteLog("Initialize Step 14", 0, bySendCmd);
		StrToBCD0( (LPSTR&)szString , 4 , bySendCmd ) ;
		nRet = SendCommand(bySendCmd, 4) ;
		if (nRet < 1)
		{
			MessageBox("Initialize Step 14 Error");
			m_Prog.SetStep(0);
			return 0;
		}
	}
	return 1;
}

//CString sMsg, int rLen, BYTE Data[]
void CAnyLoaderDlg::MsgDisplayAndWriteLog(CString sMsg, int nCount, BYTE byData[])
{
	MsgDisplay(sMsg);
	SCManager.wrt_logfile(sMsg, nCount, byData);
}



CAnyLoaderDlg::~CAnyLoaderDlg()
{
	CoUninitialize();	 // COM관련 개체 해제     	
}

// 해당경로의 DB와의 연결
BOOL CAnyLoaderDlg::Open_DB(CString strFilePath)
{
	CString strDBPath;

	//MS ACCESS
	strDBPath = "Provider=Microsoft.Jet.OLEDB.4.0;Jet OLEDB:Database Password=0617;Data Source=" + strFilePath;

	//MySQL sqloledb
	//strDBPath ="Provider=MSDASQL.1;Persist Security Info=False;Data Source=issueCard;Initial Catalog=anycardissue;set names=utf8";

	//Oracle
	//strDBPath ="Provider=OraOLEDB.Oracle;Data Source=GSNEDB;User Id=clmusr;Password=clmusr";
	//strDBPath = "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + strFilePath;
    _bstr_t strConnect(strDBPath);
	
	try
	{	
    	m_pCON->Open(strConnect,"","", adConnectUnspecified);
	}catch(...)
	{
		IsDBOpen = FALSE;
		return FALSE;
	}

	IsDBOpen = TRUE;
	return TRUE;
}

int CAnyLoaderDlg::ConfigInitValue()
{
	//======================================================
	//Combo Value Init
	m_cbChip.ResetContent();		//칩구분
	m_cbComp.ResetContent();		//제휴사 구분

	m_cbPP.ResetContent();			//발급기관코드
	m_cbBra.ResetContent();			//발급지접코드
	m_cbCardType.ResetContent();	//카드종류
	m_cbServiceType.ResetContent();	//서비스종류
	m_cbIssueAuth.ResetContent();	//발급인증자

	//======================================================
	//Text Value Init
	GetDlgItem(IDC_ISSUE_DATE)->SetWindowText("");
	GetDlgItem(IDC_CSN)->SetWindowText("");

	_variant_t fldItem01, fldItem02;	
	CString strData;
	CString strGubun;

	//======================================================	
	//발급 일자 지정
	CString sFilecontent;
	CTime curTime= CTime::GetCurrentTime();

	sFilecontent.Format("%04d%02d%02d%02d%02d",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay(),curTime.GetHour(),curTime.GetMinute());
	GetDlgItem(IDC_ISSUE_DATE)->SetWindowText(sFilecontent);

	//======================================================
	//발급일련번호 코드 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from card_issue_info order by certserialno desc";
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	CString strTemp, strDATA;
	int intTemp;

	if(m_pRS->adoEOF)		
	{
		GetDlgItemText( IDC_CSN, strDATA );
		if (strDATA.GetLength() < 7)
		{
			GetDlgItem(IDC_CSN)->SetWindowText("10000001");
		}
		else
		{
			strTemp = strDATA.Mid(1,7);

			intTemp = atoi(strTemp);
			intTemp = intTemp + 1;

			strTemp.Format("%0.7d",intTemp);
			strDATA = "1" + strTemp;
			GetDlgItem(IDC_CSN)->SetWindowText(strDATA);
		}
	}		
	else
	{
		fldItem01 = m_pRS->Fields->GetItem("certserialno")->GetValue();
		strGubun    = Convert_Variant_To_String(fldItem01);
	
		strTemp = strGubun.Mid(1,7);

		intTemp = atoi(strTemp);
		intTemp = intTemp + 1;

		strTemp.Format("%0.7d",intTemp);
		strDATA = "1" + strTemp;
		GetDlgItem(IDC_CSN)->SetWindowText(strDATA);
	}
	m_pRS->Close();	

	//======================================================
	//칩구분 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from chip_gubun";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbChip.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbChip.SetCurSel(1);
	m_pRS->Close();	


	//======================================================
	//제휴사 코드 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from company_gubun order by data";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbComp.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbComp.SetCurSel(0);
	m_pRS->Close();

	//======================================================
	//발급기관 코드 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from pp_gubun";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbPP.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbPP.SetCurSel(0);
	m_pRS->Close();	

	//======================================================
	//발급지점 코드 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from bra_gubun";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbBra.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbBra.SetCurSel(0);
	m_pRS->Close();

	//======================================================
	//카드종류 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from typecard_gubun";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbCardType.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbCardType.SetCurSel(0);
	m_pRS->Close();

	//======================================================
	//서비스 종류 코드 데이터 설정
	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = "select * from typesvc_gubun";
	
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return 0;
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
        fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		m_cbServiceType.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	m_cbServiceType.SetCurSel(0);
	m_pRS->Close();

	//======================================================
	//발급인증자
	m_cbIssueAuth.AddString("발급인증자                                   0000");
	m_cbIssueAuth.SetCurSel(0);
	return 1;
}

CString CAnyLoaderDlg::Convert_Variant_To_String(_variant_t &varString)
{
    if (varString.vt == VT_BSTR)
    {
        _bstr_t bstrString = (_bstr_t)varString;
        return  (LPTSTR)bstrString;
    }
    return "";
}

int CAnyLoaderDlg::ReadConfigValue()
{
	_variant_t fldItem01, fldItem02;	
	CString strData;
	CString strGubun;
	CString szData;
	CString szTemp;
	
	//======================================================
	//칩구분 데이터 Read
	m_cbChip.GetLBText(m_cbChip.GetCurSel(), m_szChip);
	szTemp = m_szChip.Mid(m_szChip.GetLength() - 2, 2);
	szData = szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("칩구분 에러");
		return 0;
	}

	//======================================================
	//제휴사 코드 데이터 설정
	m_cbComp.GetLBText(m_cbComp.GetCurSel(), m_szComp);
	szTemp = m_szComp.Mid(m_szComp.GetLength() - 4, 4);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("제휴사 에러");
		return 0;
	}

	//======================================================	
	//발급 년(Year) 지정
	GetDlgItemText( IDC_ISSUE_DATE, szTemp );
	szData = szData + szTemp.Mid(2,2);
	if (1 > szData.GetLength())
	{
		MessageBox("발급일자 에러");
		return 0;
	}

	//======================================================
	//발급일련번호 코드 데이터 설정
	GetDlgItemText( IDC_CSN, szTemp );
	if (8 != szTemp.GetLength())
	{
		MessageBox("발급일련번호 길이 에러");
		return 0;
	}
	szData = szData + szTemp;

	//======================================================
	//발급기관 코드 데이터 설정
	m_cbPP.GetLBText(m_cbPP.GetCurSel(), m_szPP);
	szTemp = m_szPP.Mid(m_szPP.GetLength() - 6, 6);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("발급기관 에러");
		return 0;
	}

	//======================================================
	//발급지점 코드 데이터 설정
	m_cbBra.GetLBText(m_cbBra.GetCurSel(), m_szBra);
	szTemp = m_szBra.Mid(m_szBra.GetLength() - 4, 4);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("발급지점 에러");
		return 0;
	}

	//======================================================	
	//발급 일자 지정
	GetDlgItemText( IDC_ISSUE_DATE, szTemp );
	szData = szData + szTemp.Mid(0,8);

	//======================================================
	//카드종류 데이터 설정
	m_cbCardType.GetLBText(m_cbCardType.GetCurSel(), m_szCardType);
	szTemp = m_szCardType.Mid(m_szCardType.GetLength() - 4, 4);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("카드종류 에러");
		return 0;
	}

	//======================================================
	//서비스 종류 코드 데이터 설정
	m_cbServiceType.GetLBText(m_cbServiceType.GetCurSel(), m_szServiceType);
	szTemp = m_szServiceType.Mid(m_szServiceType.GetLength() - 4, 4);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("서비스 에러");
		return 0;
	}

	//======================================================
	//발급인증자
	m_cbIssueAuth.GetLBText(m_cbIssueAuth.GetCurSel(), m_szIssueAuth);
	szTemp = m_szIssueAuth.Mid(m_szIssueAuth.GetLength() - 4, 4);
	szData = szData + szTemp;
	if (1 > szData.GetLength())
	{
		MessageBox("발급인증자 에러");
		return 0;
	}

	if (1 != InsertCardData(szData))
		return 0;

	CString strQuery;

	GetDlgItemText( IDC_ISSUE_DATE, szTemp );
	strQuery.Format("Insert into Card_Issue_Info (ChipGubun, CompanyGubun, IssueYear, CertSerialNo, PPCode, BraCode, IssueDate, TypeCard,TypeSvc,Signpp) values ('%s','%s','%s','%s','%s','%s','%s','%s','%s','%s')",
							  szData.Mid(0,2) //구분
							, szData.Mid(2,4) //제휴사
							, szData.Mid(6,2) //발급년
							, szData.Mid(8,8) //CSN
							, szData.Mid(16,6) //PP
							, szData.Mid(22,4) //BRA
							, szTemp //DATE
							, szData.Mid(34,4) //TYPE
							, szData.Mid(38,4) //SVC
							, szData.Mid(42,4)); //인증

	m_pCOM->ActiveConnection = m_pCON;
	m_pCOM->CommandText = (LPTSTR)(_bstr_t) strQuery;

	try
	{
	    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

		//일련번호 자동증가
		int intTemp;
		CString strDATA;

		GetDlgItemText( IDC_CSN, szTemp );
		szTemp = szTemp.Mid(1,7);
		intTemp = atoi(szTemp);
		intTemp = intTemp + 1;

		szTemp.Format("%0.7d",intTemp);

		strDATA = "1" + szTemp;
		GetDlgItem(IDC_CSN)->SetWindowText(strDATA);
	}
	catch(...)
	{	
		AfxMessageBox("삽입이 정상적으로 되지 않았습니다.!!");
		return 1;
	}

	if ((((CButton*)GetDlgItem(IDC_CHECK_INIT2))->GetCheck()) != 1)
		FindApplet();

	return 1;
}

int CAnyLoaderDlg::InsertCardData(CString szData)
{
	CString szString;
	BYTE    bySendCmd[100];	//전송용 임시 버퍼
	int     nRet = 0;

	//Manage Applet Issuer Key
	BYTE	pbData[16]    = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};

	MsgDisplayAndWriteLog("===================================", 0, bySendCmd);

	//Step 1
	MsgDisplayAndWriteLog("== Select Applet ", 0, bySendCmd);
	szString = "00A4040007D4106511935450";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 12 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 12) ;
	if (nRet < 1)
	{
		MessageBox("Select Applet Error");
		return 0;
	}

	//Step 2
	/*
	MsgDisplayAndWriteLog("== Verify PIN ", 0, bySendCmd);
	szString = "00200081083030303030303030";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 13 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 13) ;
	if (nRet < 1)
	{
		MessageBox("Verify PIN Error");
		return 0;
	}
	*/
	//OnLoadKeyset2();

	//Manage Applet Issure Key 인증
	Man_Authentication(pbData);

	//Step 3-00CA001108
	/*
	MsgDisplayAndWriteLog("== PutData CSN", 0, bySendCmd);
	szString = "00DC01243470322008080800000000000000000000000000000000000000000000000000000000000000000000000000003131313131313131";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 100 ) ;
	StrToBCD0( (LPSTR&)szString , 57 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 57) ;
	if (nRet < 1)
	{
		MessageBox("PutData CSN Error");
		return 0;
	}
	*/

	//Step 3-00CA001108
	MsgDisplayAndWriteLog("== PutData CSN", 0, bySendCmd);
	szString = "00DA001108" + szData.Mid(0,16);	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 13 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 13) ;
	if (nRet < 1)
	{
		MessageBox("PutData CSN Error");
		return 0;
	}

	//Step 4
	MsgDisplayAndWriteLog("== PutData Life Cycle", 0, bySendCmd);
	szString = "00DA00220111";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 6 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 6) ;
	if (nRet < 1)
	{
		MessageBox("PutData Life Cycle Error");
		return 0;
	}
	

	//Step 5-00B0810011
	MsgDisplayAndWriteLog("== Update Info File", 0, bySendCmd);
	szString = "00D6810011" + szData.Mid(16,30) + "0000";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 22 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 22) ;
	if (nRet < 1)
	{
		MessageBox("== Update Info File error");
		return 0;
	}

	return 1;
}

int CAnyLoaderDlg::ReadCardData()
{
	CString szString, szResult;

	BYTE    bySendCmd[40];	//전송용 임시 버퍼
	int     nRet = 0, i;

	//Manage Applet Issuer Key
	BYTE	pbData[16]    = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};

	m_lsListCommand.ResetContent();
	MsgDisplayAndWriteLog("===================================", 0, bySendCmd);

	//Step 1
	MsgDisplayAndWriteLog("== Select Applet ", 0, bySendCmd);
	szString = "00A4040007D4106511935450";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;
	StrToBCD0( (LPSTR&)szString , 12 , bySendCmd ) ;
	nRet = SendCommand(bySendCmd, 12) ;
	if (nRet < 1)
	{
		MessageBox("Select Applet Error");
		return 0;
	}

	//Manage Applet Issure Key 인증
	Man_Authentication(pbData);

    //Step 3-00CA001108
	MsgDisplayAndWriteLog("== UpdateData CSN", 0, bySendCmd);
	szString = "00DA0011080200010710000030";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;

	StrToBCD0( (LPSTR&)szString , szString.GetLength()/2 , bySendCmd ) ;
	szString = SendReceCommand(bySendCmd, szString.GetLength()/2) ;
	if (nRet < 1)
	{
		MessageBox("== GetData CSN Error");
		return 0;
	}

	//Step 3-00CA001108
	MsgDisplayAndWriteLog("== ReadData CSN", 0, bySendCmd);
	szString = "00CA001108";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;

	StrToBCD0( (LPSTR&)szString , 5 , bySendCmd ) ;
	szString = SendReceCommand(bySendCmd, 5) ;
	if (nRet < 1)
	{
		MessageBox("== GetData CSN Error");
		return 0;
	}
	
	MsgDisplay("");

	CString s;
	//02 00010710000033
	szResult = FindDbData(0, szString.Mid(0,2));
	if (szResult.GetLength() < 1)
	{
		MsgDisplay("칩구분             : " + szResult);
		for (i=0 ; i<m_cbChip.GetCount(); i++)
		{
			m_cbChip.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbChip.SetCurSel(i);
				break;
			}
		}
	}
	
	//02 0001 0710000033
	szResult = FindDbData(1, szString.Mid(2,4));
	MsgDisplay("제휴사코드       : " + szResult);
	for (i=0 ; i<m_cbComp.GetCount(); i++)
	{
		m_cbComp.GetLBText(i, s);
		if (szResult == s) 
		{	
			m_cbComp.SetCurSel(i);
			break;
		}
	}

	//02 0001 07 10000033
	//szResult = FindDbData(0, szString.Mid(2,4));
	MsgDisplay("발급년             : " + szString.Mid(6,2));

	MsgDisplay("Chip Serial Number : " + szString.Mid(8,8));

	//MsgDisplay("== ReadData CSN Result : " + szString);

	//Step 4-00B0810011
	MsgDisplayAndWriteLog("== Read Info File", 0, bySendCmd);
	szString = "00B0810011";	
	szString.MakeUpper();
	memset( bySendCmd , 0x00 , 40 ) ;

	StrToBCD0( (LPSTR&)szString , 5 , bySendCmd ) ;
	szString = SendReceCommand(bySendCmd, 5) ;
	if (nRet < 1)
	{
		MessageBox("== Read Info File error");
		return 0;
	}
	
	MsgDisplay("");
	szResult = FindDbData(2, szString.Mid(0,6));
	if (szResult.GetLength() < 1)
	{
		MsgDisplay("발급기관코드 : " + szResult);
		for (i=0 ; i<m_cbPP.GetCount(); i++)
		{
			m_cbPP.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbPP.SetCurSel(i);
				break;
			}
		}
	}

	if (szString.GetLength() > 0 )
		szResult = FindDbData(3, szString.Mid(6,4));
	if (szResult.GetLength() < 1)
	{
		MsgDisplay("발급지점코드 : " + szResult);
		for (i=0 ; i<m_cbBra.GetCount(); i++)
		{
			m_cbBra.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbBra.SetCurSel(i);
				break;
			}
		}
	}

	if (szString.GetLength() > 0 )
		MsgDisplay("발급일 : " + szString.Mid(10,8));

	if (szString.GetLength() > 0 )
		szResult = FindDbData(4, szString.Mid(18,4));
	if (szResult.GetLength() < 1)
	{
		MsgDisplay("카드종류 : " + szResult);
		for (i=0 ; i<m_cbCardType.GetCount(); i++)
		{
			m_cbCardType.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbCardType.SetCurSel(i);
				break;
			}
		}
	}

	if (szString.GetLength() > 0 )
		szResult = FindDbData(5, szString.Mid(22,4));
	if (szResult.GetLength() < 1)
	{	
		MsgDisplay("서비스종류 : " + szResult);
		for (i=0 ; i<m_cbServiceType.GetCount(); i++)
		{
			m_cbServiceType.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbServiceType.SetCurSel(i);
				break;
			}
		}
	}

	if (szString.GetLength() > 0 )
		szResult = FindDbData(6, szString.Mid(26,4));
	if (szResult.GetLength() < 1)
	{	
		MsgDisplay("발급인증자 : " + szResult);
		for (i=0 ; i<m_cbIssueAuth.GetCount(); i++)
		{
			m_cbIssueAuth.GetLBText(i, s);
			if (szResult == s) 
			{	
				m_cbIssueAuth.SetCurSel(i);
				break;
			}
		}
	}

	return 1;
}

void CAnyLoaderDlg::OnReadCarddata() 
{
	// TODO: Add your control notification handler code here
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	ReadCardData();
	return;
}

CString CAnyLoaderDlg::FindDbData(int nIndex, CString szInput)
{
	_variant_t fldItem01, fldItem02;	
	CString strData;
	CString strGubun;
	CString strTemp;

	m_pCOM->ActiveConnection = m_pCON;

	switch (nIndex)
	{
	case 0:	//칩구분 데이터 설정
		strTemp = "select * from chip_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 1: //제휴사 코드 데이터 설정	
		strTemp = "select * from company_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 2:	//발급기관 코드 데이터 설정
		strTemp = "select * from pp_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 3: //발급지점 코드 데이터 설정
		strTemp = "select * from bra_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 4:	//카드종류 데이터 설정
		strTemp = "select * from typecard_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 5: //서비스 종류 코드 데이터 설정
		strTemp = "select * from typesvc_gubun where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	case 6:	//발급인증자
		strTemp = "select * from signpp where data='" + szInput + "'";
		m_pCOM->CommandText = (LPTSTR)(_bstr_t)strTemp;		
		break;
	}
	
	m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		AfxMessageBox("데이타 없음!!");
		return "";
	}		

	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("GUBUN")->GetValue();
		fldItem02 = m_pRS->Fields->GetItem("DATA")->GetValue();

		strGubun    = Convert_Variant_To_String(fldItem01);
		strData     = Convert_Variant_To_String(fldItem02);

		//m_cbChip.AddString(strGubun + "                                     " + strData);
		m_pRS->MoveNext();	
	}
	//m_cbChip.SetCurSel(0);
	m_pRS->Close();	
	return strGubun + "                                     " + strData;
}


UINT CAnyLoaderDlg::Th_From_TCP_Proc(LPVOID pParam)
{
	CAnyLoaderDlg* pDlg = (CAnyLoaderDlg* )pParam;
	READER_INFO rdr_info;
	
	rdr_info.dlg = pDlg;
	pDlg->m_cbReaderName.GetLBText(pDlg->m_cbReaderName.GetCurSel(), pDlg->m_szReaderName);
	rdr_info.strReaderName = pDlg->m_szReaderName;
	
	pDlg->activeReaderConnect(rdr_info.strReaderName);
	pDlg->OnDelete();
	/*
	CWinThread* pThread = AfxBeginThread(DoThread, 
										(LPVOID)&rdr_info, 
										THREAD_PRIORITY_NORMAL, 
										0, 
										CREATE_SUSPENDED);
	pThread->ResumeThread();
	*/
	ExitThread(0);

	return 1;
}

UINT CAnyLoaderDlg::DoThread(LPVOID pParam)
{
	READER_INFO *rdr_info = (READER_INFO *)pParam;
	CAnyLoaderDlg* pDlg = rdr_info->dlg;

	//rdr_info->dlg->CardListConnect();
	//Pointers->CardListConnect();
	//pDlg->m_cbReaderName.GetLBText(pDlg->m_cbReaderName.GetCurSel(), pDlg->m_szReaderName);
	//CardListConnect
	//pDlg->CardListConnect();
	ExitThread(0);
	return 1;
}

void CAnyLoaderDlg::OnSelchangeComboReader() 
{
	// TODO: Add your control notification handler code here
	//AfxBeginThread(Th_From_TCP_Proc, this);
	return;	
}

int CAnyLoaderDlg::activeReaderConnect(CString rName)
{
	if (m_cbReaderName.GetCount() < 1 )
	{
		SCManager.ErrorMsg("장치가 연결되지 않았습니다..");
		return 0;
	}
	
	g_szReaderName = rName;
	//SCManager.m_SCardDisconnect();
	if (SCARD_S_SUCCESS != SCManager.m_SCardConnect(rName))
	{
		SCManager.ErrorMsg("발급할 카드를 단말기에 삽입 해주시기 바랍니다.");
		return 0;
	}
	return 1;
}

void CAnyLoaderDlg::OnUpdateCarddata() 
{
	// TODO: Add your control notification handler code here
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	//Card Manager
	CString szAppletAID;
	BYTE    byAppletAID[60];

	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;
	
	SelectFile(byAppletAID, 8);

	ReadConfigValue();
}

void CAnyLoaderDlg::OnForceDelete() 
{
	// TODO: Add your control notification handler code here
	if ( 1 != procAuthCheck(intAuthFlag)) return;

	GetDlgItem(IDC_RADIO_TMONEY)->EnableWindow(TRUE);
	GetDlgItem(IDC_RADIO_CERTI)->EnableWindow(TRUE)  ;
	GetDlgItem(IDC_RADIO_CERTI2)->EnableWindow(TRUE)  ;
	GetDlgItem(IDC_RADIO_MANAGE)->EnableWindow(TRUE)  ;
	GetDlgItem(IDC_RADIO_TTOWN)->EnableWindow(TRUE)  ;
	GetDlgItem(IDC_RADIO_MYBI)->EnableWindow(TRUE)  ;
	GetDlgItem(IDC_RADIO_HSM)->EnableWindow(TRUE)  ;
}

void CAnyLoaderDlg::OnCardAuth() 
{
	// TODO: Add your control notification handler code here
	//Manage Applet Select 
	CString szAppletAID;
	BYTE    byAppletAID[60];
	int     nRet;
	
	//Card Manager
	szAppletAID = CARD_MANAGER_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 8 , byAppletAID ) ;
	
	SelectFile(byAppletAID, 8);
	
	szAppletAID = CERTI_MANG_APP_AID;  
	memset(byAppletAID, 0x00, sizeof(byAppletAID));
	StrToBCD0( (LPSTR&)szAppletAID , 7 , byAppletAID ) ;
	intAuthFlag = 0;

	if ( 1 == SelectFile(byAppletAID, 7))
	{
		//szAppletAID = "00200081083030303030303030";	    // Test Key : 00000000
		szAppletAID = "00200081083832313150484730";	    // Real Key : 8211PHG0
		szAppletAID.MakeUpper();
		memset( byAppletAID , 0x00 , sizeof(byAppletAID) ) ;
		MsgDisplayAndWriteLog("인증 1 단계 진행", 0, byAppletAID);
		StrToBCD0( (LPSTR&)szAppletAID , 13 , byAppletAID ) ;
		nRet = SendCommand(byAppletAID, 13) ;
		if ( nRet < 1 )
		{
			MessageBox("PIN 인증 에러");			
			return ;
		}	
		else	//인증이 성공한 경우
		{
			MessageBox("PIN 인증 완료");
			intAuthFlag = 1;
			procMainWindowTitleChange(" 인증: Y ");
		}
	}
	else
	{
		MessageBox("Manager Select Error");
	}
}

int CAnyLoaderDlg::procAuthCheck(int nFlag)
{
	if (nFlag ==  0)
	{
		MessageBox("관리자 인증을 수행하세요");
	}

	return nFlag;
}

void CAnyLoaderDlg::procMainWindowTitleChange(CString sTitle)
{
	(AfxGetMainWnd( ))->SetWindowText(" AnyQuitos Loader ( Chip Ver # 2 ) : 키 구분: " + g_szKeyType + g_szLogType + " , " + sTitle); 
}

BOOL CAnyLoaderDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	// 기능별 단축키 설정
	if ( pMsg->message == WM_KEYDOWN )
	 {
		  if( GetKeyState( VK_CONTROL ))	//VK_CONTROL, (Alt + A)
		  {
			   if( pMsg->wParam == 'A' )
			   {
				  OnLoadDevice();			//장치 DB 초기화
				  return TRUE;
			   }
			   else if( pMsg->wParam == 'S' )
			   {
				  OnSelectReader() ;		//Card Reader 초기화
				  return TRUE;
			   }
			   else if( pMsg->wParam == 'D' )
			   {
				  OnDelete();				//Applet 삭제
				  return TRUE;
			   }
			   else if( pMsg->wParam == 'Q' )
			   {
				  OnLoadInstall();			//카드발급
				  return TRUE;
			   }
		  }
	 }
 

	return CDialog::PreTranslateMessage(pMsg);
}

void CAnyLoaderDlg::Auth_Delete(BYTE szAppAID[], int nLen1, BYTE szPkgAID[], int nLen2)
{
	int nRet = 0 ;
	BYTE Kenc[20] , Kmac[20] , Dest[128] ;

	memset( Kenc , 0x00 , 20 ) ;
	memset( Kmac , 0x00 , 20 ) ;
	memset( Dest , 0x00 , 128 ) ;
	StrToBCD0( (LPSTR&)m_szCMKenc , 16 , Kenc ) ;
	StrToBCD0( (LPSTR&)m_szCMKmac , 16 , Kmac ) ;
	
	MsgDisplay("Init Update and External Auth");
	nRet = InitUpdateAandExternalAuth(Kenc,Kmac,Dest) ;
	if ( nRet < 1 )
		return ;
		
	MsgDisplay("Delete Applet");
	nRet = DeleteApplet( szAppAID ,  nLen1 ) ;	// Delete Applet
	if ( nRet > 0 )
		MsgDisplay("Delete Package");			
	else
		MsgDisplay("Failed Delete");
	
	nRet = DeleteApplet( szPkgAID , nLen2  ) ;// Delete Package
	if(nRet < 1)
		MsgDisplay("Failed Delete2");
	else
		MsgDisplay("Delete Package2");
}



void CAnyLoaderDlg::OnCheckFileCheck1() 
{
	// TODO: Add your control notification handler code here
	
}


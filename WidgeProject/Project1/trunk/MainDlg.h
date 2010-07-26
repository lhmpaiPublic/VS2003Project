// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <sstream>
#include <iomanip>
#include <atltime.h>
#include "ListCtrl.h"

class CUserProfile
{
public:
	CUserProfile()
	{
		m_bAdministrator = FALSE;
		m_strUserName = _T( "" );
		m_strDepartment = _T( "" );
		m_strPhoneNumber = _T( "" );
	}
	
	CUserProfile( BOOL bAdministrator, LPCTSTR lpszUserName, LPCTSTR lpszDepartment, LPCTSTR lpszPhoneNumber )
	{
		m_bAdministrator = bAdministrator;
		m_strUserName = lpszUserName;
		m_strDepartment = lpszDepartment;
		m_strPhoneNumber = lpszPhoneNumber;
	}

	BOOL m_bAdministrator;
	CString m_strUserName;
	CString m_strDepartment;
	CString m_strPhoneNumber;
};

class CListUserData : public CListImpl< CListUserData >
{
public:
	DECLARE_WND_CLASS( _T( "UserList" ) )

protected:
	CImageList m_ilItemImages;
	CListArray < CUserProfile > m_aUsers;
	enum UserColumns { colName, colDept, colPhone };

public:
	BOOL Initialise()
	{
		if ( !m_ilItemImages.CreateFromImage( IDB_EXAMPLE, 16, 0, RGB( 255, 0, 255 ), IMAGE_BITMAP, LR_CREATEDIBSECTION ) )
			return FALSE;
			
		SetImageList( m_ilItemImages );
		
		AddColumn( _T( "User Name" ), 150 );
		AddColumn( _T( "Department" ), 100 );
		AddColumn( _T( "Phone Number" ), 100 );
		
		return CListImpl< CListUserData >::Initialise();
	}
	
	int AddUser( CUserProfile userProfile )
	{
		m_aUsers.Add( userProfile );
		return CListImpl< CListUserData >::AddItem() ? GetItemCount() - 1 : -1;
	}
	
	int AddUser( BOOL bAdministrator, LPCTSTR lpszUserName, LPCTSTR lpszDepartment, LPCTSTR lpszPhoneNumber )
	{
		return AddUser( CUserProfile( bAdministrator, lpszUserName, lpszDepartment, lpszPhoneNumber ) );
	}
	
	int GetItemCount() // required by CListImpl
	{
		return m_aUsers.GetSize();
	}
	
	BOOL GetUser( int nItem, CUserProfile& userProfile )
	{
		if ( nItem < 0 || nItem >= GetItemCount() ) 
			return FALSE;
		userProfile = m_aUsers[ nItem ];
		return TRUE;
	}
	
	CString GetItemText( int nItem, int nSubItem ) // required by CListImpl
	{
		CUserProfile userProfile;
		if ( !GetUser( nItem, userProfile ) )
			return _T( "" );
		switch ( (UserColumns)nSubItem )
		{
			case colName:	return userProfile.m_strUserName;
			case colDept:	return userProfile.m_strDepartment;
			case colPhone:	return userProfile.m_strPhoneNumber;
		}
		return _T( "" );
	}
	
	int GetItemImage( int nItem, int nSubItem ) // overrides CListImpl::GetItemImage
	{
		if ( (UserColumns)nSubItem != colName )
			return -1;
		CUserProfile userProfile;
		if ( !GetUser( nItem, userProfile ) )
			return -1;
		return userProfile.m_bAdministrator ? 6 : 0;
	}
	
	void ReverseItems() // overrides CListImpl::ReverseItems
	{
		m_aUsers.Reverse();
	}
	
	class CompareItem
	{
	public:
		CompareItem( UserColumns colColumn ) : m_colColumn( colColumn ) {}
		inline bool operator() ( const CUserProfile& userProfile1, const CUserProfile& userProfile2 )
		{
			switch ( m_colColumn )
			{
				case colName:	return ( userProfile1.m_strUserName.Compare( userProfile2.m_strUserName ) < 0 );
				case colDept:	return ( userProfile1.m_strDepartment.Compare( userProfile2.m_strDepartment ) < 0 );
				case colPhone:	return ( userProfile1.m_strPhoneNumber.Compare( userProfile2.m_strPhoneNumber ) < 0 );
			}
			return false;
		}
		
	protected:
		UserColumns m_colColumn;
	};
	
	void SortItems( int nColumn, BOOL bAscending ) // overrides CListImpl::SortItems
	{
		m_aUsers.Sort( CompareItem( (UserColumns)nColumn ) );
	}
};
#define  WM_FUSECHANG WM_USER+10
#define  WIN_NAME "멀티 발급 프로그램"
class CMainDlg : public CDialogImpl<CMainDlg>
{
	vecString chipdata;
	vecString compdata;
	vecString ppdata;
	vecString bradata;
	vecString cardtypedata;
	vecString servictypedata;
	vecString issueauthdata;
	vecString vecCapFile;
	vecDelColback DelCol;
	//버튼 이미지 저장소
	CButtonRepository Repository;
public:
	CMainDlg()
	{
		m_wndListCtrl.RegisterClass();
		m_wndDivideListCtrl.RegisterClass();
		m_bShowMessage = TRUE;
		m_bShowThemed = TRUE;
		DelCol.clear();
	}
	virtual ~CMainDlg()
	{
	}
	
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DEVICECHANGE, OnDeviceChange)
		MESSAGE_HANDLER(WM_FUSECHANG, OnFuseChange)
		COMMAND_ID_HANDLER(ID_APP_ABOUT, OnAppAbout)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
		COMMAND_ID_HANDLER(IDC_THEME, OnTheme)
		NOTIFY_HANDLER_EX(IDC_LISTCTRL, LCN_HYPERLINK, OnListHyperLink)
		NOTIFY_HANDLER_EX(IDC_LISTCTRLDIVIDE, LCN_LEFTCLICK, OnListDivideSelected)
		COMMAND_HANDLER(IDC_SCARDINSTALL, BN_CLICKED, OnBnClickedButton1)
		COMMAND_HANDLER(IDC_INQUIRY, BN_CLICKED, OnBnClickedInquiry)
		COMMAND_HANDLER(IDC_MANAGE_SETTING, BN_CLICKED, OnBnClickedManageSetting)
		COMMAND_HANDLER(IDC_CAPFILELOAD, BN_CLICKED, OnBnClickedCapfileload)
		COMMAND_HANDLER(IDC_SCARDINIT, BN_CLICKED, OnBnClickedScardinit)
		COMMAND_HANDLER(IDC_APPLETINSTALL, BN_CLICKED, OnBnClickedAppletinstall)
		COMMAND_HANDLER(IDC_CHECK_MANAGEINSERT, BN_CLICKED, OnBnClickedCheckManageinsert)
		COMMAND_HANDLER(IDC_APPDELETE, BN_CLICKED, OnBnClickedAppdelete)
		COMMAND_HANDLER(IDC_COMBO_FUSESET, CBN_SELCHANGE, OnCbnSelchangeComboFuseset)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	static CMainDlg* mdlg;
	CListCtrl* GetList(){return &m_wndListCtrl;}
	CListCtrl* GetDivideList(){return &m_wndDivideListCtrl;}
protected:
	//조회리스트 배경과 텍스트 색 백업
	COLORREF bk_rgbgrand, bk_rgbtext;
	//리스트
	CListBox listbox;
	//칩 설정
	CComboBox Cobchip;
	// 제휴사설정
	CComboBox Cobcomp;
	//날자 설정
	CEdit Eddate;
	//시리얼 설정
	CEdit Edcsn;
	//PP 설정
	CComboBox Cobpp;
	//BRA 설정
	CComboBox Cobbra;
	// 카드 타입 설정
	CComboBox Cobcardtype;
	//서비스 타입 설정
	CComboBox Cobservicetype;
	//발급인증자 설정
	CComboBox Cobissueauth;
	//키 구분(TEST, MYBI)
	CComboBox Cobkeydivide;
	//Fuse 설정
	CComboBox Cobfuseset;
	//캡파일 초기화
	CButton   chakcapclear;
	//인스톨 설정 체크박스
	//메니지 데이타 입력 설정(로딩 버튼)
	CButton   chakmanage;
	CButton   chakscardinit;
	CButton   chakappletload;
	CButton   chakappletdivide;
	//삭제 다중 선택 체크박스
	CButton   chakdelmultiselect;

	CListCtrl m_wndListCtrl;
	CListCtrl m_wndDivideListCtrl;
	CImageList m_ilItemImages;
	CFont m_fntCustomFont;
	BOOL m_bShowMessage;
	BOOL m_bShowThemed;
	CInitSCardinfo initscd;
	CinitSCardIssue initIssue;
	CinitDESEncryption initDESEnc;
	CinitEncryption initSeedEnc;
	CButtonImpl butinquiry;
	CButtonImpl butappdelete;
	CButtonImpl butidcancel;
	CButtonImpl butscardinit;
	CButtonImpl butappletinstall;
	CButtonImpl butmanagesetting;
	CButtonImpl butscardinstall;
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
		/*BYTE rb[7]={0,};
		LPSTR vel="303041413961";
		_TYPE::StrToBCD(vel,6,rb);
		CString stbb = _TYPE::Changbytetohex(rb,6);*/
		_SFILE::logfile(_T("로그파일"));
		mdlg=this;
		// center the dialog on the screen
		CenterWindow();
		RegisterForDeviceNotifications(this->m_hWnd);
		// set icons
		HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
		SetIcon(hIcon, TRUE);
		HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
		SetIcon(hIconSmall, FALSE);
		SetWindowText(WIN_NAME);
		//리스트 서브 클래싱
		m_wndListCtrl.SubclassWindow( GetDlgItem( IDC_LISTCTRL ) );
		m_wndDivideListCtrl.SetSelHeight(10);
		m_wndDivideListCtrl.SubclassWindow( GetDlgItem( IDC_LISTCTRLDIVIDE ) );
		m_wndDivideListCtrl.GetItemColours(0,1,bk_rgbgrand,bk_rgbtext);
		if ( !m_ilItemImages.CreateFromImage( IDB_EXAMPLE, 16, 0, RGB( 255, 0, 255 ), IMAGE_BITMAP, LR_CREATEDIBSECTION ) )
			return FALSE;
		InitBasicList();

		//컨트롤 세팅하고 초기 컨트롤 값 입력
		MakeControl();
		ManageDataInsert();

		//상용 클래스 초기화
		initscd.init();
		initIssue.init(vecCapFile);
		initDESEnc.init();
		initSeedEnc.init();

		Repository.init();

		butinquiry.init(&Repository,IDR_BUTTON1,IDR_BUTTONMK1);
		butinquiry.SubclassWindow(GetDlgItem(IDC_INQUIRY));

		butappdelete.init(&Repository,IDR_BUTTON1,IDR_BUTTONMK1);
		butappdelete.SubclassWindow(GetDlgItem(IDC_APPDELETE));

		butidcancel.init(&Repository,IDR_BUTTON4,IDR_BUTTONMK4);
		butidcancel.SubclassWindow(GetDlgItem(IDCANCEL));

		butscardinit.init(&Repository,IDR_BUTTON4,IDR_BUTTONMK4);
		butscardinit.SubclassWindow(GetDlgItem(IDC_SCARDINIT));

		butappletinstall.init(&Repository,IDR_BUTTON4,IDR_BUTTONMK4);
		butappletinstall.SubclassWindow(GetDlgItem(IDC_APPLETINSTALL));

		butmanagesetting.init(&Repository,IDR_BUTTON4,IDR_BUTTONMK4);
		butmanagesetting.SubclassWindow(GetDlgItem(IDC_MANAGE_SETTING));

		butscardinstall.init(&Repository,IDR_BUTTON5,IDR_BUTTONMK5);
		butscardinstall.SubclassWindow(GetDlgItem(IDC_SCARDINSTALL));
		return TRUE;
	}
	
	void InitBasicList()
	{
		LOGFONT logFont = { 0 };
		logFont.lfCharSet = DEFAULT_CHARSET;
		logFont.lfHeight = 90;
		lstrcpy( logFont.lfFaceName, _T( "Arial" ) );
		logFont.lfWeight = FW_BOLD;
		logFont.lfUnderline = (BYTE)TRUE;
		m_fntCustomFont.CreatePointFontIndirect( &logFont );
		
		m_wndListCtrl.SetImageList( m_ilItemImages );
		m_wndListCtrl.SetFocusSubItem( TRUE );

		m_wndDivideListCtrl.SetImageList( m_ilItemImages );
		m_wndDivideListCtrl.SetFocusSubItem( TRUE );

		m_wndDivideListCtrl.AddColumn( _T( "NO" ), 50 ,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndDivideListCtrl.AddColumn( _T( "공인인증서(K)" ), 105,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndDivideListCtrl.AddColumn( _T( "공인인증서(S)" ), 105, -1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndDivideListCtrl.AddColumn( _T( "메니지" ), 105 ,-1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndDivideListCtrl.AddColumn( _T( "마이비" ), 105 ,-1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );

		m_wndListCtrl.AddColumn( _T( "NO" ), 50 ,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndListCtrl.AddColumn( _T( "리더키값" ), 130,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndListCtrl.AddColumn( _T( "카드네임" ), 240, -1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndListCtrl.AddColumn( _T( "진행구분" ), 190 ,-1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndListCtrl.AddColumn( _T( "진행프로그래스바" ), 270, ITEM_IMAGE_ATTACHMENT, FALSE, ITEM_FORMAT_PROGRESS );
		for ( int nItem = 1; nItem <= MAX_THREAD; nItem++ )
		{
			#ifdef _UNICODE
			wostringstream osItemText;
			#else
			ostringstream osItemText;
			#endif
			osItemText << _T( " " ) << nItem;
			int nNewItem = m_wndListCtrl.AddItem(osItemText.str().c_str(), 1);
			m_wndListCtrl.SetItemText( nNewItem, 1, _T("None") );
			m_wndListCtrl.SetItemImage( nNewItem, 1, rand() % 6 );
			m_wndListCtrl.SetItemText( nNewItem, 2, _T("None") );
			m_wndListCtrl.SetItemText( nNewItem, 3, _T("None") );
			
			osItemText.str( _T( "" ) );
			osItemText << ( 100 );
			m_wndListCtrl.SetItemText( nNewItem, 4, osItemText.str().c_str() );
		}
		for ( int nItem = 1; nItem <= MAX_THREAD; nItem++ )
		{
			#ifdef _UNICODE
			wostringstream osItemText;
			#else
			ostringstream osItemText;
			#endif
			osItemText << _T( "" ) << nItem;
			int nNewItem = m_wndDivideListCtrl.AddItem(osItemText.str().c_str(), 1);
			m_wndDivideListCtrl.SetItemFont( nNewItem, 0, m_fntCustomFont );
			m_wndDivideListCtrl.SetItemText( nNewItem, 1, _T("None") );
			m_wndDivideListCtrl.SetItemFont( nNewItem, 1, m_fntCustomFont );
			m_wndDivideListCtrl.SetItemText( nNewItem, 2, _T("None") );
			m_wndDivideListCtrl.SetItemFont( nNewItem, 2, m_fntCustomFont );
			m_wndDivideListCtrl.SetItemText( nNewItem, 3, _T("None") );
			m_wndDivideListCtrl.SetItemFont( nNewItem, 3, m_fntCustomFont );
			m_wndDivideListCtrl.SetItemText( nNewItem, 4, _T("None") );
			m_wndDivideListCtrl.SetItemFont( nNewItem, 4, m_fntCustomFont );
		}

		//CListArray < CString > aComboList;
		//aComboList.Add( _T( "Item 1" ) );
		//aComboList.Add( _T( "Item 2" ) );
		//aComboList.Add( _T( "Item 3" ) );
		//aComboList.Add( _T( "Item 4" ) );
		//aComboList.Add( _T( "Item 5" ) );
		
        //m_wndListCtrl.SetItemText( 0, 3, _T( "Combo (Edit):" ) );
		//m_wndListCtrl.SetItemFormat( 0, 5, ITEM_FORMAT_COMBO, ITEM_FLAGS_COMBO_EDIT, aComboList );
		//m_wndListCtrl.SetItemComboIndex( 0, 5, 0 ); // "Item 1"		
		
		//m_wndListCtrl.SetItemText( 1, 3, _T( "Combo (List):" ) );
		//m_wndListCtrl.SetItemFormat( 1, 5, ITEM_FORMAT_COMBO, ITEM_FLAGS_NONE, aComboList );
		//m_wndListCtrl.SetItemText( 1, 5, _T( "Item 1" ) );		
		
		//m_wndListCtrl.SetItemText( 2, 3, _T( "Edit:" ) );
		//m_wndListCtrl.SetItemFormat( 2, 5, ITEM_FORMAT_EDIT );
		//m_wndListCtrl.SetItemText( 2, 5, _T( "<alpha-numeric>" ) );
				
		//m_wndListCtrl.SetItemText( 3, 3, _T( "Edit (Numeric):" ) );
		//m_wndListCtrl.SetItemFormat( 3, 5, ITEM_FORMAT_EDIT, ITEM_FLAGS_EDIT_NUMBER );
		//m_wndListCtrl.SetItemText( 3, 5, _T( "123" ) );
				
		//CTime tmDateTime = CTime::GetCurrentTime();
		//SYSTEMTIME stDateTime;
		//tmDateTime.GetAsSystemTime( stDateTime );
		
		//m_wndListCtrl.SetItemText( 4, 3, _T( "Date (inc Time):" ) );
		//m_wndListCtrl.SetItemFormat( 4, 5, ITEM_FORMAT_DATETIME, ITEM_FLAGS_DATETIME_NONE );
		//m_wndListCtrl.SetItemDate( 4, 5, stDateTime );
				
		//m_wndListCtrl.SetItemText( 5, 3, _T( "Date (Date only):" ) );
		//m_wndListCtrl.SetItemFormat( 5, 5, ITEM_FORMAT_DATETIME, ITEM_FLAGS_DATE_ONLY );
		//m_wndListCtrl.SetItemDate( 5, 5, stDateTime );
	}	
	void ModifyText(int item, int subitem,  LPCTSTR str)
	{
		m_wndListCtrl.SetItemText(subitem, subitem, str );
		m_wndListCtrl.Invalidate();
	}	
	LRESULT OnListHyperLink( LPNMHDR lpNMHDR )
	{
		CListNotify *pListNotify = reinterpret_cast<CListNotify *>( lpNMHDR );
		
		MessageBox( _T( "Hyperlink clicked" ), _T( "Hyperlink" ) );
		
		return 0;
	}	
	LRESULT OnListDivideSelected( LPNMHDR lpNMHDR )
	{
		CListNotify *pListNotify = reinterpret_cast<CListNotify *>( lpNMHDR );
		if(pListNotify->m_nSubItem!=0)
		{
			CString itStr = m_wndDivideListCtrl.GetItemText(pListNotify->m_nItem,pListNotify->m_nSubItem);
			if(itStr.Compare(_T("있다"))==0)
				DelListApplet(pListNotify->m_nItem,pListNotify->m_nSubItem);
		}
		return 0;
	}

	LRESULT OnAppAbout(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		CSimpleDialog<IDD_ABOUTBOX, FALSE> dlg;
		dlg.DoModal();
		return 0;
	}

	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		// TODO: Add validation code 
		EndDialog(wID);
		return 0;
	}

	LRESULT OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		//ini정보 파일
		CBIniFile maginfo(ISSUEINFO);
		//시리얼 저장
		TCHAR Sn[MAX_INIDATA];
		memset(Sn,0,MAX_INIDATA);
		Edcsn.GetWindowText(Sn,MAX_INIDATA);
		maginfo.WriteProfileString("Manage","SN",Sn);
		//칩 정보
		TCHAR ChipKey[MAX_INIDATA];
		memset(ChipKey,0,MAX_INIDATA);
		Cobchip.GetWindowText(ChipKey,MAX_INIDATA);
		maginfo.WriteProfileString("Manage","CHIPKEY",ChipKey);
		//제휴사 정보
		TCHAR CompInfo[MAX_INIDATA];
		memset(CompInfo,0,MAX_INIDATA);
		Cobcomp.GetWindowText(CompInfo,MAX_INIDATA);
		maginfo.WriteProfileString("Manage","COMPINFO",CompInfo);
		//카드 타입
		TCHAR CardType[MAX_INIDATA];
		memset(CardType,0,MAX_INIDATA);
		Cobcardtype.GetWindowText(CardType,MAX_INIDATA);
		maginfo.WriteProfileString("Manage","CARDTYPE",CardType);
		//키 구분 정보
		TCHAR KeyDivide[MAX_INIDATA];
		memset(KeyDivide,0,MAX_INIDATA);
		Cobkeydivide.GetWindowText(KeyDivide,MAX_INIDATA);
		maginfo.WriteProfileString("AnyInfo","KEYDIVIDE",KeyDivide);
		//서브클래싱 해제 한다
		m_wndListCtrl.UnsubclassWindow();
		m_wndDivideListCtrl.UnsubclassWindow();
		CancelControl();
		butinquiry.	UnsubclassWindow();
		butappdelete.UnsubclassWindow();
		butidcancel.UnsubclassWindow();
		butscardinit.UnsubclassWindow();
		butappletinstall.UnsubclassWindow();
		butmanagesetting.UnsubclassWindow();
		//창 닫기
		EndDialog(wID);
		return 0;
	}
	
	LRESULT OnTheme(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		m_bShowThemed = !m_bShowThemed;
		m_wndListCtrl.ShowThemed( m_bShowThemed );
		return 0;
	}
public:
	//--------------------------------------------------------------
	//|
	//|장치가 들어오면 작동되는 함수
	//|
	//---------------------------------------------------------------
	//BOOL CMainDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
	LRESULT OnDeviceChange(UINT /*uMsg*/, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
	{
		PDEV_BROADCAST_HDR pDBH = NULL; 
		pDBH = (PDEV_BROADCAST_HDR)(DWORD_PTR)lParam ; //lParam입니다.
		switch(wParam) 
		{ 
		case DBT_DEVICEARRIVAL:
			{
				if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
				{
					PDEV_BROADCAST_DEVICEINTERFACE pp = (PDEV_BROADCAST_DEVICEINTERFACE)(DWORD_PTR)lParam;
					_SCARD->SCardInfo(pp->dbcc_name);
				}
				if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) 
				{
					//PDEV_BROADCAST_VOLUME pp = (PDEV_BROADCAST_VOLUME)(DWORD_PTR)lParam;
				}
			}break; 
		case DBT_DEVICEREMOVECOMPLETE:
			{
				if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
				{
					PDEV_BROADCAST_DEVICEINTERFACE pp = (PDEV_BROADCAST_DEVICEINTERFACE)(DWORD_PTR)lParam;
					_SCARD->SCardInfoDel(pp->dbcc_name);
				}
				if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) // 메모리 장치
				{
					//PDEV_BROADCAST_VOLUME pp = (PDEV_BROADCAST_VOLUME)(DWORD_PTR)lParam;
					//char Vol = VolumMask(pp->dbcv_unitmask);
					//_SFILE::logfile("사이즈:%d,디바이스타입:%p, Volum:%c, flages:%d",pp->dbcv_size,pp->dbcv_devicetype,Vol, pp->dbcv_flags);
				}
			}
			break; 
		}	
		return TRUE;
	}
	//--------------------------------------------------------------
	//|
	//|스마트카드 OnDeviceChange 메시지 받기 위해 등록하는 부분
	//|
	//---------------------------------------------------------------
	void RegisterForDeviceNotifications(HWND hWnd)
	{
		DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
		HDEVNOTIFY DeviceNotificationHandle;
		GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

		DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
		DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
		DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
		DeviceNotificationHandle = RegisterDeviceNotification(hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
	}
	//--------------------------------------------------------------
	//|
	//|리스트박스 디스플레이
	//|
	//---------------------------------------------------------------
	void  ListBoxDisplay(CString szData);
	// 컨트롤을 초기 설정한다
	void MakeControl();
	//컨트롤 detach
	void CancelControl();
	//메니지 데이타를 초기 입력한다(초기화 시)
	void ManageDataInsert();
	//메니지 초기 데이타 확인
	void GetManageData(CString& data);
	//칩 코드 설정 상태에 따른 초기화 키값을 설정한다
	int GetChipCode();
	//키타입 상태 확인
	CString GetKeyTypeString();
	//체크박스에 Cap파일이 체크되어 있는가를 확인한다
	BOOL ChackCapFind(CString path);
	//캡파일을 체크박스에 올린다
	void  SetCheckCapFile(vecString szData);
	//체크박스 클래스
	CButton GetCapCheckClass(UINT res);
	//Cap 파일 중복 로딩 방지
	void  SetCapFilSave(CString szData);
	//애플릿 삭제 리스트 설정 함수
	void DelListApplet(int Threadindex, int Appkind);
	// 삭제하려고 선택된 인덱스 색을 롤백한다
	void DelColorRollback();
	//삭제하려고 하는 아이템이 이미 있는가를 확인한다
	int DelAppSameFind(int item, int subitem);
	//삭제 아이템 추가 함수
	void AddSelectAppInfo(int Threadindex, int Appkind);
	//삭제 아이템 삭제 함수
	void DelSelectAppIInfo(int DelItem);
	//멀티 삭제 아이템 추가함수
	void MultiAddSelectAppInfo(int Threadindex);
	//멀티 삭제아이템 삭제 함수
	void MultiDelSelectAppIInfo(int Threadindex);

	LRESULT OnBnClickedButton1(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedInquiry(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedManageSetting(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedCapfileload(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedScardinit(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedAppletinstall(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedCheckManageinsert(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedAppdelete(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnCbnSelchangeComboFuseset(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnFuseChange(UINT /*uMsg*/, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/);
};

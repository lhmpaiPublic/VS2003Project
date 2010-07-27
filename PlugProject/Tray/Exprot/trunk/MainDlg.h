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

class CMainDlg : public CDialogImpl<CMainDlg>
{
public:
	CMainDlg()
	{
		m_wndListCtrl.RegisterClass();
		m_bShowMessage = TRUE;
		m_bShowThemed = TRUE;
	}
	
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DEVICECHANGE, OnDeviceChange)
		COMMAND_ID_HANDLER(ID_APP_ABOUT, OnAppAbout)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
		COMMAND_ID_HANDLER(IDC_THEME, OnTheme)
		NOTIFY_HANDLER_EX(IDC_LISTCTRL, LCN_HYPERLINK, OnListHyperLink)
		COMMAND_HANDLER(IDC_SCARDINSTALL, BN_CLICKED, OnBnClickedButton1)
		REFLECT_NOTIFICATIONS()

	END_MSG_MAP()
	static CMainDlg* mdlg;
	CListCtrl* GetList(){return &m_wndListCtrl;}
protected:
	CListCtrl m_wndListCtrl;
	CImageList m_ilItemImages;
	CFont m_fntCustomFont1;
	CFont m_fntCustomFont2;
	BOOL m_bShowMessage;
	BOOL m_bShowThemed;
	CInitSCardinfo initscd;
	CinitSCardIssue initIssue;

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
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

		m_wndListCtrl.SubclassWindow( GetDlgItem( IDC_LISTCTRL ) );
	
		if ( !m_ilItemImages.CreateFromImage( IDB_EXAMPLE, 16, 0, RGB( 255, 0, 255 ), IMAGE_BITMAP, LR_CREATEDIBSECTION ) )
			return FALSE;
		InitBasicList();
		initscd.init();
		initIssue.init();
		return TRUE;
	}
	
	void InitBasicList()
	{
		LOGFONT logFont = { 0 };
		logFont.lfCharSet = DEFAULT_CHARSET;
		logFont.lfHeight = 90;
		lstrcpy( logFont.lfFaceName, _T( "New Times Roman" ) );
		logFont.lfWeight = FW_BOLD;
		logFont.lfItalic = (BYTE)TRUE;
		
		m_fntCustomFont1.CreatePointFontIndirect( &logFont );
		
		logFont.lfHeight = 100;
		lstrcpy( logFont.lfFaceName, _T( "Arial" ) );
		logFont.lfUnderline = (BYTE)TRUE;
		m_fntCustomFont2.CreatePointFontIndirect( &logFont );
		
		m_wndListCtrl.SetImageList( m_ilItemImages );
		m_wndListCtrl.SetFocusSubItem( TRUE );

		m_wndListCtrl.AddColumn( _T( "상태" ), 50 ,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndListCtrl.AddColumn( _T( "리더키값" ), 130,-1,FALSE ,ITEM_FORMAT_NONE,ITEM_FLAGS_CENTRE);
		m_wndListCtrl.AddColumn( _T( "카드네임" ), 240, -1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndListCtrl.AddColumn( _T( "진행구분" ), 180 ,-1, FALSE, ITEM_FORMAT_NONE, ITEM_FLAGS_CENTRE );
		m_wndListCtrl.AddColumn( _T( "진행프로그래스바" ), 270, ITEM_IMAGE_ATTACHMENT, FALSE, ITEM_FORMAT_PROGRESS );
		for ( int nItem = 1; nItem <= 5; nItem++ )
		{
			#ifdef _UNICODE
			wostringstream osItemText;
			#else
			ostringstream osItemText;
			#endif
			
			osItemText << _T( "Item " ) << nItem;
			
			int nNewItem = m_wndListCtrl.AddItem("", 1);
			
			
			m_wndListCtrl.SetItemText( nNewItem, 1, _T("None") );
			m_wndListCtrl.SetItemImage( nNewItem, 1, rand() % 6 );
			m_wndListCtrl.SetItemText( nNewItem, 2, _T("None") );
			m_wndListCtrl.SetItemText( nNewItem, 3, _T("None") );
			
			osItemText.str( _T( "" ) );
			osItemText << ( 100 );
			m_wndListCtrl.SetItemText( nNewItem, 4, osItemText.str().c_str() );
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
	LRESULT OnBnClickedButton1(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		initIssue.StartEvent();
		return 0;
	}
	//--------------------------------------------------------------
	//|
	//|장치가 들어오면 작동되는 함수
	//|
	//---------------------------------------------------------------
	//BOOL CMainDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
	LRESULT CMainDlg::OnDeviceChange(UINT /*uMsg*/, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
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
	void CMainDlg::RegisterForDeviceNotifications(HWND hWnd)
	{
		DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
		HDEVNOTIFY DeviceNotificationHandle;
		GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

		DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
		DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
		DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
		DeviceNotificationHandle = RegisterDeviceNotification(hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
	}
};

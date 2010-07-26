// maindlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINDLG_H__5EF1470F_4D34_4B5B_A939_62790F601AD0__INCLUDED_)
#define AFX_MAINDLG_H__5EF1470F_4D34_4B5B_A939_62790F601AD0__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "AddButtonToEdit.h"

template<class TEdit = CEdit>
class CButtonEditT : public CWindowImpl<CButtonEditT, TEdit>, public CAddButtonToEdit
{
  typedef CButtonEditT                     thisClass;
  typedef CWindowImpl<CButtonEditT, TEdit> baseClass;

public:
  BEGIN_MSG_MAP(thisClass)
    MESSAGE_HANDLER(WM_CREATE,  OnCreate)
  END_MSG_MAP()

  ~CButtonEditT()
  {
  }
  
  LRESULT OnCreate(UINT uMsg, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& bHandled)
  {
    uMsg;
    ATLASSERT(WM_CREATE == uMsg);

    if( FALSE == CAddButtonToEdit::Hook( m_hWnd, _Module.GetModuleInstance() ) )
    {
      bHandled = TRUE;

      return -1;
    }

    bHandled = FALSE;

    return 0;
  }

  // overrides
public:
  BOOL SubclassWindow(HWND hWnd)
  {
    ATLASSERT( hWnd && ::IsWindow(hWnd) );

    BOOL bHooked = CAddButtonToEdit::Hook( hWnd, _Module.GetModuleInstance() );
    if(!bHooked)
      return FALSE;

    return baseClass::SubclassWindow(hWnd);
  }

  HWND UnsubclassWindow(BOOL bForce = FALSE)
  {
    HWND hWnd = baseClass::UnsubclassWindow(bForce);

    CAddButtonToEdit::Unhook();

    return hWnd;
  }
};  // class CButtonEditT : public CWindowImpl<CButtonEditT, TEdit>, public CAddButtonToEdit

class CButtonEdit : public CButtonEditT<CEdit>
{
public:
  DECLARE_WND_SUPERCLASS( _T("WTL_ButtonEdit"), GetWndClassName() )
};  // class CButtonEdit : public CButtonEditT<CEdit>

class CMainDlg : public CDialogImpl<CMainDlg>
{
public:
	enum { IDD = IDD_MAINDLG };

  CButtonEdit c_edButton1;
  CButtonEdit c_edButton2;

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(ID_APP_ABOUT, OnAppAbout)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
    COMMAND_ID_HANDLER(IDC_BUTTON1, OnButton1)
    COMMAND_ID_HANDLER(IDC_BUTTON2, OnButton2)
    COMMAND_ID_HANDLER(IDC_EDIT1, OnButtonEdit1)
	END_MSG_MAP()

// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
		// center the dialog on the screen
		CenterWindow();

		// set icons
		HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
		SetIcon(hIcon, TRUE);
		HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
		SetIcon(hIconSmall, FALSE);

    c_edButton1.SubclassWindow( GetDlgItem(IDC_EDIT1) );

    RECT rcButton;
    c_edButton1.GetWindowRect(&rcButton);

    ScreenToClient(&rcButton);

    rcButton.top += 70;
    rcButton.bottom += 70;

    enum { IDC_EDIT2 = 150 };
    c_edButton2.Create(m_hWnd, rcButton, NULL, WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, IDC_EDIT2);
    c_edButton2.SetFont(GetFont());
    c_edButton2.SetWindowText(_T("Dynamically created :)"));

		return TRUE;
	}

	LRESULT OnAppAbout(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	{
		//CSimpleDialog<IDD_ABOUTBOX, FALSE>* dlg;
		//dlg.DoModal();

		CSimpleDialog<IDD_ABOUTBOX, FALSE>* dlg1;
		dlg1 = new CSimpleDialog<IDD_ABOUTBOX, FALSE>;
		dlg1->Create("1",m_hWnd);
		dlg1->ShowWindow(SW_SHOW);

		CSimpleDialog<IDD_ABOUTBOX, FALSE>* dlg2;
		dlg2 = new CSimpleDialog<IDD_ABOUTBOX, FALSE>;
		dlg2->Create("2",m_hWnd);
		dlg2->ShowWindow(SW_SHOW);

		CFolderDialogImpl;
		CMemDlgTemplate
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

  LRESULT OnButton1(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
  {
    wID;
    ASSERT( wID == IDC_BUTTON1 );

    static BOOL bEnabled = TRUE;
    bEnabled = !bEnabled;

    c_edButton1.EnableWindow(bEnabled);

    return 0;
  }

  LRESULT OnButton2(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
  {
    wID;
    ASSERT( wID == IDC_BUTTON2 );

    static BOOL bHideButton = FALSE;
    bHideButton = !bHideButton;

    c_edButton1.HideButton(bHideButton);

    return 0;
  }

  LRESULT OnButtonEdit1(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& /*bHandled*/)
  {
    wID;
    ASSERT( wID == IDC_EDIT1 );

    if(BN_CLICKED == wNotifyCode)
    {
      enum { CAPTION_SIZE = 128 };
      TCHAR szCaption[CAPTION_SIZE];
      ::memset( szCaption, 0, CAPTION_SIZE * sizeof(TCHAR) );
      ::LoadString(_Module.GetResourceInstance(), IDR_MAINFRAME, szCaption, CAPTION_SIZE);
      ::MessageBox(hWndCtl, _T("In-Button Clicked"), szCaption, MB_OK);
    }

    return 0;
  }
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINDLG_H__5EF1470F_4D34_4B5B_A939_62790F601AD0__INCLUDED_)

// maindlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINDLG_H__8B7D1EF2_5B4F_479E_AA56_B73C90B70225__INCLUDED_)
#define AFX_MAINDLG_H__8B7D1EF2_5B4F_479E_AA56_B73C90B70225__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "ColorEdit_WTL.h"
#include "DimEdit_WTL.h"
#include "IconEdit_WTL.h"
#include "ButtonEdit_WTL.h"
#include "IconDimEdit_WTL.h"
#include "DimButtonEdit_WTL.h"
#include "IconDimButtonEdit_WTL.h"

#include "MessageReflectionHandler.h"

using mhfx::CMessageReflectionHandlerImplT;
using mhfx::CColorEditImpl;

#include "HotkeySupportImpl.h"
using mhfx::CHotkeySupportImpl;

#include "SubclassControlImpl.h"
using mhfx::CSubclassControlImpl;

#include "DialogSubclassImpl.h"

class CMainDlg : public CDialogSubclassImpl<CMainDlg>, public CSubclassControlImpl<CMainDlg>, public CMessageReflectionHandlerImplT<CMainDlg>, CWinDataExchange<CMainDlg>
{
  typedef CDialogSubclassImpl<CMainDlg>   baseClass;
public:
	enum { IDD = IDD_MAINDLG };

  BEGIN_SUBCLASS_CONTROL_MAP(CMainDlg)
    SUBCLASS_CONTROL(IDC_EDIT1, c_edColor)
    SUBCLASS_CONTROL(IDC_EDIT2, c_edDim)
    SUBCLASS_CONTROL(IDC_EDIT3, c_edIcon)
    SUBCLASS_CONTROL(IDC_EDIT4, c_edButton)
    SUBCLASS_CONTROL(IDC_EDIT5, c_edIconDim)
    SUBCLASS_CONTROL(IDC_EDIT6, c_edDimButton)
    SUBCLASS_CONTROL(IDC_EDIT7, c_edIconDimButton)
  END_SUBCLASS_CONTROL_MAP()

  BEGIN_DDX_MAP(CMainDlg)
    DDX_CONTROL(IDC_EDIT1, c_edColor)
    DDX_CONTROL(IDC_EDIT2, c_edDim)
    DDX_CONTROL(IDC_EDIT3, c_edIcon)
    DDX_CONTROL(IDC_EDIT4, c_edButton)
    DDX_CONTROL(IDC_EDIT5, c_edIconDim)
    DDX_CONTROL(IDC_EDIT6, c_edDimButton)
    DDX_CONTROL(IDC_EDIT7, c_edIconDimButton)
  END_DDX_MAP()

  CMainDlg()
  {
  }
  
  void PreSubclassWindow(HWND hWnd)
  {
    baseClass::PreSubclassWindow(hWnd);

    SetSubclassControlHook(hWnd);
  }

  // data members
public:

  CColorEdit c_edColor;
  CDimEdit c_edDim;
  CIconEdit c_edIcon;
  CButtonEdit c_edButton;
  CIconDimEdit c_edIconDim;
  CDimButtonEdit c_edDimButton;
  CIconDimButtonEdit c_edIconDimButton;

  BEGIN_MSG_HOOK_MAP(CMainDlg)
    CHAIN_MSG_HOOK_MAP(CMessageReflectionHandlerImplT<CMainDlg>)
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CMessageReflectionHandlerImplT<CMainDlg>)

  BEGIN_REFLECT_MSG_MAP(CMainDlg)
    REFLECT_MSG(IDC_EDIT1)
    REFLECT_MSG(IDC_EDIT7)
  END_REFLECT_MSG_MAP()

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(ID_APP_ABOUT, OnAppAbout)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
    //	REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	{
    DoSubclassControl();
    
    DoDataExchange(FALSE);

    // center the dialog on the screen
		CenterWindow();

		// set icons
		HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
		SetIcon(hIcon, TRUE);
		HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
			IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
		SetIcon(hIconSmall, FALSE);

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    // to start message reflection for color edit
    MessageReflection_Init(m_hWnd);

    CButtonEdit cx_edButton;
    cx_edButton.Create(m_hWnd, rcDefault);
    if(cx_edButton.IsWindow())
      cx_edButton.DestroyWindow();

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    
    c_edColor.SetWindowText(_T("COLOREDIT"));
    c_edColor.SetEditColors(RGB(192, 192, 192), RGB(128, 128, 192));

    ////////////////////////////////////////////////////////////////////////////////////////////////////

    //	c_edDim.SetPasswordChar(_T('*'));
    c_edDim.SetDimTextColor(RGB(192, 192, 192));
    c_edDim.SetDimText(_T("< Enter &PASSWORD Here - Hotkey 'P' >"));

    // hot-key support
    CHotkeySupportImpl * pHotkey = new CHotkeySupportImpl(TRUE);
    pHotkey->HotkeySupport_Init(c_edDim.m_hWnd);
    pHotkey->SetHotkey(_T('p'));

    CColorEditImpl *pHook = new CColorEditImpl(TRUE/*auto delete*/);
    pHook->ColorEdit_Init(c_edDim.m_hWnd);
    pHook = NULL;

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    c_edIcon.SetEditIcon(IDR_DONUT, _Module.GetResourceInstance());
    c_edIcon.SetWindowText(_T("ICONEDIT"));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    c_edButton.HideButton(TRUE);
    c_edButton.SetWindowText(_T("BUTTONEDIT"));
    c_edButton.ButtonEdit_Term();
    
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    c_edIconDim.SetEditIcon(IDR_MAINFRAME, _Module.GetResourceInstance());
    c_edIconDim.SetDimText(_T("< empty && no focus : ICON >"), DTAF_LEFT);
    c_edIconDim.SetDimTextColor(RGB(128, 192, 128));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    
    c_edDimButton.SetDimText(_T("< empty && no focus : BUTTON >"), DTAF_RIGHT);
    c_edDimButton.SetDimTextColor(RGB(128, 128, 192));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    c_edIconDimButton.SetDimTextColor(RGB(224, 224, 128));
    c_edIconDimButton.SetDimText(_T("< empty && no focus : ICON && BUTTON >"));
    c_edIconDimButton.SetEditIcon(IDR_DONUT, _Module.GetResourceInstance());
    c_edIconDimButton.ShowEditIcon(TRUE);
    c_edIconDimButton.SetEditIconMargins(10, 1);
    c_edIconDimButton.HideButton(TRUE);
    c_edIconDimButton.HideButton(FALSE);

    // dynamic hook attachment
    pHook = new CColorEditImpl(TRUE/*auto delete*/);
    pHook->ColorEdit_Init(c_edIconDimButton.m_hWnd);
    pHook = NULL;
    
    c_edIconDimButton.SendMessage(CEM_SETCOLORS, (WPARAM)RGB(255, 255, 0), (LPARAM)RGB(192, 64, 64));

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    
    const BOOL bEnable = TRUE/*FALSE*/;
    c_edColor.EnableWindow(bEnable);
    c_edDim.EnableWindow(bEnable);
    c_edIcon.EnableWindow(bEnable);
    c_edButton.EnableWindow(bEnable);
    c_edIconDim.EnableWindow(bEnable);
    c_edDimButton.EnableWindow(bEnable);
    c_edIconDimButton.EnableWindow(bEnable);

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    
    return TRUE;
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
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINDLG_H__8B7D1EF2_5B4F_479E_AA56_B73C90B70225__INCLUDED_)

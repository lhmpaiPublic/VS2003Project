// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"

CInsertMenuDialog::CInsertMenuDialog():
Url(""),
ShortName("")
{}
CInsertMenuDialog::~CInsertMenuDialog()
{
}
LRESULT CInsertMenuDialog::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	Gdi.CallinitDlg(m_hWnd);
	return TRUE;
}

LRESULT CInsertMenuDialog::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	Gdi.Release();
	return 0;
}

void CInsertMenuDialog::CloseDialog()
{
	DestroyWindow();
}
void CInsertMenuDialog::PreSubclassWindow(HWND hWnd)
{
}
void CInsertMenuDialog::init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository,CPoint _winpos, UINT mak)
{
	CString substr;
	vecInt subdata;
	substr.LoadString(_RESMODULE, mak);
	_STRING::Tokenize((LPSTR)(LPCTSTR)substr, subdata);
	Gdi.InitDlgGdi(_DlgRepository,_butRepository,_winpos,subdata[0],subdata[1],subdata[2],subdata[3],subdata[4],subdata[5],subdata[6],subdata[7],subdata[8]);
	substr="";
	subdata.clear();
}
void CInsertMenuDialog::SetMaskDraw(float et)
{

}
void CInsertMenuDialog::Draw()
{

}
void CInsertMenuDialog::SetAnimation(BOOL bAllani)
{

}
void CInsertMenuDialog::Show(int nCmdShow)
{
	ShowWindow(nCmdShow);
}
CString CInsertMenuDialog::GetShortName()
{
	return ShortName;
}
CString CInsertMenuDialog::GetUrl()
{
	return Url;
}
// WM_PAINT메세지 핸들러

void CInsertMenuDialog::DoPaint(CDCHandle dc)
{
	Gdi.DrawPaint(dc);
}
BOOL CInsertMenuDialog::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
void CInsertMenuDialog::InsertDlgClose(int nID)
{
	GetDlgItemText(IDC_EDIT_1,ShortName);
	GetDlgItemText(IDC_EDIT_2,Url);
	EndDialog(nID);
}
void CInsertMenuDialog::OnMouseMove(UINT nFlags, CPoint point)
{
}
void CInsertMenuDialog::OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_SUBBUTTON_3: InsertDlgClose(nID);
		break;
	}
}
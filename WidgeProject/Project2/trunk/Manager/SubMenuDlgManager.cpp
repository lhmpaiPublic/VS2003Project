
#include "stdAfx.h"

SubManagerInterface* CSubMenuDlgManager::my=NULL;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSubMenuDlgManager::CSubMenuDlgManager()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSubMenuDlgManager::~CSubMenuDlgManager()
{

}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
void CSubMenuDlgManager::initSubMenuDlgManager(HWND hWnd,DlgRepoInterface* DlgRepository,ButRepoInterface* _butRepository)
{
	//전역 접근 변수
	my=this;
	//서브 DLG 버튼 정보 로드
	CString strDlg;
	vecInt Dlgdata;
	strDlg.LoadString(_RESMODULE, IDS_DLGSETTING_SUBMENUBUTTON);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strDlg, Dlgdata);

	for(int dlg = Dlgdata[3]; dlg<Dlgdata[4]+1; dlg++)
	{
		CButtonMenuDialog* Dlg=new CButtonMenuDialog;
		CString substrbut;
		vecInt subbutdata;
		substrbut.LoadString(_RESMODULE, dlg);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrbut, subbutdata);
		Dlg->init(DlgRepository,_butRepository,CPoint(900,400), subbutdata[0],subbutdata[1], subbutdata[2],subbutdata[3],subbutdata[4],subbutdata[5],subbutdata[6]);
		Dlg->Create(hWnd);
		Dlg->ShowWindow(SW_HIDE);
		butDlg.SetAt(dlg,Dlg);
		findDlg.SetAt(dlg,Dlg);
		substrbut="";
		subbutdata.clear();
		Dlg=NULL;
	}
	strDlg="";
	Dlgdata.clear();
   //서브 DLG 리스트 정보 로드
	strDlg.LoadString(_RESMODULE, IDS_DLGSETTING_SUBMENULISTBOX);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strDlg, Dlgdata);

	for(int dlg = Dlgdata[3]; dlg<Dlgdata[4]+1; dlg++)
	{
		CListBoxMenuDialog* lsDlg=new CListBoxMenuDialog;
		CString substrlist;
		vecInt sublistdata;
		substrlist.LoadString(_RESMODULE, dlg);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrlist, sublistdata);
		lsDlg->init(DlgRepository,_butRepository,CPoint(300,400), sublistdata[0],sublistdata[1], sublistdata[2],sublistdata[3],sublistdata[4],sublistdata[5],sublistdata[6]);
		lsDlg->Create(hWnd);
		lsDlg->ShowWindow(SW_HIDE);
		listDlg.SetAt(dlg,lsDlg);
		findDlg.SetAt(dlg,lsDlg);
		substrlist="";
		sublistdata.clear();
		lsDlg=NULL;
	}
	strDlg="";
	Dlgdata.clear();
}
//--------------------------------------------------------------
//|
//|해제
//|
//---------------------------------------------------------------
void CSubMenuDlgManager::releaseDlgManager()
{
	POSITION pos = butDlg.GetStartPosition();
	while(pos)
	{
		CButtonMenuDialog* dlg;
		dlg = butDlg.GetNextValue(pos);
		dlg->CloseDialog();
		SAFEDELETE(dlg);
	}
	butDlg.RemoveAll();
	pos = listDlg.GetStartPosition();
	while(pos)
	{
		CListBoxMenuDialog* dlg;
		dlg = listDlg.GetNextValue(pos);
		dlg->CloseDialog();
		SAFEDELETE(dlg);
	}
	listDlg.RemoveAll();
}
void CSubMenuDlgManager::step(float et)
{
	POSITION pos = butDlg.GetStartPosition();
	while(pos)
	{
		(butDlg.GetNextValue(pos))->SetMaskDraw(et);
	}
	pos = listDlg.GetStartPosition();
	while(pos)
	{
		(listDlg.GetNextValue(pos))->SetMaskDraw(et);
	}
}
void CSubMenuDlgManager::Draw()
{
}
void CSubMenuDlgManager::CallSubDlg(UINT nSubId)
{
	pPair = findDlg.Lookup(nSubId);
	if(pPair)
	{
		pPair->m_value->Show(SW_SHOW);
	}
}
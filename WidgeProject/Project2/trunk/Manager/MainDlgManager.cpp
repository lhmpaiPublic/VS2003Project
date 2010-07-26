
#include "stdAfx.h"

MainManagerInterface* CMainDlgManager::my=NULL;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainDlgManager::CMainDlgManager()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainDlgManager::~CMainDlgManager()
{}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
void CMainDlgManager::initMainDlgManager(HWND hWnd,DlgRepoInterface* DlgRepository)
{
	//전역 접근 변수
	my=this;
	//메인 애니메이션 DLG 정보 로드
	CString strDlg;
	vecInt Dlgdata;
	strDlg.LoadString(_RESMODULE, IDS_DLGSETTING_MAINMENU);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strDlg, Dlgdata);
	CRect wrc;
	GetWindowRect(hWnd, &wrc);
	CPoint po;
	po.SetPoint(wrc.left+(wrc.right-wrc.left)/2,wrc.top+(wrc.bottom-wrc.top)/2);
	cire.init(po,Dlgdata[1],Dlgdata[2]);

	for(int dlg = Dlgdata[3]; dlg<Dlgdata[4]+1; dlg++)
	{
		CMySubDialog* Dlg=new CMySubDialog;
		CString substrDlg;
		vecInt subDlgdata;
		substrDlg.LoadString(_RESMODULE, dlg);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrDlg, subDlgdata);

		Dlg->init(DlgRepository,&cire,subDlgdata[0],subDlgdata[1],subDlgdata[2],subDlgdata[3], subDlgdata[4],subDlgdata[5],subDlgdata[6]);
		Dlg->Create(hWnd);
		sDlg.push_back(Dlg);
		substrDlg="";
		subDlgdata.clear();
	}
	strDlg="";
	Dlgdata.clear();
}
//--------------------------------------------------------------
//|
//|해제
//|
//---------------------------------------------------------------
void CMainDlgManager::releaseDlgManager()
{
	for(int dlg=0; dlg<(int)sDlg.size(); dlg++)
	{
		sDlg[dlg]->CloseDialog();
		SAFEDELETE(sDlg[dlg]);
	}
	sDlg.clear();
}

void CMainDlgManager::SetAnimation()
{
	for(int dlg=0; dlg<(int)sDlg.size(); dlg++)
	{
		sDlg[dlg]->SetAnimation(0);
	}
}
float looptm=4.f;
void CMainDlgManager::step(float et)
{
	for(int dlg=0; dlg<(int)sDlg.size(); dlg++)
	{
		sDlg[dlg]->SetMaskDraw(et);
	}
	looptm-=et;
	if(looptm<0.f)
	{
		SetAnimation();
		looptm=4.f;
	}
}
void CMainDlgManager::Draw()
{

}
void CMainDlgManager::ShowWin(int nShow)
{
	for(int dlg=0; dlg<(int)sDlg.size(); dlg++)
	{
		sDlg[dlg]->ShowWindow(nShow);
	}
}
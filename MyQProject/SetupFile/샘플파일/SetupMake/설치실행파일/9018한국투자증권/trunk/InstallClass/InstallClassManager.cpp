#include "stdAfx.h"
#include "InstallSetupDlg.h"
#include "UnInstallSetupDlg.h"
#include "WidgetSetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BOOL CInstallClassManager::bUnInstall=FALSE;
//생성자
CInstallClassManager::CInstallClassManager(void)
{
	MemDlg.clear();
}
//소멸자
CInstallClassManager::~CInstallClassManager(void)
{
	DeleteDlgClass();
}
/***************초기화 함수******************************************************/
BOOL CInstallClassManager::init()
{
	initDlgClass();
	return TRUE;
}
BOOL CInstallClassManager::reinit()
{
	return TRUE;
}
BOOL CInstallClassManager::initMenu()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CInstallClassManager::step(BYTE et)
{
	int szM =(int) MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->step(et);
		}
	}
}
void CInstallClassManager::Draw()
{
	int szM =(int) MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->Draw();
		}
	}
}
void CInstallClassManager::CallDlg(char Flag)
{

}
void CInstallClassManager::initLoadImage()
{
	
}
void CInstallClassManager::DeleteItemAll(void)
{
	
}
void CInstallClassManager::initDlgClass()
{
	CBaseDlg* pBase=NULL;
	CString widget="";
	widget.LoadString(_GRAPHICGDI::hUse,IDS_WIDGETFIND_DLL);
	if(_SFILE::FindProgramFile(widget)==FALSE)
	{
		pBase=new CWidgetSetupDlg;
		if(pBase)
		{
			pBase->Create(CWidgetSetupDlg::IDD);
			pBase->SetManager(this);
			pBase->initActive();
			pBase->ShowWindow(SW_HIDE);
			MemDlg.push_back(pBase);
			((CWidgetSetupDlg*)MemDlg[MemDlg.size()-1])->GetCloseWindowMessage(TRUE);
		}		
	}
	CString sys="";
	sys.LoadString(_GRAPHICGDI::hUse,IDS_DRIVERFIND_SYS);
	CString device="";
	device.LoadString(_GRAPHICGDI::hUse,IDS_ANYQ_DEVICE);
	if(device.GetLength()==0)
	{
		device= MYQ_USBICC_NAME;
	}
	if(bUnInstall==FALSE&&(IsDriverExamination(sys,device)==FALSE))
	{
		pBase=new CInstallSetupDlg;
		if(pBase)
		{
			pBase->Create(CInstallSetupDlg::IDD);
			pBase->SetManager(this);
			pBase->initActive();
			pBase->ShowWindow(SW_HIDE);
			MemDlg.push_back(pBase);
			((CInstallSetupDlg*)MemDlg[MemDlg.size()-1])->GetCloseWindowMessage(TRUE);
			if(MemDlg.size()==2)
			{
				((CWidgetSetupDlg*)MemDlg[MemDlg.size()-2])->GetCloseWindowMessage(FALSE);
			}
		}
	}
	else if(bUnInstall)
	{
		pBase=new CUnInstallSetupDlg;
		if(pBase)
		{
			pBase->Create(CUnInstallSetupDlg::IDD);
			pBase->SetManager(this);
			pBase->initActive();
			pBase->ShowWindow(SW_HIDE);
			MemDlg.push_back(pBase);
			((CUnInstallSetupDlg*)MemDlg[1])->GetCloseWindowMessage(TRUE);
			if(MemDlg.size()==2)
			{
				((CWidgetSetupDlg*)MemDlg[MemDlg.size()-2])->GetCloseWindowMessage(FALSE);
			}
		}
	}
	if(MemDlg.size()==0)
		AfxGetMainWnd()->PostMessage(WM_WINDOWCLOSE_MSG);
}
void CInstallClassManager::DeleteDlgClass(void)
{
	int szM = (int)MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->DestroyWindow();
			delete MemDlg[i]; MemDlg[i]=NULL;
		}
	}
	MemDlg.clear();
}
//--------------------------------------------------------------
//|
//|드라이버 파일이 있고 드라이버 통신이 정상적일 때
//|
//---------------------------------------------------------------
BOOL CInstallClassManager::IsDriverExamination(LPCTSTR sys,LPCTSTR DeviceName)
{
	if(_SFILE::FindDriverFile(sys))
	{
		_GRAPHICGDI::SetWaitTime(1000);	
		if(_DEVCE::_tmain(DeviceName)==FALSE)
			return TRUE;
	}
	return FALSE;
}
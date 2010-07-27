#include "stdAfx.h"
#include "InstallSetupDlg.h"
#include "UnInstallSetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
BOOL CInstallClassManager::bUnInstall=FALSE;
BOOL CInstallClassManager::bDriverInstall=FALSE;
//생성자
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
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
	BOOL bClose=TRUE;
	CBaseDlg* pBase=NULL;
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
			bClose=FALSE;
			((CInstallSetupDlg*)pBase)->GetCloseWindowMessage(TRUE);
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
			bClose=FALSE;
			((CUnInstallSetupDlg*)pBase)->GetCloseWindowMessage(TRUE);
		}
	}
	if(bClose)
	{
		MessageBox(NULL,"이미 드라이버가 설치되어 있습니다","확인",MB_OK);
		AfxGetMainWnd()->PostMessage(WM_WINDOWCLOSE_MSG);
	}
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
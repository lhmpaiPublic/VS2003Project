#include "stdAfx.h"
#include "OneMenuDlg.h"
#include "TowMenuDlg.h"
#include "AutoLoginDlg.h"
#include "SecuritySettingDlg.h"
#include "LoginDlg.h"
#include "ModifyDlg.h"
#include "SecurityWindowDlg.h"
#include "MemoryControlDlg.h"
#include "ManualDlg.h"
#include "MemSecDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "../MyQWidgetDlg.h"
#include "Dlgcontrol.h"
#include "../Memory/UDLLControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgControl* CDlgControl::pDlgCon=NULL;
BOOL CDlgControl::bLoginDlgHatkey=FALSE;
CString CDlgControl::Security_Hotkey="";
//생성자
CDlgControl::CDlgControl(void):
PopOnedlg(NULL),
PopTowdlg(NULL),
autodlg(NULL),
ssttingdlg(NULL),
logindlg(NULL),
modifydlg(NULL),
swindowdlg(NULL),
memorydlg(NULL),
mmanualdlg(NULL),
mmemsecdlg(NULL),
LoginCompletRect(NULL),
LoginCompletflag(0)
{
}
//소멸자
CDlgControl::~CDlgControl(void)
{
	if(PopOnedlg)
	{
		PopOnedlg->DestroyWindow();
		delete PopOnedlg; PopOnedlg=NULL;
	}
	if(PopTowdlg)
	{
		PopTowdlg->DestroyWindow();
		delete PopTowdlg; PopTowdlg=NULL;
	}
	if(autodlg)
	{
		autodlg->DestroyWindow();
		delete autodlg; autodlg=NULL;
	}
	if(ssttingdlg)
	{
		ssttingdlg->DestroyWindow();
		delete ssttingdlg; ssttingdlg=NULL;
	}
	if(logindlg)
	{
		logindlg->DestroyWindow();
		delete logindlg; logindlg=NULL;
	}
	if(modifydlg)
	{
		modifydlg->DestroyWindow();
		delete modifydlg; modifydlg=NULL;
	}
	if(swindowdlg)
	{
		swindowdlg->DestroyWindow();
		delete swindowdlg; swindowdlg=NULL;
	}
	if(memorydlg)
	{
		memorydlg->DestroyWindow();
		delete memorydlg; memorydlg=NULL;
	}
	if(mmanualdlg)
	{
		mmanualdlg->DestroyWindow();
		delete mmanualdlg; mmanualdlg=NULL;
	}
	if(mmemsecdlg)
	{
		mmemsecdlg->DestroyWindow();
		delete mmemsecdlg; mmemsecdlg=NULL;
	}
}
void CDlgControl::stepLoop(BYTE et)
{
}
void CDlgControl::init()
{
	pDlgCon=this;

	PopOnedlg=new COneMenuDlg;
	if(PopOnedlg)
	{
		PopOnedlg->Create(COneMenuDlg::IDD);
		PopOnedlg->ShowWindow(SW_HIDE);
	}

	autodlg=new CAutoLoginDlg;
	if(autodlg)
	{
		autodlg->Create(CAutoLoginDlg::IDD);
		autodlg->ShowWindow(SW_HIDE);
	}

	ssttingdlg=new CSecuritySettingDlg;
	if(ssttingdlg)
	{
		ssttingdlg->Create(CSecuritySettingDlg::IDD);
		ssttingdlg->ShowWindow(SW_HIDE);
	}

	PopTowdlg=new CTowMenuDlg;
	if(PopTowdlg)
	{
		PopTowdlg->Create(CTowMenuDlg::IDD);
		PopTowdlg->ShowWindow(SW_HIDE);
	}

	logindlg=new CLoginDlg;
	if(logindlg)
	{
		logindlg->Create(CLoginDlg::IDD);
		logindlg->ShowWindow(SW_HIDE);
	}

	modifydlg=new CModifyDlg;
	if(modifydlg)
	{
		modifydlg->Create(CModifyDlg::IDD);
		modifydlg->ShowWindow(SW_HIDE);
	}

	swindowdlg=new CSecurityWindowDlg;
	if(swindowdlg)
	{
		swindowdlg->Create(CSecurityWindowDlg::IDD);
		swindowdlg->ShowWindow(SW_HIDE);
	}

	memorydlg=new CMemoryControlDlg;
	if(memorydlg)
	{
		memorydlg->Create(CMemoryControlDlg::IDD);
		memorydlg->ShowWindow(SW_HIDE);
	}
	mmanualdlg=new CManualDlg;
	if(mmanualdlg)
	{
		mmanualdlg->Create(CManualDlg::IDD);
		mmanualdlg->ShowWindow(SW_HIDE);
	}
	mmemsecdlg=new CMemSecDlg;
	if(mmemsecdlg)
	{
		mmemsecdlg->Create(CMemSecDlg::IDD);
		mmemsecdlg->ShowWindow(SW_HIDE);
	}
}
void CDlgControl::reinit()
{
	if(PopOnedlg)
	{
		PopOnedlg->DestroyWindow();
		delete PopOnedlg; PopOnedlg=NULL;
		PopOnedlg=new COneMenuDlg;
		PopOnedlg->Create(COneMenuDlg::IDD);
		PopOnedlg->ShowWindow(SW_HIDE);
	}
	if(PopTowdlg)
	{
		PopTowdlg->DestroyWindow();
		delete PopTowdlg; PopTowdlg=NULL;
		PopTowdlg=new CTowMenuDlg;
		PopTowdlg->Create(CTowMenuDlg::IDD);
		PopTowdlg->ShowWindow(SW_HIDE);
	}
	if(autodlg)
	{
		autodlg->DestroyWindow();
		delete autodlg; autodlg=NULL;
		autodlg=new CAutoLoginDlg;
		autodlg->Create(CAutoLoginDlg::IDD);
		autodlg->ShowWindow(SW_HIDE);
	}
	if(ssttingdlg)
	{
		ssttingdlg->DestroyWindow();
		delete ssttingdlg; ssttingdlg=NULL;
		ssttingdlg=new CSecuritySettingDlg;
		ssttingdlg->Create(CSecuritySettingDlg::IDD);
		ssttingdlg->ShowWindow(SW_HIDE);
	}
	if(logindlg)
	{
		logindlg->DestroyWindow();
		delete logindlg; logindlg=NULL;
		logindlg=new CLoginDlg;
		logindlg->Create(CLoginDlg::IDD);
		logindlg->ShowWindow(SW_HIDE);
	}
	if(modifydlg)
	{
		modifydlg->DestroyWindow();
		delete modifydlg; modifydlg=NULL;
		modifydlg=new CModifyDlg;
		modifydlg->Create(CModifyDlg::IDD);
		modifydlg->ShowWindow(SW_HIDE);
	}
	if(memorydlg)
	{
		memorydlg->DestroyWindow();
		delete memorydlg; memorydlg=NULL;
		memorydlg=new CMemoryControlDlg;
		memorydlg->Create(CMemoryControlDlg::IDD);
		memorydlg->ShowWindow(SW_HIDE);
	}
	if(mmanualdlg)
	{
		mmanualdlg->DestroyWindow();
		delete mmanualdlg; mmanualdlg=NULL;
		mmanualdlg=new CManualDlg;
		mmanualdlg->Create(CManualDlg::IDD);
		mmanualdlg->ShowWindow(SW_HIDE);
	}
	if(mmemsecdlg)
	{
		mmemsecdlg->DestroyWindow();
		delete mmemsecdlg; mmemsecdlg=NULL;
		mmemsecdlg=new CMemSecDlg;
		mmemsecdlg->Create(CMemSecDlg::IDD);
		mmemsecdlg->ShowWindow(SW_HIDE);
	}
}
void CDlgControl::Popdomodal(DWORD set)
{
	if(swindowdlg)
	{
		swindowdlg->absolution(); 	CBIniFile::ini->ini_SetSecrityActive("FALSE");
	}

}
void CDlgControl::DlgClose()
{
	if(PopOnedlg)
		PopOnedlg->DlgClose();
	if(PopTowdlg)
		PopTowdlg->DlgClose();
	if(autodlg)
		autodlg->DlgClose();
	if(ssttingdlg)
		ssttingdlg->DlgClose();
	if(logindlg)
		logindlg->DlgClose();
	if(modifydlg)
		modifydlg->DlgClose();
	if(memorydlg)
		memorydlg->DlgClose();
	if(mmanualdlg)
		mmanualdlg->DlgClose();
	if(mmemsecdlg)
		mmemsecdlg->DlgClose();
}
void CDlgControl::DlgOneOneButClicked(DWORD flag,RECT* r)
{
	switch(flag)
	{
	case ONECLICK_EIGHT: SCardLoginChack(POPWINNAME_AUTOLOGIN,NULL);	break;
	}
}
void CDlgControl::DlgOneTwoButClicked(DWORD flag,RECT* r)
{
	switch(flag)
	{
	case POPWINNAME_ONE: SCardLoginChack(flag,NULL,TRUE);	break;
	case POPWINNAME_SSETTING: SCardLoginChack(flag,NULL,TRUE);	break;
	case POPWINNAME_CERTIFICATE: SCardLoginChack(flag,NULL);	break;
	case POPWINNAME_MEMSECURITY: SCardLoginChack(flag,NULL,TRUE);	break;
	}
}
void CDlgControl::DlgOneThreeButClicked(DWORD flag,RECT* r)
{
}
void CDlgControl::DlgOneFourButClicked(DWORD flag,RECT* r)
{
}
void CDlgControl::DlgOneFiveButClicked(DWORD flag,RECT* r)
{
}
void CDlgControl::DlgOneSixButClicked(DWORD flag,RECT* r)
{
}
void CDlgControl::AutoDlgClicked(DWORD flag,RECT* r)
{

}
void CDlgControl::SecuritySettingDlgClicked(DWORD flag,RECT* r)
{
}

void CDlgControl::LoginDlg_Main(DWORD flag, RECT* r)
{
	switch(flag)
	{
	case DLGLOGIN_MAIN_RESI:
		DlgPopupActive(POPWINNAME_SCARD_RE,r);
		break;
	case DLGLOGIN_MAIN_MODI:
		DlgPopupActive(POPWINNAME_SCARD_MO,r);
		break;
	case DLGLOGIN_MAIN_CMOPLET:	LoginComplet(); 	break;
	}
}
void CDlgControl::LoginDlg_Security(DWORD flag,RECT* r)
{
	switch(flag)
	{
	case DLGLOGIN_SECURITY_CMOPLET:
		{
			if(swindowdlg)
			{
				CBIniFile::ini->ini_SetSecrityActive("FALSE");
				swindowdlg->absolution(); 
				CStaticGDI::pMainWnd->Absolute_ActiveWindow();
			}
		}
		break;
	case DLGLOGIN_SECURITY_ABSOLUT:
		{
			if(swindowdlg)
			{
				CBIniFile::ini->ini_SetSecrityActive("FALSE");
				swindowdlg->absolution(); 
				CStaticGDI::pMainWnd->Absolute_ActiveWindow(FALSE);
			}
		}
		break;
	}	
}
void CDlgControl::Modify_resist(DWORD flag,RECT* r)
{
}
void CDlgControl::Modify_modify(DWORD flag,RECT* r)
{
}
void CDlgControl::SecurityWindow(DWORD flag,RECT* r)
{
}
void CDlgControl::MemoryControl(DWORD flag,RECT* r)
{
}
void CDlgControl::Certificate(DWORD flag,RECT* r)
{
}
void CDlgControl::MemSecurity(DWORD flag,RECT* r)
{
}
BOOL CDlgControl::SCardLoginChack(DWORD flag, RECT* r,BOOL bLogin, BOOL bPopKill)
{
	//팝업창을 모두 죽인다
	if(bPopKill)
		DlgClose();
	//플래그가 보안 세팅 팝업이 실행될때
	//창이 로그인되어야지만 뜨는 상태지만 장치를 빼었다 장착했을 때를 
	// 위해서 준비된 값이다
	if(flag==POPWINNAME_SSETTING)
	{
		if(ssttingdlg->bSetttingSecurity==TRUE)
			bLogin=FALSE;
	}
	//로그인이 되어있거나 로그인이 안되어 있어도 바로 팝업창이 실행될 수 있게 되어져 있는 상태
	if(CSmartCardInfo::cardinfo->SCLoginCheck()||bLogin==FALSE)
	{
		DlgPopupActive(flag,r);
		return TRUE;
	}
	//로그인을 먼저 설정하고 나중에 창이 뜨기 위해서 저장한다
	LoginCompletflag=flag;
	if(r)
	{
		LoginCompletRect=new RECT;
		memcpy(LoginCompletRect,r,sizeof(RECT));
	}
	DlgPopupActive(POPWINNAME_SCARDLOGINN,NULL);
	return FALSE;
}
void CDlgControl::LoginComplet()
{
	if(LoginCompletflag)
	{
		DlgPopupActive(LoginCompletflag,LoginCompletRect);
		LoginCompletflag=0;
		if(LoginCompletRect)
		{
			delete LoginCompletRect; LoginCompletRect=NULL;
		}
	}
}
void CDlgControl::DlgPopupActive(DWORD flag, RECT* r)
{
	CPoint p;
	if(r==NULL)
	{
		RECT rc;		CStaticGDI::MainWndRect(&rc);		p.SetPoint(rc.left, rc.top);
	}
	else
	{
		p.SetPoint(r->left, r->top);
	}
	switch(flag)
	{
	case POPWINNAME_ONE: if(PopOnedlg) PopOnedlg->initLoadOne(DlgOneOneButClicked,p);
		break;
	case POPWINNAME_TOW:if(PopOnedlg) PopOnedlg->initLoadTow(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_THREE:if(PopOnedlg) PopOnedlg->initLoadThree(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_FOUR:if(PopOnedlg) PopOnedlg->initLoadFour(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_FIVE:if(PopOnedlg) PopOnedlg->initLoadFive(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_SIX:if(PopOnedlg) PopOnedlg->initLoadSix(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_SCARDLOGINN: if(logindlg) logindlg->initActive_Main(LoginDlg_Main,p);
		break;
	case POPWINNAME_SCARDLOGINS: if(logindlg) 	logindlg->initActive_Security(LoginDlg_Security,p);
		break;
	case POPWINNAME_MEMORYLOGINN:
		break;
	case POPWINNAME_SCARD_RE: if(modifydlg) modifydlg->initActive_Resi(Modify_resist,p);
		break;
	case POPWINNAME_SCARD_MO: if(modifydlg) modifydlg->initActive_Modi(Modify_modify,p);
		break;
	case POPWINNAME_MEMORY_RE:
		break;
	case POPWINNAME_MEMORY_MO:
		break;
	case POPWINNAME_SSETTING: if(ssttingdlg) ssttingdlg->initActive(SecuritySettingDlgClicked,p);
		break;
	case POPWINNAME_SECURITYWINDOW: if(swindowdlg) 	swindowdlg->initActive(SecurityWindow);
		if(logindlg) logindlg->SecurityDlgClose();
		break;
	case POPWINNAME_AUTOLOGIN: if(autodlg) autodlg->initActive(AutoDlgClicked,p);
		break;
	case POPWINNAME_MEMORYCOTROL: if(memorydlg) 		memorydlg->initActive(MemoryControl,p);
		break;
	case POPWINNAME_CERTIFICATE: if(mmanualdlg) 		mmanualdlg->initActive(Certificate,p,IDS_MANUALDLGPOS_00);
		break;
	case POPWINNAME_SHORTCUT: if(PopTowdlg) 		PopTowdlg->initListLoadOne(DlgOneTwoButClicked,p);
		break;
	case POPWINNAME_MEMSECURITY:
		{
			DlgClose();
			if(mmemsecdlg)	 mmemsecdlg->initActive(MemSecurity,p);
		}
		break;
	}
}
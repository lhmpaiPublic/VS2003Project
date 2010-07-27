#include "stdAfx.h"
#include "../SmartCard/SmartCardInfo.h"
#include "Dlgcontrol.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgControl* CDlgControl::pDlgCon=NULL;
BOOL CDlgControl::bLoginDlgHatkey=FALSE;
//持失切
CDlgControl::CDlgControl(void):
LoginCompletRect(NULL),
LoginCompletflag(0)
{
}
//社瑚切
CDlgControl::~CDlgControl(void)
{
	
}
void CDlgControl::stepLoop(BYTE et)
{
}
void CDlgControl::init()
{
	pDlgCon=this;
}
void CDlgControl::reinit()
{
	
}
void CDlgControl::Popdomodal(DWORD set)
{
}
void CDlgControl::DlgClose()
{
	
}
void CDlgControl::DlgPopupActive(DWORD flag, RECT* r)
{
	
}
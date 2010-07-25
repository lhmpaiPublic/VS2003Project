#include "stdAfx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CManager* CDLGManager::Manager=NULL;
//생성자
CDLGManager::CDLGManager(void):CManager()
{
}
//소멸자
CDLGManager::~CDLGManager(void)
{
	
}
/***************초기화 함수******************************************************/
void CDLGManager::init()
{
	Manager=this;	
}
void CDLGManager::reinit()
{
}
void CDLGManager::initMenu()
{
}

/***********************진행 함수***********************************************/
void CDLGManager::step(BYTE et)
{
}
void CDLGManager::Draw()
{
}
void CDLGManager::CallDlg(char Flag)
{
	 Dlg[Flag]->ShowDlg();
}
#include "stdAfx.h"
#include "GenBase.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//생성자
CGenBase::CGenBase(void)
{
}
//소멸자
CGenBase::~CGenBase(void)
{
}
/***************초기화 함수******************************************************/
BOOL CGenBase::init()
{
	return TRUE;
}
BOOL CGenBase::reinit()
{
	return TRUE;
}
BOOL CGenBase::initMenu()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CGenBase::step(BYTE et)
{
}
void CGenBase::Draw()
{
}
BOOL CGenBase::CallFunc(UINT flag)
{
	return FALSE;
}
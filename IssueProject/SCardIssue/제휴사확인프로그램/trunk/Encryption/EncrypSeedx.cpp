
#include "stdAfx.h"
#include "EncrypSeedx.h"
#include "seedx.h"

//持失切
CEncrypSeedx::CEncrypSeedx(void)
{
}
//社瑚切
CEncrypSeedx::~CEncrypSeedx(void)
{
}
void CEncrypSeedx::init()
{
}
void CEncrypSeedx::Callfunc(UINT callfunc)
{
	switch(callfunc)
	{
	case 0:MessageBox(NULL,_T("1"),_T(""),MB_OK);
		break;
	case 1:MessageBox(NULL,_T("2"),_T(""),MB_OK);
		break;
	default:MessageBox(NULL,_T("3"),_T(""),MB_OK);
		break;
	}
}

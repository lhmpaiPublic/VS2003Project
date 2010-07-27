
#include "stdAfx.h"
#include "EncrypDES.h"
#include "DES.h"

//持失切
CEncrypDES::CEncrypDES(void)
{
}
//社瑚切
CEncrypDES::~CEncrypDES(void)
{
}
void CEncrypDES::init()
{
}
void CEncrypDES::Callfunc(UINT callfunc)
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

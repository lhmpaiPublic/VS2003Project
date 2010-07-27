// IdPassChage.cpp: implementation of the IdPassChage class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SVMassanger.h"
#include "IdPassChage.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IdPassChage::IdPassChage()
{

}

IdPassChage::~IdPassChage()
{

}

CString IdPassChage::IdPassKey(CString Url, CString id, CString pass)
{
	CString inputdata = Url + "|" + id + "|" + pass;
	                    // 아이디|패스워드|호출페이지코드명(암호화할 원본 데이타)

	m_key = encrypt(inputdata);
	return m_key;
}

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//	암호화 메서드
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=*/
CString IdPassChage::encrypt(CString param)
{
	CString result = "";
		
	for (int i=0; i < param.GetLength(); i++) {
	
		int OB = (int)param.GetAt(i);			// 각 char를 ASCII값으로 변환
		int HB = (int)(OB / 24);						// ASCII값을 16으로 나눈후 해당 몫
		int LB = OB - HB * 24;							// ASCII값을 16으로 나눈후 해당 나머지
		
		CString HC, LC;
		HC.Format("%d",HB);		
		LC.Format("%d",LB);		

		if (HB==10) HC="A";
		if (HB==11) HC="B";
		if (HB==12) HC="C";
		if (HB==13) HC="D";
		if (HB==14) HC="E";
		if (HB==15) HC="F";
		if (HB==16) HC="G";
		if (HB==17) HC="H";
		if (HB==18) HC="I";
		if (HB==19) HC="J";
		if (HB==20) HC="K";
		if (HB==21) HC="L";
		if (HB==22) HC="M";
		if (HB==23) HC="N";
		
		if (LB==10) LC="A";
		if (LB==11) LC="B";
		if (LB==12) LC="C";
		if (LB==13) LC="D";
		if (LB==14) LC="E";
		if (LB==15) LC="F"; 
		if (LB==16) LC="G";
		if (LB==17) LC="H";
		if (LB==18) LC="I";
		if (LB==19) LC="J";
		if (LB==20) LC="K";
		if (LB==21) LC="L";
		if (LB==22) LC="M";
		if (LB==23) LC="N";
		
		result = result + HC + LC;				// HB값이 10미만인 경우에는 해당값을 그대로 사용, 10이상인 경우에는 지정된 문자값으로 대체 
	}

	return result;  
}
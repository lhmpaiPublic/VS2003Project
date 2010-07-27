
#include "StdAfx.h"
#include "staticSmartCard.h"

//메니지 시작--------------------------------------------------------------------------
BYTE CStaticSmartCard::Mang_Root[]={0x00,0xA4, 0x04, 0x00, 0x07, 0xD4, 0x10, 0x65, 0x11, 0x93, 0x54, 0x50};
CString CStaticSmartCard::Mang_Roots="00A4040007D4106511935450";

BYTE CStaticSmartCard::Mang_Confirm[]={0x00, 0x20, 0x00, 0x81, 0x08};
CString CStaticSmartCard::Mang_Confirms="0020008108";

BYTE CStaticSmartCard::Mang_Save[]={0x90, 0x24, 0x01, 0x01, 0x08};
CString CStaticSmartCard::Mang_Saves="90EA008108";

// 칩 정보 데이타 정보 가지고온다
CString CStaticSmartCard::Mang_Chipnums="00CA001108";
// 버전을 가지고 온다
CString CStaticSmartCard::Mang_AppVersions="00CA002102";
//스마트카드 메니지 정보를 가지고 온다
CString CStaticSmartCard::Mang_Info="00B0810011";
//오토로그인 pass, id 가지고 올때
CString CStaticSmartCard::Mang_AutoLoginGet="00B2011434";
//오토로그인 pass, id 저장할때
CString CStaticSmartCard::Mang_AutoLoginSave="00DC0114347032";
//메니지 끝-----------------------------------------------------------------------------------------

//공인인증서 1 시작--------------------------------------------------
CString CStaticSmartCard::CertiK_Roots="00A4040007D4106509900030";
CString CStaticSmartCard::CertiK_Confirms="0020000108";
CString CStaticSmartCard::CertiK_Saves="9024010108";
//공인증서 1 끝-------------------------------------------------------

//공인증서2 시작--------------------------------------------------------
CString CStaticSmartCard::CertiS_Roots="00A4040007D4106509900040";
CString CStaticSmartCard::CertiS_Confirms="0020000108";
CString CStaticSmartCard::CertiS_Saves="9024010108";
//공인증서2 끝---------------------------------------------------------

//pssworld NULL확인 용
CString CStaticSmartCard::Pass_NULL="00000000";
//--------------------------------------------------------------
//|
//|char를 hex로 변환(입력받은 값이다, apdu아님)
//|
//---------------------------------------------------------------
BOOL CStaticSmartCard::Changcharbyhex(CString pass, CString& repass)
{
	CString temp;
	if(repass.GetLength())
		repass="";
	char *a = pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%02X", a[i]);
		repass += temp;
	}
	if(pass.GetLength()==(repass.GetLength()/2))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|카드로 부터 받은 데이타를 변환 한다(0x00~0xFF까지 이므로 스트링형으로 변환해서 판단한다)
//|
//---------------------------------------------------------------
BOOL CStaticSmartCard::ChangBytebyhex(BYTE* pass, DWORD len,  CString& repass)
{
	CString temp;
	for( int i = 0; i < (int)len; i++ )
	{
		temp.Format("%02X", pass[i]);
		repass += temp;
	}
	if(len==(repass.GetLength()/2))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스트링을 BYTE형으로 변환 넘겨준다
//|
//---------------------------------------------------------------
void CStaticSmartCard::ChangStringtoChar(CString pass, char repass[])
{
	 DWORD len=pass.GetLength(); 
	for( int i = 0; i < (int)len; i++ )
	{
		repass[i]=(char)pass.GetAt(i);
	}
}
//--------------------------------------------------------------
//|
//|스트링2바이트의값을 BYTE핵사 값으로 변환한다
//|
//---------------------------------------------------------------
int  CStaticSmartCard::ChangeHexCord(CString data, BYTE hex[])
{
	BYTE buffer[MAX_HEXSTRING];
	int dwtransLen=data.GetLength()/2;
	for(int i = 0 ; i < dwtransLen ; i++ )
	{
		buffer[i] = (((BYTE)data.GetAt(i*2)) & 0x0F) << 4;

		if( (BYTE)data.GetAt(i*2) > 0x39 )
			buffer[i] += 0x90;

		buffer[i] |= ((BYTE)data.GetAt(i*2+1)) & 0x0F;

		if( (BYTE)data.GetAt(i*2+1) > 0x39 )
			buffer[i] += 0x09;
	}
	memcpy(hex,buffer,MAX_HEXSTRING);
	return dwtransLen;
}
//--------------------------------------------------------------
//|
//|받은 데이타가 정상인가를 판단하는 코드 분석함수
//|
//---------------------------------------------------------------
BOOL CStaticSmartCard::Normality(CString cord)
{
	if(cord=="9000")
	{
		return TRUE;
	}
	else
	{
		CString data61=cord.Left(2);
		if(data61=="61")
			return TRUE;		
	}
	return FALSE;
}
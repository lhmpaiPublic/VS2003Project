
#include "StdAfx.h"
#include "SmartCardApdu.h"
#include "SmartCardControl.h"
#include "staticSmartCard.h"
#include "SmartCardInfo.h"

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
		{
			CString  recvdata = "";
			CString apducord=_SCAPDU::APDUFind_61XX+cord.Right(2);
			_SFILE::logfile("12037_%s",apducord);
			if(CSmartCardInfo::cardinfo->mSmartCard->CommandT0(apducord, recvdata))
			{
				_SFILE::logfile("12038_%s",recvdata);
			}
			return TRUE;
		}
	}
	_SFILE::logfile("12026_%s",cord);
	return FALSE;
}
// CSmartCardControl.cpp: implementation of the CSmartCardControl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SmartCardControl.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
//--------------------------------------------------------------
//|
//|전역변수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------

CSmartCardControl::CSmartCardControl():
hContextHandle(NULL),
hCardHandle(NULL)
{
	AQ20ASCardList.clear();
	M350SCardList.clear();
}
void CSmartCardControl::ReleaseinitHandle(void)
{
	if(hContextHandle)
	{
		SCardReleaseContext(hContextHandle);	hContextHandle=NULL;
	}
}
void CSmartCardControl::ReleaseCardHandle(void)
{
	if(hCardHandle)
	{
		SCardDisconnect(hCardHandle, SCARD_RESET_CARD);	hCardHandle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|복사생성자
//|
//---------------------------------------------------------------
CSmartCardControl::CSmartCardControl(CSmartCardControl &v):
hContextHandle(NULL),
hCardHandle(NULL)
{
	memcpy(this,&v,sizeof(CSmartCardControl));
	AQ20ASCardList.clear();
	M350SCardList.clear();
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSmartCardControl::~CSmartCardControl()
{
	ReleaseinitHandle();
}
bool CSmartCardControl::SCardinit()
{
	long  lResult=0 ;
	lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);
	if( SCARD_S_SUCCESS != lResult )
	{
		MessageBox(NULL,"스마트카드 초기화 실패", "스마트카드",MB_OK);
		return false;
	}
	return true;
}

BOOL CSmartCardControl::GetSCardList()
{
	AQ20ASCardList.clear();
	M350SCardList.clear();
	long  lResult=0 ;
	char bReaderListBuffer[ONEKBYTE_BUF];
	unsigned long dwReaderListLength ;
	dwReaderListLength = sizeof(bReaderListBuffer);
	memset((char*)bReaderListBuffer, 0x00, dwReaderListLength );	
	lResult = SCardListReaders(hContextHandle, NULL, (char*)bReaderListBuffer, &dwReaderListLength);
	if(lResult == SCARD_S_SUCCESS)
	{
		GetAnyQReaderList(bReaderListBuffer,dwReaderListLength);
		size_t aqt=AQ20ASCardList.size();size_t m3t=M350SCardList.size();
		_SFILE::logfile("AQ20A갯수:%d,M350갯수:%d",aqt,m3t);
		if(aqt||m3t)
			return true;
	}
	return false;
}
//--------------------------------------------------------------
//|
//|리더리스트 저장함수
//|
//---------------------------------------------------------------
void CSmartCardControl::GetAnyQReaderList(char* bReaderListBuffer, DWORD dwReaderListLength)
{
	char buf[MAX_PATH];
	int count = 0;
	int len=0;
	while(count < (int)dwReaderListLength-1)
	{
		memset(buf,0,MAX_PATH);
		len=(int)strlen((char*)bReaderListBuffer+count)+1;
		memcpy(buf ,(char*)( bReaderListBuffer + count),len);
		count = count + len;
		if(FindAQ20AOnly(buf))
			AQ20ASCardList.push_back(buf);
		else if(AnyQuitousScardList(buf))
			M350SCardList.push_back(buf);

	}
}
//--------------------------------------------------------------
//|
//|AQ20A카드 Only 리스트 넘버를 넘긴다
//|
//---------------------------------------------------------------
BOOL CSmartCardControl::FindAQ20AOnly(CString card)
{
	if(card.Left(43) == "USB Smart Card Reader (AnyQuitous Co.,Ltd.)")
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|AnyQuitios 카드 읽기
//|
//---------------------------------------------------------------
int CSmartCardControl::AnyQuitousScardList(CString List)
{
	if(List.Left(33) == "GENERIC2KXP USB Smart Card Reader")
	{
		CBIniFile::ini->ini_driverupdate("M350");
		return TRUE;
	}
	else if(List.Left(29) == "Generic Usb Smart Card Reader")
	{
		CBIniFile::ini->ini_driverupdate("M350");
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수 T0통신
//|
//---------------------------------------------------------------
BOOL CSmartCardControl::CommandT0(CString apdu, CString& recv)
{
	BYTE sendbuffer[MAX_HEXSTRING];
	recv="";
	CString str1;
	DWORD dwtransLen = CStaticSmartCard::ChangeHexCord(apdu,sendbuffer);
	BYTE Req[MAX_RECVDATA];
	DWORD dwReqLen = CommandT0(sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	if(dwReqLen)
	{
		CStaticSmartCard::ChangBytebyhex(Req,dwReqLen, recv);
		if(CStaticSmartCard::Normality(recv.Right(4)))
		{
			_SFILE::logfile("12050_%s",apdu);
			return TRUE;
		}
	}
	_SFILE::logfile("12036_%s",apdu);
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지고 온다 T1통신 함수
//|
//---------------------------------------------------------------
/*
BOOL CSmartCardControl::CommandT1(CString apdu, CString& recv)
{
	BYTE sendbuffer[100];

	recv="";
	CString str1;
	DWORD dwtransLen = ChangeHexCord(apdu,sendbuffer);
	BYTE Req[MAX_RECVDATA];
	DWORD dwReqLen = CommandT1(sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	if(dwReqLen)
	{
		for(int i = 0 ; i < (int)dwReqLen ; i++ )
		{
			str1.Format("%02X",Req[i]);		recv += str1;
		}
	}
	else
	{
		return FALSE;
	}
	return TRUE;
}*/
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수
//|
//---------------------------------------------------------------
int  CSmartCardControl::CommandT0(LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len)
{
	if(hCardHandle)
	{
		BYTE buffer[256];
		DWORD RecvLen = sizeof(buffer);
		long  lResult=0 ;
		memset(buffer,0x00,RecvLen);

		lResult = SCardTransmit(hCardHandle, SCARD_PCI_T0, sendbuffer, dwtransLen, NULL, (LPBYTE)buffer, &RecvLen);
		if( lResult == SCARD_S_SUCCESS )
		{
			memcpy(recvbuffer,buffer, len);
			return RecvLen;
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수
//|
//---------------------------------------------------------------

int  CSmartCardControl::CommandT1(LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len)
{
	if(hCardHandle)
	{
		BYTE buffer[256];
		DWORD RecvLen = sizeof(buffer);
		long  lResult=0 ;
		memset(buffer,0x00,RecvLen);

		lResult = SCardTransmit(hCardHandle, SCARD_PCI_T1, sendbuffer, dwtransLen, NULL, (LPBYTE)buffer, &RecvLen);
		if( lResult == SCARD_S_SUCCESS )
		{
			memcpy(recvbuffer,buffer, len);
			return RecvLen;
		}
	}
	return 0;
}

//--------------------------------------------------------------
//|
//|첫번째 AQ20A과 연결을 맺는다
//|
//---------------------------------------------------------------
bool CSmartCardControl::AQ20AOnlyConnect()
{
	size_t siz;
	if(siz = AQ20ASCardList.size())
	{
		long lResult;
		DWORD ActiveProtocol;
		lResult = SCardConnect(hContextHandle, AQ20ASCardList[0], SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0|SCARD_PROTOCOL_T1, &hCardHandle, &ActiveProtocol);
		if(lResult == SCARD_S_SUCCESS)
		{
			if(hCardHandle)
				return true;
		}
	}
	return false;
}
//--------------------------------------------------------------
//|
//|첫번째 M350과 연결을 맺는다
//|
//---------------------------------------------------------------
bool CSmartCardControl::M350OnlyConnect()
{
	if(M350SCardList.size())
	{
		long lResult;
		DWORD ActiveProtocol;
		lResult = SCardConnect(hContextHandle, M350SCardList[0], SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0|SCARD_PROTOCOL_T1, &hCardHandle, &ActiveProtocol);
		if(lResult == SCARD_S_SUCCESS)
		{
			if(hCardHandle)
				return true;
		}
	}
	return false;
}
//--------------------------------------------------------------
//|
//|스마트카드 스테이터스 확인
//|
//---------------------------------------------------------------
int CSmartCardControl::AQ20AStatus()
{
	LONG result;
	DWORD state;
	DWORD dummy;
	DWORD ATRLength=ATR_LEN;
	TCHAR readerNameTemp[SC_READER_NAME_LEN];
	DWORD readerNameTempLength = SC_READER_NAME_LEN;

	result = SCardStatus(hCardHandle, readerNameTemp, &readerNameTempLength, &state, &dummy, ATR, &ATRLength);
	if ( SCARD_S_SUCCESS != result ) 
	{	
		_SFILE::logfile("12007_0x%x",result);
		return -1;
	}
	CString	str_atr;
	switch(state)
	{
	case SCARD_ABSENT:
		_SFILE::logfile("12009");
		break;
	case SCARD_PRESENT: 
		_SFILE::logfile("12010");
		break;
	case SCARD_SWALLOWED:
		_SFILE::logfile("12011");
		break;
	case SCARD_POWERED:
		_SFILE::logfile("12012");
		break;
	case SCARD_NEGOTIABLE:
		_SFILE::logfile("12013");
		break;
	case SCARD_SPECIFIC :
		_SFILE::logfile("12014");
		break;
	}

	switch(dummy)
	{
	case SCARD_PROTOCOL_T0:
		_SFILE::logfile("12015");
		break;
	case SCARD_PROTOCOL_T1:
		_SFILE::logfile("12016");
		break;
	case SCARD_PROTOCOL_RAW:
		_SFILE::logfile("12017");
		break;
	}
	str_atr = _STRING::Changbytetohex(ATR, ATRLength);
	_SFILE::logfile("12008_%s", str_atr);
	return 0;
}
SMARCARDCHECK CSmartCardControl::CheckSCardValid()
{
	LONG result;
	DWORD state;
	DWORD dummy;
	DWORD ATRLength=ATR_LEN;
	DWORD readerNameLength = SC_READER_NAME_LEN;
	result = SCardStatus(hCardHandle, readerName, &readerNameLength, &state, &dummy, ATR, &ATRLength);
	if (SCARD_S_SUCCESS == result ) 
	{	
		if(state==SCARD_SPECIFIC)
			return SCARD_VALED;

	}
	return SCARD_INVALED;
};
SMARCARDCHECK CSmartCardControl::ConnectSmartCard()
{
	if(AQ20AOnlyConnect())
	{
		return SCARD_AQ20A;
	}
	else if(M350OnlyConnect())
	{
		return SCARD_M350;
	}
	return SCARD_INVALED;
};
//스마트카드 서비스 상태에 따른 이벤트
//SCardAccessStartedEvent();
//SCardReleaseStartedEvent()
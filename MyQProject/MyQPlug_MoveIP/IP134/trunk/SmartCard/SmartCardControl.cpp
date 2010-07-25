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
}
void CSmartCardControl::initMembervalue()
{
	if(hCardHandle)
	{
		SCardDisconnect(hCardHandle, SCARD_LEAVE_CARD);
		hCardHandle=NULL;
	}
	if(hContextHandle)
	{
		SCardReleaseContext(hContextHandle);
		hContextHandle=NULL;
	}
	listcont=0;
	connectcardnum=-1;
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
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSmartCardControl::~CSmartCardControl()
{
	initMembervalue();
	_SFILE::logfile("12001");
}
bool CSmartCardControl::SCardOpen()
{
	initMembervalue();
	long  lResult=0 ;
	//long lResult2=0;
	// Establish Context
	lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);
	if( SCARD_S_SUCCESS != lResult )
	{
		_SFILE::logfile("12002_%d",lResult);
		return false;
	}
	static unsigned char bReaderListBuffer[ONEKBYTE_BUF];
	unsigned long dwReaderListLength ;
	// Get List of PC/SC smart card reader
	dwReaderListLength = sizeof(bReaderListBuffer);
	memset((char*)bReaderListBuffer, 0x00, dwReaderListLength );	
	lResult = SCardListReaders(hContextHandle, NULL, (char*)bReaderListBuffer, &dwReaderListLength);
	if(lResult == SCARD_S_SUCCESS)
	{
		GetReaderList(bReaderListBuffer,dwReaderListLength);
		return true;
	}
	_SFILE::logfile("12003_%d",lResult);
	if(hContextHandle)
		SCardReleaseContext(hContextHandle);
	hContextHandle=NULL;
	///////////////////////////////// TPlus Insert Existence ////////////////////////////////////
	return false;
}
//--------------------------------------------------------------
//|
//|AnyQuitios 카드 리스트 넘버를 넘긴다
//|
//---------------------------------------------------------------
int CSmartCardControl::FirstAQ20ACardNum()
{
	CString List="";
	connectcardnum=-1;
	if(listcont>0)
	{
		for(int y = 0 ; y < listcont ;y++)
		{
			List = m_ReaderList[y];
			if(List.Left(43) == "USB Smart Card Reader (AnyQuitous Co.,Ltd.)")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("AQ20A");
				_SFILE::logfile("12004");
				break;
			}
			else if(List.Left(33) == "GENERIC2KXP USB Smart Card Reader")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("M350");
				_SFILE::logfile("12005");
				break;
			}
			else if(List.Left(29) == "Generic Usb Smart Card Reader")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("M350");
				_SFILE::logfile("12006");
				break;
			}
		}
	}
	return connectcardnum;
}

//--------------------------------------------------------------
//|
//|리더리스트 저장함수
//|
//---------------------------------------------------------------
void CSmartCardControl::GetReaderList(BYTE* bReaderListBuffer,unsigned long dwReaderListLength)
{
	//wcslen()
	int i = 0;
	int len;
	memset(m_ReaderList,0,sizeof(m_ReaderList));
	while(i < (int)dwReaderListLength-1)
	{
		len=(int)strlen((char*)bReaderListBuffer+i)+1;
		memcpy(m_ReaderList[listcont++] ,(char*)( bReaderListBuffer + i),len);
		i = i + len;
		if(listcont>=MAXCONT)
			break;
	}
}

//--------------------------------------------------------------
//|
//|첫번째 Anyq 스마트카드 접속
//|
//---------------------------------------------------------------
bool CSmartCardControl::Connect()
{
	if(FirstAQ20ACardNum()!=-1)
	{
		char cReaderName[64];
		long  lResult=0 ;
		memset(cReaderName, 0x00, sizeof(cReaderName));

		// Get Name of Current Smart Card Reader
		unsigned long ReaderLength;
		static DWORD ActiveProtocol=0;
		ReaderLength = (unsigned long)strlen(m_ReaderList[connectcardnum]);

		memcpy(cReaderName,m_ReaderList[connectcardnum],ReaderLength);
		lResult = SCardConnect(hContextHandle, cReaderName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0|SCARD_PROTOCOL_T1, &hCardHandle, &ActiveProtocol);
		if(lResult == SCARD_S_SUCCESS)
		{
			if(hCardHandle)
				return true;
		}
	}
	initMembervalue();
	return false;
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
//|첫번째 AQ20A과 연결을 맺는다 , 재 연결 시도
//|
//---------------------------------------------------------------
bool CSmartCardControl::AQ20AOnlyConnect()
{
	if(AQ20ACardOnlyNum()!=-1)
	{
		char cReaderName[64];
		long  lResult=0 ;
		memset(cReaderName, 0x00, sizeof(cReaderName));

		// Get Name of Current Smart Card Reader
		unsigned long ReaderLength;
		static DWORD ActiveProtocol=0;
		ReaderLength = (unsigned long)strlen(m_ReaderList[connectcardnum]);

		memcpy(cReaderName,m_ReaderList[connectcardnum],ReaderLength);
		lResult = SCardConnect(hContextHandle, cReaderName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0|SCARD_PROTOCOL_T1, &hCardHandle, &ActiveProtocol);
		if(lResult == SCARD_S_SUCCESS)
		{
			if(hCardHandle)
				return true;
		}
	}
	initMembervalue();
	return false;
}
//--------------------------------------------------------------
//|
//|AQ20A카드 Only 리스트 넘버를 넘긴다
//|
//---------------------------------------------------------------
int CSmartCardControl::AQ20ACardOnlyNum()
{
	CString List="";
	connectcardnum=-1;
	if(listcont>0)
	{
		for(int y = 0 ; y < listcont ;y++)
		{
			List = m_ReaderList[y];
			if(List.Left(43) == "USB Smart Card Reader (AnyQuitous Co.,Ltd.)")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("AQ20A");
				_SFILE::logfile("12004");
				break;
			}
		}
	}
	return connectcardnum;
}
//--------------------------------------------------------------
//|
//|스마트카드 스테이터스 확인
//|
//---------------------------------------------------------------
#define  SC_READER_NAME_LEN 1024
#define  ATR_LEN			64
#define  BUF_SIZE			512
int CSmartCardControl::AQ20AStatus()
{
	LONG result;
	DWORD state;
	DWORD dummy;
	BYTE ATR[ATR_LEN];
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
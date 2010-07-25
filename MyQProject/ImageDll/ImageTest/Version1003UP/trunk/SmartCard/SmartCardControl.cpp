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
}
bool CSmartCardControl::SCardOpen()
{
	initMembervalue();
	long  lResult=0 ;
	// Establish Context
	lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);
	if( SCARD_S_SUCCESS != lResult )
	{
		_SFILE::logfile("컨텍스트 실패");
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
	_SFILE::logfile("연결된 스마트카드 열거 실패");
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
				_SFILE::logfile("AQ20A드라이버 작동");
				break;
			}
			else if(List.Left(33) == "GENERIC2KXP USB Smart Card Reader")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("M350");
				_SFILE::logfile("M350드라이버 작동");
				break;
			}
			else if(List.Left(29) == "Generic Usb Smart Card Reader")
			{
				connectcardnum = y;
				CBIniFile::ini->ini_driverupdate("M350");
				_SFILE::logfile("M350드라이버 작동");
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
		lResult = SCardConnect(hContextHandle, cReaderName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0, &hCardHandle, &ActiveProtocol);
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
			return TRUE;
	}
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
/*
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
*/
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
		lResult = SCardConnect(hContextHandle, cReaderName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0, &hCardHandle, &ActiveProtocol);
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
				_SFILE::logfile("AQ20A드라이버 작동");
				break;
			}
		}
	}
	return connectcardnum;
}
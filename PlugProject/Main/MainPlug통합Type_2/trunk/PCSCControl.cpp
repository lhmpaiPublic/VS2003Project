// PCSCControl.cpp: implementation of the PCSCControl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PCSCControl.h"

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
static unsigned char bReaderListBuffer[1024];
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------

PCSCControl::PCSCControl():
ReaderExistence(-1),
m_bOpen(0),
iList(0),
m_bAnyQCard(0),
hContextHandle(NULL),
hCardHandle(NULL)
{
	ZeroMemory(RecvByteData,sizeof(RecvByteData));
	RecvstringData="";
}
//--------------------------------------------------------------
//|
//|복사생성자
//|
//---------------------------------------------------------------
PCSCControl::PCSCControl(PCSCControl &v)
{
	memcpy(this,&v,sizeof(PCSCControl));
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
PCSCControl::~PCSCControl()
{
	PCSCClose();
}
bool PCSCControl::PCSCOpen()
{
	long  lResult=0 ;
	bool bOpen=false;
	m_bAnyQCard=FALSE;
	ReaderExistence = -1;
	// Establish Context
	lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);

	unsigned long dwReaderListLength ;
	// Get List of PC/SC smart card reader
	dwReaderListLength = sizeof(bReaderListBuffer);
	memset((char*)bReaderListBuffer, 0x00, dwReaderListLength );	
	lResult = SCardListReaders(hContextHandle, NULL, (char*)bReaderListBuffer, &dwReaderListLength);
	if(lResult == SCARD_S_SUCCESS)
	{
		GetReaderList(bReaderListBuffer,dwReaderListLength);
		CString List = "";

		///////////////////////////////// TPlus Insert Existence ////////////////////////////////////
		if(0 < iList)
		{
			for(int y = 0 ; y < iList ;y++)
			{
				List = m_ReaderList[y];
				if(List.Left(33) == "GENERIC2KXP USB Smart Card Reader")
					ReaderExistence = y;
				else if(List.Left(29) == "Generic Usb Smart Card Reader")
					ReaderExistence = y;
				else if(List.Left(33) == "Philips Semiconductors JCOP41V221")
					ReaderExistence = y;
				else if(List.Left(43) == "USB Smart Card Reader (AnyQuitous Co.,Ltd.)")
					ReaderExistence = y;
				if(ReaderExistence != -1)
					break;
			}
			if(ReaderExistence != -1)
			{
				m_bAnyQCard=TRUE; bOpen=TRUE;
			}
		}
		///////////////////////////////// TPlus Insert Existence ////////////////////////////////////
	}
	return bOpen;
}
//--------------------------------------------------------------
//|
//|리더리스트 저장함수
//|
//---------------------------------------------------------------
void PCSCControl::GetReaderList(BYTE* bReaderListBuffer,unsigned long dwReaderListLength)
{
	iList = 0;
	int i = 0;
	int len;
	while(i < (int)dwReaderListLength-1)
	{
		len=strlen((char*)bReaderListBuffer+i);
		m_ReaderList[iList++] = bReaderListBuffer + i;
		i = i + len + 1;
	}
}
//--------------------------------------------------------------
//|
//|Anqy 스마트카드가 있는가를 알수 있는 함수
//|
//---------------------------------------------------------------
BOOL PCSCControl::bOpen(BYTE card)
{
	BOOL b=FALSE;
	switch(card)
	{
	case 0:		b= m_bAnyQCard;		break;
	case 1:		b=m_bOpen;		break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|스마트 카드가  AnyQuitous (2.3.1)드라이버를 사용하는가
//|
//---------------------------------------------------------------
BOOL PCSCControl::GetConnectSmartCard()
{
	CString RList=m_ReaderList[ReaderExistence];
	CString getnaem=RList.Mid(23,10);
	if(getnaem=="AnyQuitous")
		return TRUE;
	else
		return FALSE;
}
//--------------------------------------------------------------
//|
//|첫번째 Anyq 스마트카드 접속
//|
//---------------------------------------------------------------
bool PCSCControl::Connect(int i)
{
	if(ReaderExistence==-1)
	{
		m_bOpen=FALSE;		return m_bOpen;
	}
	char cReaderName[64];
	long  lResult=0 ;
	memset(cReaderName, 0x00, sizeof(cReaderName));

	// Get Name of Current Smart Card Reader
	unsigned long ReaderLength;
	static DWORD ActiveProtocol=0;
	ReaderLength = strlen((char*)m_ReaderList[ReaderExistence]);

	memcpy(cReaderName,m_ReaderList[ReaderExistence],ReaderLength);
	lResult = SCardConnect(hContextHandle, cReaderName, SCARD_SHARE_SHARED,\
		SCARD_PROTOCOL_T0, &hCardHandle, &ActiveProtocol);

	if(lResult == SCARD_S_SUCCESS)
	{
		m_bOpen=TRUE; 
	}
	else
	{
		m_bOpen=FALSE; 
	}
	return m_bOpen;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수
//|
//---------------------------------------------------------------
CString PCSCControl::Command(CString apdu)
{
	BYTE sendbuffer[100];
	CString str1;

	// 짝수가 아니면 오류
	DWORD dwtransLen;
	RecvstringData="";
	for( dwtransLen = 0 ; dwtransLen < (DWORD)apdu.GetLength() / 2 ; dwtransLen++ )
	{
		sendbuffer[dwtransLen] = (((BYTE)apdu.GetAt(dwtransLen*2)) & 0x0F) << 4;

		if( (BYTE)apdu.GetAt(dwtransLen*2) > 0x39 )
			sendbuffer[dwtransLen] += 0x90;
		
		sendbuffer[dwtransLen] |= ((BYTE)apdu.GetAt(dwtransLen*2+1)) & 0x0F;

		if( (BYTE)apdu.GetAt(dwtransLen*2+1) > 0x39 )
			sendbuffer[dwtransLen] += 0x09;
	}

	BYTE Req[255];
	DWORD dwReqLen = sizeof(Req);
	long  lResult=0 ;
	memset(Req,0x00,dwReqLen);
	lResult = SCardTransmit(hCardHandle, SCARD_PCI_T0, sendbuffer, dwtransLen, NULL, (LPBYTE)Req, &dwReqLen);
	/*if(lResult != SCARD_S_SUCCESS)
		lResult = SCardTransmit(hCardHandle, SCARD_PCI_T1, sendbuffer, dwtransLen, NULL, (LPBYTE)Req, &dwReqLen);*/
	if( lResult == SCARD_S_SUCCESS )
	{
		for(int i = 0 ; i < (int)dwReqLen ; i++ )
		{
			str1.Format("%02X",Req[i]);		RecvstringData += str1;
		}
	}
	else if(lResult == ERROR_INVALID_HANDLE)
	{
		RecvstringData="";
	}
	Normality(RecvstringData);
	return RecvstringData;
}
//--------------------------------------------------------------
//|
//|받은 데이타가 정상인가를 판단하는 코드 분석함수
//|
//---------------------------------------------------------------
BOOL PCSCControl::Normality(CString& cord)
{
	CString data61=cord.Left(2);
	if(data61=="61")
	{
		cord = "9000";
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트 카드를 접속한 카드를 끊는다
//|
//---------------------------------------------------------------
bool PCSCControl::PCSCClose()
{
	if(!m_bOpen)
		return false;
	long  lResult=0 ;
	lResult = SCardDisconnect(hCardHandle, SCARD_LEAVE_CARD);
	if(lResult == SCARD_S_SUCCESS)
	{
		m_bOpen = FALSE; m_bAnyQCard=FALSE;	return TRUE;
	}
	else
	{
		return FALSE;
	}
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수
//|
//---------------------------------------------------------------
LPBYTE PCSCControl::Command(LPBYTE sendbuffer,unsigned long dwtransLen)
{
	RecvLen = sizeof(RecvByteData);
	long  lResult=0 ;
	memset(RecvByteData,0x00,RecvLen);

	lResult = SCardTransmit(hCardHandle, SCARD_PCI_T0, sendbuffer, dwtransLen, NULL, (LPBYTE)RecvByteData, &RecvLen);

	/*if(lResult != SCARD_S_SUCCESS)
		lResult = SCardTransmit(hCardHandle, SCARD_PCI_T1, sendbuffer, dwtransLen, NULL, (LPBYTE)m_bRecvData, &dwReqLen);*/

	if( lResult == SCARD_S_SUCCESS )
	{
		return RecvByteData;
	}
	return RecvByteData;
}
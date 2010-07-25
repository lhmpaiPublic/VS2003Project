// CSmartCardControl.cpp: implementation of the CSmartCardControl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SmartCardControl.h"
#include "../MyHelpClass/AQDeviceInfo.h"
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
#define  AQ20AREADER	"USB Smart Card Reader (AnyQuitous Co.,Ltd.)"
#define  M350READER1	"GENERIC2KXP USB Smart Card Reader"
#define  M350READER2	"Generic Usb Smart Card Reader"
CSmartCardControl::CSmartCardControl():
hContextHandle(NULL),
hCardHandle(NULL)
{
}
void CSmartCardControl::ReleaseinitHandle(void)
{
	if(hContextHandle)
	{
		SCardReleaseContext(hContextHandle);	hContextHandle=NULL;
		_SFILE::logfile("Context 해제");
	}
}
void CSmartCardControl::ReleaseCardHandle(void)
{
	if(hCardHandle)
	{
		SCardDisconnect(hCardHandle, SCARD_RESET_CARD);	hCardHandle=NULL;
		_SFILE::logfile("카드핸들 해제");
	}
	ReleaseinitHandle();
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
	ReleaseCardHandle();
}
//--------------------------------------------------------------
//|
//|스마트카드 리더를 검색할 준비를 한다
//|
//---------------------------------------------------------------
bool CSmartCardControl::SCardinit()
{
	if(hContextHandle==NULL)
	{
		long  lResult=0 ;
		lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);
		if( SCARD_S_SUCCESS != lResult )
		{
			MessageBox(NULL,"스마트카드 초기화 실패", "스마트카드",MB_OK);
			return false;
		}
		if(hContextHandle)
			_SFILE::logfile("스마트카드 Context 핸들 생성 성공");
		else
			_SFILE::logfile("스마트카드 Context 핸들 생성 실패");
	}
	else
		_SFILE::logfile("이미 context 생성되어 있음");
	return true;
}
//--------------------------------------------------------------
//|
//|스마트카드 리스트 탐색
//|
//---------------------------------------------------------------
BOOL CSmartCardControl::GetSCardList()
{
	strList SCardList;
	SCardList.clear();
	if(SCardinit())
	{
		long  lResult=0 ;
		char bReaderListBuffer[ONEKBYTE_BUF];
		unsigned long dwReaderListLength ;
		dwReaderListLength = sizeof(bReaderListBuffer);
		memset((char*)bReaderListBuffer, 0x00, dwReaderListLength );	
		lResult = SCardListReaders(hContextHandle, NULL, (char*)bReaderListBuffer, &dwReaderListLength);
		if(lResult == SCARD_S_SUCCESS)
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
				if(FindAnyQuitousReader(buf))
					SCardList.push_back(buf);
			}
		}
	}
	ReleaseinitHandle();
	if(_AQDEFO::SmartCardSetting(SCardList))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|애니쿼터스 스마트카드 리더 이름 체크
//|
//---------------------------------------------------------------
BOOL CSmartCardControl::FindAnyQuitousReader(CString cardReader)
{
	if(cardReader.Left(43) == AQ20AREADER)
		return TRUE;
	else if(cardReader.Left(33) == M350READER1)
		return TRUE;
	else if(cardReader.Left(29) == M350READER2)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|첫번째 AnyQuitus 스마트카드와 연결을 맺는다 AQ20A, M350
//|
//---------------------------------------------------------------
SMARCARDCHECK CSmartCardControl::ScardConnect()
{
	CString ScardName = _AQDEFO::SCardConnectName();
	if(ScardName.GetLength())
	{
		if(SCardinit())
		{
			long lResult;
			DWORD ActiveProtocol;
			lResult = SCardConnect(hContextHandle, ScardName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0, &hCardHandle, &ActiveProtocol);
			if(lResult == SCARD_S_SUCCESS)
			{
				if(hCardHandle)
				{
					if(ScardName.Left(43) == AQ20AREADER)
						return SCARD_AQ20A;
					else 
						return SCARD_M350;
				}
			}
		}
	}
	return SCARD_INVALED;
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
//|스마트카드 스테이터스 확인
//|
//---------------------------------------------------------------
/*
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
	else if(hCardHandle == NULL)
	{
		return SCARD_VALEDMESSAGE;
	}
	ReleaseCardHandle();
	return SCARD_INVALED;
};
*/
/*
void CSmartCardControl::SCardStatusChange(LPCSTR rederName)
{
	LONG result;
	DWORD check = 0;
	SCARD_READERSTATE	readerstate;
	memset(&readerstate,NULL, sizeof(SCARD_READERSTATE));
	readerstate.szReader = rederName;
	HANDLE Event = CreateEvent(NULL, FALSE, FALSE, NULL);
	while(true)
	{
		result = SCardGetStatusChange(hContextHandle, 200,&readerstate,1);
		if (SCARD_S_SUCCESS == result ) 
		{	
			check = (readerstate.dwEventState & 0xF0);
			if(check & SCARD_STATE_PRESENT)
			{
				_SFILE::logfile("값이 유효하다:%p",readerstate.dwEventState);
				WaitForSingleObject(Event,1000);
				_SFILE::logfile("",readerstate.);
			}
			else if(check & SCARD_STATE_EMPTY)
			{
				_SFILE::logfile("비었다:%p",readerstate.dwEventState);
			}
		}
	}
};
*/
//스마트카드 서비스 상태에 따른 이벤트
//SCardAccessStartedEvent();
//SCardReleaseStartedEvent()
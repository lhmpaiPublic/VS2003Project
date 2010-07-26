
#include "stdAfx.h"
#include "SCardinfo.h"
#include "SCardCommunit.h"
#include "SmartCardApdu.h"

#pragma comment(lib, "winscard.lib")
#define  MAX_HEXSTRING  256
#define  MAX_RECVDATA	255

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
#define  AQ20AREADER	_T("USB Smart Card Reader (AnyQuitous Co.,Ltd.)")
#define  AQ20AREADERNXP	_T("NXP Semiconductors JCOP41V231")
#define  AQ20AREADEROME	_T("OMNIKEY CardMan 5x21-CL")
#define  M350READER1	_T("GENERIC2KXP USB Smart Card Reader")
#define  M350READER2	_T("Generic Usb Smart Card Reader")
CSCardCommunit::CSCardCommunit():
hContextHandle(NULL)
{
}
void CSCardCommunit::ReleaseinitHandle(void)
{
	if(hContextHandle)
	{
		SCardReleaseContext(hContextHandle);	hContextHandle=NULL;
	}
}
//--------------------------------------------------------------
//|
//|복사생성자
//|
//---------------------------------------------------------------
CSCardCommunit::CSCardCommunit(CSCardCommunit &v):
hContextHandle(NULL)
{
	memcpy(this,&v,sizeof(CSCardCommunit));
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSCardCommunit::~CSCardCommunit()
{
	ReleaseinitHandle();
}
//--------------------------------------------------------------
//|
//|스마트카드 리더를 검색할 준비를 한다
//|
//---------------------------------------------------------------
bool CSCardCommunit::SCardinit()
{
	if(hContextHandle==NULL)
	{
		long  lResult=0 ;
		lResult = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &hContextHandle);
		if( SCARD_S_SUCCESS != lResult )
		{
			MessageBox(NULL,_T("스마트카드 초기화 실패"), _T("스마트카드"),MB_OK);
			return false;
		}
	}
	return true;
}
//--------------------------------------------------------------
//|
//|스마트카드 리스트 탐색
//|
//---------------------------------------------------------------
int CSCardCommunit::GetSCardList(CSCardinfo* _SCardInfo)
{
	vecString SCardList;
	SCardList.clear();
	if(hContextHandle)
	{
		long  lResult=0 ;
		TCHAR bReaderListBuffer[KM_BUF];
		unsigned long dwReaderListLength ;
		dwReaderListLength = sizeof(bReaderListBuffer);
		memset((TCHAR*)bReaderListBuffer, 0x00, dwReaderListLength );	
		lResult = SCardListReaders(hContextHandle, NULL, (TCHAR*)bReaderListBuffer, &dwReaderListLength);
		if(lResult == SCARD_S_SUCCESS)
		{
			TCHAR buf[MAX_PATH];
			int count = 0;
			int len=0;
			while(count < (int)dwReaderListLength-1)
			{
				memset(buf,0,sizeof(buf));
				len=(int)lstrlen(((TCHAR*)bReaderListBuffer)+count)+1;
				memcpy(buf ,(TCHAR*)( bReaderListBuffer + count),len*sizeof(TCHAR));
				count = count + len;
				if(FindAnyQuitousReader(buf))
					SCardList.push_back(buf);
			}
		}
	}
	int index = _SCardInfo->SmartCardSetting(SCardList);
	SCardList.clear();
	return index;
}
//--------------------------------------------------------------
//|
//|애니쿼터스 스마트카드 리더 이름 체크
//|
//---------------------------------------------------------------
BOOL CSCardCommunit::FindAnyQuitousReader(CString cardReader)
{
	if(cardReader.Left(29) == AQ20AREADERNXP)
		return TRUE;
	if(cardReader.Left(43) == AQ20AREADER)
		return TRUE;
	if(cardReader.Left(23) == AQ20AREADEROME)
		return TRUE;
	//else if(cardReader.Left(33) == M350READER1)
	//	return TRUE;
	//else if(cardReader.Left(29) == M350READER2)
	//	return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSCardCommunit::ScardConnect(SCARDHANDLE& hCard,DWORD& ActiveProtocol, CString SCardName)
{
	if(SCardName.GetLength())
	{
		if(hContextHandle)
		{
			long lResult;
			hCard=0;
			lResult = SCardConnect(hContextHandle, SCardName, SCARD_SHARE_SHARED,SCARD_PROTOCOL_T0|SCARD_PROTOCOL_T1, &hCard, &ActiveProtocol);
			if(lResult == SCARD_S_SUCCESS)
			{
				if(hCard)
				{
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CSCardCommunit::ScardDisConnect(SCARDHANDLE hCard)
{
	if(hCard)
	{
		SCardDisconnect(hCard, SCARD_RESET_CARD);	hCard=NULL;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수 T0통신
//|
//---------------------------------------------------------------
BOOL CSCardCommunit::CommandT0(SCARDHANDLE scard,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	BYTE sendbuffer[MAX_HEXSTRING];
	CString data = "";
	DWORD dwtransLen = ChangeHexCord(apdu,sendbuffer);
	BYTE Req[MAX_RECVDATA];
	DWORD dwReqLen = CommandT0(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	if(dwReqLen)
	{
		ChangBytebyhex(Req,dwReqLen, data);
		if(Analysis(scard, SCARD_PROTOCOL_T0,data,recv,nCount,brecv))
		{
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지고 온다 T1통신 함수
//|
//---------------------------------------------------------------

BOOL CSCardCommunit::CommandT1(SCARDHANDLE scard,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	BYTE sendbuffer[MAX_HEXSTRING];
	CString data = "";
	DWORD dwtransLen = ChangeHexCord(apdu,sendbuffer);
	BYTE Req[MAX_RECVDATA];
	DWORD dwReqLen = CommandT1(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	if(dwReqLen)
	{
		ChangBytebyhex(Req,dwReqLen, data);
		if(Analysis(scard, SCARD_PROTOCOL_T1,data,recv,nCount,brecv))
		{
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지고 온다 T1통신 함수
//|
//---------------------------------------------------------------

BOOL CSCardCommunit::CommandAll(SCARDHANDLE scard,DWORD protocol,CString apdu, CString& recv, int nCount, BOOL brecv)
{
	BYTE sendbuffer[MAX_HEXSTRING];
	CString data = "";
	DWORD dwtransLen = ChangeHexCord(apdu,sendbuffer);
	BYTE Req[MAX_RECVDATA];
	DWORD dwReqLen=0;
	if(protocol == SCARD_PROTOCOL_T0)
	{
		dwReqLen=CommandT0(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	}
	else if(protocol == SCARD_PROTOCOL_T1)
	{
		dwReqLen=CommandT1(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
	}
	if(dwReqLen)
	{
		ChangBytebyhex(Req,dwReqLen, data);
		if(Analysis(scard, protocol,data,recv,nCount,brecv))
		{
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Apud로 값을 가지오는 함수
//|
//---------------------------------------------------------------
int  CSCardCommunit::CommandT0(SCARDHANDLE scard,LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len)
{
	if(scard)
	{
		BYTE buffer[256];
		DWORD RecvLen = sizeof(buffer);
		long  lResult=0 ;
		memset(buffer,0x00,RecvLen);

		lResult = SCardTransmit(scard, SCARD_PCI_T0, sendbuffer, dwtransLen, NULL, (LPBYTE)buffer, &RecvLen);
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

int  CSCardCommunit::CommandT1(SCARDHANDLE scard,LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len)
{
	if(scard)
	{
		BYTE buffer[256];
		DWORD RecvLen = sizeof(buffer);
		long  lResult=0 ;
		memset(buffer,0x00,RecvLen);

		lResult = SCardTransmit(scard, SCARD_PCI_T1, sendbuffer, dwtransLen, NULL, (LPBYTE)buffer, &RecvLen);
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
//|char를 hex로 변환(입력받은 값이다, apdu아님)
//|
//---------------------------------------------------------------
BOOL CSCardCommunit::Changcharbyhex(CString pass, CString& repass)
{
	CString temp;
	if(repass.GetLength())
		repass="";
	TCHAR *a = pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format(_T("%02X"), a[i]);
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
BOOL CSCardCommunit::ChangBytebyhex(BYTE* pass, DWORD len,  CString& repass)
{
	CString temp;
	for( int i = 0; i < (int)len; i++ )
	{
		temp.Format(_T("%02X"), pass[i]);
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
void CSCardCommunit::ChangStringtoChar(CString pass, char repass[])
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
int  CSCardCommunit::ChangeHexCord(CString data, BYTE hex[])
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
BOOL CSCardCommunit::Analysis(SCARDHANDLE scard,DWORD protocol,CString cord, CString& recv, int nCount, BOOL brecv)
{
	if(cord.Right(4)=="9000")
	{
		if(brecv)
		{
			if(nCount)
				recv=cord.Left(nCount);
			else
				recv=cord.Left(cord.GetLength()-4);
		}
		else
		{
			recv="";
		}
		return TRUE;
	}
	else
	{
		CString data61=cord.Right(4);
		if(data61.Left(2)=="61")
		{
			CString  recvdata = "";
			CString apducord=_SCAPDU::APDUFind_61XX+data61.Right(2);
			BYTE sendbuffer[MAX_HEXSTRING];
			CString data = "";
			DWORD dwtransLen = ChangeHexCord(apducord,sendbuffer);
			BYTE Req[MAX_RECVDATA];
			DWORD dwReqLen=0;
			if(protocol == SCARD_PROTOCOL_T0)
			{
				dwReqLen=CommandT0(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
			}
			else if(protocol == SCARD_PROTOCOL_T1)
			{
				dwReqLen=CommandT1(scard,sendbuffer,dwtransLen,Req,MAX_RECVDATA);
			}
			if(dwReqLen)
			{
				ChangBytebyhex(Req,dwReqLen, data);
				if(data.Right(4)=="9000")
				{
					if(brecv)
					{
						if(nCount)
							recv=data.Left(nCount);
						else
							recv=data.Left(data.GetLength()-4);
					}
					else
					{
						recv="";
					}
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
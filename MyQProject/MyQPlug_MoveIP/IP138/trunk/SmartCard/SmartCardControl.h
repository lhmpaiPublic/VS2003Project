// CSmartCardControl.h: interface for the CSmartCardControl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)
#define AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <winscard.h>

class CSmartCardControl  
{
public:
	void initMembervalue();
	//스마트 카드 리스트를 가지고 오는 함수
	bool SCardOpen();
	//리스트를 저장하는 함수
	void GetReaderList(BYTE* bReaderListBuffer,unsigned long dwReaderListLength);
	//선택된 Anyq 스마트카드를 접속한다
	bool Connect();

	//복사 생성자
	CSmartCardControl(CSmartCardControl &v);
	//생성자
	CSmartCardControl();
	//소멸자
	virtual ~CSmartCardControl();

	//apdu를 날려서 값을 가지고 오거나 값을 전달한다
	BOOL CommandT0(CString apdu, CString& recv);
	//BOOL CommandT1(CString apdu, CString& recv);
	//T0 프로토콜 통신
	int  CommandT0(LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len);
	//T1프로토콜 통신
	int  CommandT1(LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len);
	//스마트카드 중에서 AQ20A에서 첫번째 인덱스를 구한다
	int  FirstAQ20ACardNum();
	//connect한 카드를 닫는다
	bool SCardClose();
	//AQ20A Only 찾기
	int  AQ20ACardOnlyNum();
	bool AQ20AOnlyConnect();
	//AQ20A 상태값 확인 함수
	int AQ20AStatus();
protected:
	//스마트카드판독기 contex
	SCARDCONTEXT	 hContextHandle;
	//스마트카드판독기 카드핸들
	SCARDHANDLE	     hCardHandle;
	// 스마트 카드 갯수
	int listcont;
	// connect card num
	int connectcardnum;
#define MAXCONT 10
#define MAXCARDNAMELEN 64
	//스마트 판독기에 잡힌 스마트 카드 전체 이름 리스트 저장한다
	char m_ReaderList[MAXCONT][MAXCARDNAMELEN];
	char mConnectCardName[MAXCARDNAMELEN];

};

#endif // !defined(AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)

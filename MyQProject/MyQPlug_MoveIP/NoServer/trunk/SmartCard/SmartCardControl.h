// CSmartCardControl.h: interface for the CSmartCardControl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)
#define AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <winscard.h>

#define  SC_READER_NAME_LEN 1024
#define  ATR_LEN			64
#define  BUF_SIZE			512

typedef enum
{	
	SCARD_INVALED = 0,
	SCARD_VALED,
	SCARD_AQ20A,
	SCARD_M350
} SMARCARDCHECK;

class CSmartCardControl  
{
protected:
	//스마트카드판독기 contex
	SCARDCONTEXT	 hContextHandle;
	//스마트카드판독기 카드핸들
	SCARDHANDLE	     hCardHandle;
public:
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

public:
	//스마트카드 리스트 저장
	vector<CString> AQ20ASCardList;
	//스마트카드 AQ20A 외 리스트
	vector<CString> M350SCardList;

	//connect한 카드를 닫는다
	void ReleaseCardHandle(void);
	//컨텍스트 핸들을 닫는다
	void ReleaseinitHandle(void);
	//
	BOOL GetSCardList();
	//지금의 스마트카드 핸들이 유효한지 검사한다
	SMARCARDCHECK CheckSCardValid();
	//스마트 컨텍스트 초기화 
	bool SCardinit();
	//리스트를 저장하는 함수
	void GetAnyQReaderList(char* bReaderListBuffer, DWORD dwReaderListLength);

	//AQ20A 제품 찾기
	BOOL FindAQ20AOnly(CString card);
	//AQ20A가 아닌 제품
	int AnyQuitousScardList(CString List);
	//AQ20A와 연결을 맺는다
	bool AQ20AOnlyConnect();
	//M350과 연결을 맺는다
	bool M350OnlyConnect();
	//AQ20A 상태값 확인 함수
	int AQ20AStatus();
	//스마트카드 연결
	SMARCARDCHECK ConnectSmartCard();

	//ATR 값
	BYTE ATR[ATR_LEN];
	//리더 네임
	TCHAR readerName[SC_READER_NAME_LEN];
};

#endif // !defined(AFX_SMARTCARDCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)

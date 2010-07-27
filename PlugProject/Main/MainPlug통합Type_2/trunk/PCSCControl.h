// PCSCControl.h: interface for the PCSCControl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PCSCCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)
#define AFX_PCSCCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <winscard.h>
class PCSCControl  
{
public:
	//선택된 anyquitous 스마트카드번호(리스트 중이서 첫번째 AnyQ 스마트카드)
	int ReaderExistence;
	//스마트 판독기에 잡힌 스마트 카드 전체 이름 리스트 저장한다
	unsigned char *m_ReaderList[10];
	//스마트 카드 리스트를 가지고 오는 함수
	bool PCSCOpen();
	//리스트를 저장하는 함수
	void GetReaderList(BYTE* bReaderListBuffer,unsigned long dwReaderListLength);
	//선택된 Anyq 스마트카드를 접속한다
	bool Connect(int i);
	//apdu를 날려서 값을 가지고 오거나 값을 전달한다
	CString Command(CString apdu);
	LPBYTE Command(LPBYTE sendbuffer, unsigned long dwtransLen);
	//지금 컨넥션하는 카드가 드라이버AnyQuitous(2.3.1)드라이버를 쓰는 제품인가
	BOOL GetConnectSmartCard();
	//Anyq제품을 가지고 있는가
	BOOL bOpen(BYTE card=0);
	//connect한 카드를 닫는다
	bool PCSCClose();
	PCSCControl(PCSCControl &v);
	PCSCControl();
	virtual ~PCSCControl();
	int iList;
protected:
	//스마트카드판독기 contex
	SCARDCONTEXT	 hContextHandle;
	//스마트카드판독기 카드핸들
	SCARDHANDLE	     hCardHandle;
	//스마트카드와 접속한 상태인가
	bool m_bOpen;
	//스마트카드 중에서 Anyq제품이 있는가
	bool m_bAnyQCard;
public:
	// 응답 정상 케이스 9000 61** 로 나오는 값을 9000으로 변경
	BOOL Normality(CString& cord);
	//apdu commend를 날리는데 데이타 멤버변수
	BYTE	RecvByteData[258];
	DWORD   RecvLen;
	CString RecvstringData;
};

#endif // !defined(AFX_PCSCCONTROL_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)

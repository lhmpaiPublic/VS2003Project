#ifndef __SCARDCOMMUNIT_H__
#define __SCARDCOMMUNIT_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSCardCommunit
{
	//스마트카드판독기 contex
	SCARDCONTEXT	 hContextHandle;
	DWORD protocol;
public:
	//생성자
	CSCardCommunit(void);
	//복사 생성자
	CSCardCommunit(CSCardCommunit &v);
	//소멸자
	virtual ~CSCardCommunit(void);

	//apdu를 날려서 값을 가지고 오거나 값을 전달한다
	BOOL CommandT0(SCARDHANDLE scard,CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
	BOOL CommandT1(SCARDHANDLE scard,CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
	BOOL CommandAll(SCARDHANDLE scard, DWORD protocol, CString apdu, CString& recv, int nCount=0, BOOL brecv=0);
	//T0 프로토콜 통신
	int  CommandT0(SCARDHANDLE scard,LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len);
	//T1프로토콜 통신
	int  CommandT1(SCARDHANDLE scard,LPBYTE sendbuffer, unsigned long dwtransLen, BYTE recvbuffer[],int len);

public:
	//접속 정보 얻기
	BOOL ScardConnect(SCARDHANDLE& hCard, DWORD& ActiveProtocol, CString SCardName);
	//접속 정보 얻기
	BOOL ScardDisConnect(SCARDHANDLE hCard);
	//컨텍스트 핸들을 닫는다
	void ReleaseinitHandle(void);
	//스마트카드 리더 리스트 읽기 함수
	int GetSCardList(CSCardinfo* _SCardInfo);
	//스마트 컨텍스트 초기화 
	bool SCardinit();
	//AQ20A 제품 찾기
	BOOL FindAnyQuitousReader(CString cardReader);
public:
	//함수 스트링 문자를 HEX 값으로 변환한다
	int ChangeHexCord(CString data, BYTE hex[]);
	//char를 hex로
	BOOL Changcharbyhex(CString pass, CString& repass);
	//BYTE를 hex로
	BOOL ChangBytebyhex(BYTE* pass, DWORD len,  CString& repass);
	//
	void ChangStringtoChar(CString pass,  char repass[]);
	//스마트카드 데이타 오류분석
	BOOL Analysis(SCARDHANDLE scard, DWORD protocol,CString cord, CString& recv, int nCount, BOOL brecv);
	//
	int m_FillReaderComboBox(CSCardinfo* _SCardInfo);
};
#endif//#ifndef __SCARDCOMMUNIT_H__
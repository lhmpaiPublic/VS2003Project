
#ifndef __STATICSMARTCARD_H__
#define __STATICSMARTCARD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  MAX_HEXSTRING 100
#define  MAX_RECVDATA	255
class CStaticSmartCard
{
public:
	//생성자
	CStaticSmartCard(void){};
	//소멸자
	~CStaticSmartCard(void){};
	//NULL passworld
	static CString Pass_NULL;
	//static 함수 스트링 문자를 HEX 값으로 변환한다
	static int ChangeHexCord(CString data, BYTE hex[]);
	//char를 hex로
	static BOOL Changcharbyhex(CString pass, CString& repass);
	//BYTE를 hex로
	static BOOL ChangBytebyhex(BYTE* pass, DWORD len,  CString& repass);
	//데이타 오류 확인 함수
	static BOOL Normality(CString cord);
	//
	static void ChangStringtoChar(CString pass,  char repass[]);
};
#endif//#ifndef __STATICSMARTCARD_H__
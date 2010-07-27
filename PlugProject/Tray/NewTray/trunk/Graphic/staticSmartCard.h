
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
	//메니지 apdu 시작--------------------------------------------------------
	//사용할 저장공간 
	static BYTE Mang_Root[];
	static CString Mang_Roots;
	//저장공간의 값이 이 값으로 저장 되어 있는가를 인증한다
	static BYTE Mang_Confirm[];
	static CString Mang_Confirms;
	//저장공간의 값을 바꾸기 위한
	static BYTE Mang_Save[];
	static CString Mang_Saves;
	// 칩 정보 데이타 정보 가지고온다
	static CString Mang_Chipnums;
	// 버전을 가지고 온다
	static CString Mang_AppVersions;
	//스마트카드 메니지 정보를 가지고 온다
	static CString Mang_Info;
	//오토로그인 id pass 저장 공간 가지고 올때
	static CString Mang_AutoLoginGet;
	static CString Mang_AutoLoginSave;
	//메니지 apdu 끝-------------------------------------------------------------

	//공인인증서 1 시작--------------------------------------------------
	//저장공간 선택
	static CString CertiK_Roots;
	//데이타 인증
	static CString CertiK_Confirms;
	//데이타 저장
	static CString CertiK_Saves;
	//공인증서 1 끝-------------------------------------------------------

	//공인증서2 시작--------------------------------------------------------
	//저장공간 선택
	static CString CertiS_Roots;
	//데이타 인증
	static CString CertiS_Confirms;
	//데이타 저장
	static CString CertiS_Saves;
	//공인증서2 끝---------------------------------------------------------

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
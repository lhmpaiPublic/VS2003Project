
#if !defined(AFX_SMARTCARDAPDU_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)
#define AFX_SMARTCARDAPDU_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _SCAPDU CSmartCardApdu
class CSmartCardApdu 
{
public:
	//생성자
	CSmartCardApdu();
	//소멸자
	virtual ~CSmartCardApdu();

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
	//자동로그인 id pass 저장 공간 가지고 올때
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

	//61XX 데이타 확인 APDU
	static CString APDUFind_61XX;
};

#endif // !defined(AFX_SMARTCARDAPDU_H__0453C97B_3DF6_4F20_ACA3_074D1E2482E0__INCLUDED_)

#ifndef __SMARTCARDINFO_H__
#define __SMARTCARDINFO_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef enum
{
	eNon,
	eWidget,
	ePlug,
	eSetupCD
} EAPPLICATION;

typedef enum
{
	LOGIN_INVALID,
	LOGIN_VALID,
	LOGIN_NOPASS,
	LOGIN_OK
} LOGINCHECK;

#define SCARD_LOOPTIME	1500
class CSmartCardControl;
class CSmartCardInfo
{
public:
	//생성자
	CSmartCardInfo(void);
	//소멸자
	~CSmartCardInfo(void);
	//스마트카드 순서 리스트
	vector<CString> SCardList;
	//클래스초기화 함수
	BOOL init();
	//스텝 함수
	void stepLoop(BYTE et=0);
	//컨넥션 된 AQ20A의 데이타 정보를 로드한다(칩정보,버전,발급년월일)
	BOOL AQCardLoadInfo();
	//스마트 카드 객체
	CSmartCardControl* mSmartCard;
	// 칩 넘버
	CString Chipnum;
	//PokoUSB, 스마트메모리, PokoPlus
	CString AppVersion;
	// 스마트카드 정보(메니지 정버)
	CString SCardInfo;
	// 카드  종류	"0001" "PokoUSB" "0003" "Smart Memory" "0004" "PokoUSBPlus"
	CString kind;
	// 제휴사
	CString cooper;
	// 실질적인 제휴사
	CString truecooper;
	// 발급 년월일 year.Mid(0,4) + " / " + year.Mid(4,2) + " / " + year.Mid(6,2)
	CString year;
	//로그인 상태인가, 아닌가를 (0:초기상태, 1: 로그인 상태, -1: 비밀번호가 한번도 설정되지 않은 상태)
	LOGINCHECK SmartCardLogin;
	//로드 DLL 파일 이름
	CString cooperdll;
	//스마트카드 메니지 로그인
	BOOL SmartCardMangLogin(CString pass);
	//로그인
	LOGINCHECK Login(HWND hwnd, CString pass);
	//메니지 Modify
	BOOL SmartCardMangModify(CString pass,CString modipass);
	//공인인증서 K
	BOOL SmartCardCertiKModify(CString pass,CString modipass);
	//공인증서 S
	BOOL SmartCardCertiSModify(CString pass,CString modipass);
	//pass  바꾸기
	BOOL SmartCardPassChange(HWND hwnd, CString pass,CString modipass);
	
	//패스워드 설정 검사 함수
	//특수문자를 제외한 모든 문자 사용 가능
	bool specialletters(HWND hwnd, CString tex);
	//숫자만 가능
	bool specialletters_num(HWND hwnd, CString tex);
	//특수문자 가능
	bool checkPwdUse(HWND hwnd, CString oldpass, CString newpass, CString repass);
	// 숫자가능
	bool checkPwdUse_num(HWND hwnd, CString oldpass, CString newpass, CString repass);

	//스마트카드 제휴사코드에 맞는 Dll이 존재하는가
	CString GetFindDll();
	//보안설정하고 보안을 해제할 때 비밀번호 물을 때
	BOOL SecurityLogin(HWND hwnd, CString pass);

	//자동로그인상태인가 체크한다(로그인을 하면 무조건 검사한다)
	void AutoLoginCheck();
	BOOL AutoLoginSave();
	BOOL AutoLoginDelete();

	//칩 시리얼 확인
	BOOL SecurityChipNumSave();

	//재연결 초기화 작업함수
	//BOOL reinitSmartCard(BOOL bLogin);

	static CString passworld;
	static CSmartCardInfo* cardinfo;

	//스마트카드 컨넥트
	void DeviceConnect();
	//
	BOOL cdromPluscooperversionnot();
	//스마트카드가 유효한지 검사해서 초기화한다
	BOOL AQCardinvalidinfo();
	//Psss Setting Check
	BOOL SCardPassSettingCheck();

	//이미지 dll 파일이 있는가?
	BOOL IsConnectDllFile();
	//사용할 이미지 dll  위치및 파일명
	CString ConnectImagedll;
	//로그인 체크
	BOOL SCLoginCheck();
	//루프타임
	short dwLoopTime;
	//위젯 킬
	BOOL bWdigetKill;
};
#endif//#ifndef __SMARTCARDINFO_H__
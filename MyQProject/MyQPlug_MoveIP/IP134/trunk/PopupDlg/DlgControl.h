#ifndef __DLGCONTROL_H__
#define __DLGCONTROL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  POPWINNAME_ONE				1 //팝업 윈도우 1번째 메뉴
#define  POPWINNAME_TOW				2 //팝업 윈도우 2번제 메뉴
#define  POPWINNAME_THREE			3 //팝업 윈도우 3번제 메뉴
#define  POPWINNAME_FOUR			4 //팝업 윈도우 4번제 메뉴
#define  POPWINNAME_FIVE			5 //팝업 윈도우 5번제 메뉴
#define  POPWINNAME_SIX				6 //팝업 윈도우 6번제 메뉴

//로그인
#define  POPWINNAME_SCARDLOGINN		11 //스마트카드 로그인창
#define  POPWINNAME_SCARDLOGINS		12 //보안 해제 비밀번호 팝업창
#define  POPWINNAME_MEMORYLOGINN	13 //메모리 로그인창
//비번 
#define  POPWINNAME_SCARD_RE		15 //스마트카드 비번 설정창
#define  POPWINNAME_SCARD_MO		16 // 스마트카드 비번 변경창
#define  POPWINNAME_MEMORY_RE		17 // 메모리 비밀번호 설정창
#define  POPWINNAME_MEMORY_MO		18 //메모리 비밀번호 변경창
//보안
#define  POPWINNAME_SSETTING		21 //보안설정창
#define  POPWINNAME_SECURITYWINDOW	22 //보안화면
//자동로그인
#define  POPWINNAME_AUTOLOGIN		25 // 자동로그인 설정 창
//메모리 컨트롤
#define  POPWINNAME_MEMORYCOTROL	26 //메모리 컨트롤
//
#define  POPWINNAME_CERTIFICATE     27 //공인인증서창

#define	 POPWINNAME_SHORTCUT		31 //바로가기 메뉴

#define	 POPWINNAME_MEMSECURITY		33 //메모리 보안 설정창

//Login 창에서 등록 수정 창 띠우기
// 등록 창
#define  DLGLOGIN_MAIN_RESI							1
//  수정 창
#define  DLGLOGIN_MAIN_MODI							2
// 로그인이 필요 한 작업에서 로그인이 무사히 마치고 빠져 나왔을 때 실행 되어져야 할 값을 찾아서 호출한다
#define  DLGLOGIN_MAIN_CMOPLET						11

// 보안화면을 클리어하기 보안로그인창에서 보안로그인이 complet 되었을 때 
#define  DLGLOGIN_SECURITY_CMOPLET						11
#define  DLGLOGIN_SECURITY_ABSOLUT						12

class COneMenuDlg;
class CTowMenuDlg;
class CAutoLoginDlg;
class CSecuritySettingDlg;
class CLoginDlg;
class CModifyDlg;
class CSecurityWindowDlg;
class CMemoryControlDlg;
class CManualDlg;
class CMemSecDlg;
class CDlgControl
{
public:
	//생성자
	CDlgControl(void);
	//소멸자
	~CDlgControl(void);
	//초기화 함수
	void init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	void reinit();
	//스텝 함수
	void DlgOneOneButClicked(DWORD flag, RECT* r);
	void DlgOneTwoButClicked(DWORD flag, RECT* r);
	void DlgOneThreeButClicked(DWORD flag, RECT* r);
	void DlgOneFourButClicked(DWORD flag, RECT* r);
	void DlgOneFiveButClicked(DWORD flag, RECT* r);
	void DlgOneSixButClicked(DWORD flag, RECT* r);
	//자동로그인
	void AutoDlgClicked(DWORD flag, RECT* r);
	//보안설정
	void SecuritySettingDlgClicked(DWORD flag, RECT* r);
	//로그인창
	void LoginDlg_Main(DWORD flag, RECT* r);
	//보안해제 시 비밀번호
	void LoginDlg_Security(DWORD flag, RECT* r);
	//비밀번호 등록
	void Modify_resist(DWORD flag, RECT* r);
	//비밀번호 수정
	void Modify_modify(DWORD flag, RECT* r);
	//보안창 dlg
	void SecurityWindow(DWORD flag,RECT* r);
	//공인인증서창
	void Certificate(DWORD flag,RECT* r);
	//메모리 보안세팅창
	void MemSecurity(DWORD flag,RECT* r);
	//로그인이 정상적으로이루어지고 나서 다른 작업이 있는 경우
	void LoginComplet();
	//로그인 하고 다른 작업이 있는 플래그 기억한다
	DWORD LoginCompletflag;
	RECT *LoginCompletRect;
	//메모리 컨트롤 창에서 이벤트발생시
	void MemoryControl(DWORD flag,RECT* r);

	//팝업 윈도우 활성화 함수
	void DlgPopupActive(DWORD flag, RECT* r);
	//로그인 상태인가를 체크해서 안되어져 있으면 로그인창을 띠운다
	BOOL SCardLoginChack(DWORD flag, RECT* r, BOOL bLogin=FALSE, BOOL bPopKill=TRUE);

	void stepLoop(BYTE et=0);
	//메인에서 Dlg 호출 함수
	void Popdomodal(DWORD set);
	BOOL bEnableDlgTow;
	COneMenuDlg* PopOnedlg;
	CTowMenuDlg* PopTowdlg;
	CAutoLoginDlg* autodlg;
	CSecurityWindowDlg* swindowdlg;
	CSecuritySettingDlg* ssttingdlg;
	CLoginDlg* logindlg;
	CModifyDlg* modifydlg;
	CMemoryControlDlg* memorydlg;
	//메뉴얼 스타일 팝업 창 통합 dlg
	CManualDlg* mmanualdlg;
	//메모리 메모리 설정
	CMemSecDlg* mmemsecdlg;
	void DlgClose();
	static BOOL bLoginDlgHatkey;
	static CString Security_Hotkey;
	static CDlgControl* pDlgCon;
};
#endif//#ifndef __DLGCONTROL_H__
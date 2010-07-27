#ifndef __DLGCONTROL_H__
#define __DLGCONTROL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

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
	//로그인이 정상적으로이루어지고 나서 다른 작업이 있는 경우
	void LoginComplet();
	//로그인 하고 다른 작업이 있는 플래그 기억한다
	DWORD LoginCompletflag;
	RECT *LoginCompletRect;

	//팝업 윈도우 활성화 함수
	void DlgPopupActive(DWORD flag, RECT* r);
	//로그인 상태인가를 체크해서 안되어져 있으면 로그인창을 띠운다
	BOOL SCardLoginChack(DWORD flag, RECT* r, BOOL bLogin=FALSE, BOOL bPopKill=TRUE);

	void stepLoop(BYTE et=0);
	//메인에서 Dlg 호출 함수
	void Popdomodal(DWORD set);
	BOOL bEnableDlgTow;
	void DlgClose();
	static BOOL bLoginDlgHatkey;
	static CDlgControl* pDlgCon;
};
#endif//#ifndef __DLGCONTROL_H__

#ifndef __WATCHDRAW_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WATCHDRAW_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWatchDraw : WatchInterface
{
	CWindow mywin;
	//버튼 추가
	vector<CSuperButton*> mbbut;
	//마스크 값
	vecDlgRgn Hourrgn;
	vecDlgRgn Minutergn;
	vecDlgRgn Secondrgn;
	//스킨 값
	vecDlgSkin Skin;
	//카운트
	int skincount;
	int smaskcount;
	int bmaskcount;
	//윈도우 위치 좌표
	CPoint WinPos;
	CPoint backWinPos;
	//스킨 사이즈(사이즈에 따라서 폼 사이즈 조정)
	CSize  SkinSize;
	//
	SYSTEMTIME  st;
	WORD bkupSecond;
public:
	//생성자
	CWatchDraw();
	//소멸자
	~CWatchDraw();
	//애니메이션 루프 타임 체크
	void InitWatchdraw(HWND hWnd,DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository,UINT _WatchInfo);
	void Release();
	//페인스 함수에서 호출할 함수
	void DrawPaint(CDCHandle dc);
	virtual void step(float et);
	virtual void Draw();
	virtual void Show();
	virtual void Hide();
};
#endif// __WATCHDRAW_B7A15A9D01DC403996FC45F7F92F52D3_H__

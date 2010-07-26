
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CWatchDraw::CWatchDraw():
skincount(0),
smaskcount(0),
bmaskcount(0),
bkupSecond(0)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CWatchDraw::~CWatchDraw()
{
}
void CWatchDraw::Release()
{
	for(int bt=0; bt<(int)mbbut.size(); bt++)
	{
		mbbut[bt]->DestroyWindow();
		SAFEDELETE(mbbut[bt]);
	}
	mbbut.clear();
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
//시계 메뉴 세팅 스트링
#define IDS_DLGSETTING_WATCH            5300
//세팅값  : 1,0,0,5301,5301
//        기본,,,처음로드할 스트링 ID, 마지막으로 로드할 스트링 ID
//         5301 => 3211,3311,3312,3313,30,151,5321,5321
//     스트링값 => 스킨,시마스크,분마스크,초마스크,프레임속도,마우스커서,첫번째로드할 버튼 스트링 ID, 마지막 로드할 버튼 스트링 ID
//      5321   =>  1005,2002,0,151,4002,30,50,1001
//    버튼스트링=> 버튼스킨,버튼마스크,캡션,마우스ID,툴팁ID,초기좌표x, 초기좌표y,버튼ID
void CWatchDraw::InitWatchdraw(HWND hWnd,DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository,UINT _WatchInfo)
{
	//서브 DLG 버튼 정보 로드
	CString strWatch;
	vecInt Watchdata;
	strWatch.LoadString(_RESMODULE, _WatchInfo);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strWatch, Watchdata);

	mywin=hWnd;
	//스킨 값
	Skin = _DlgRepository->GetSkin(Watchdata[0]);
	//마스크 값
	Hourrgn = _DlgRepository->GethRen(Watchdata[1]);
	Minutergn = _DlgRepository->GethRen(Watchdata[2]);
	Secondrgn = _DlgRepository->GethRen(Watchdata[3]);
	
	int startbut = Watchdata[6];
	int endbut = Watchdata[7]+1;
	for(int ubut=startbut;ubut<endbut; ubut++)
	{
		CSuperButton* but=new CSuperButton;
		CString substrbut;
		vecInt subbutdata;
		substrbut.LoadString(_RESMODULE, ubut);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrbut, subbutdata);

		but->init(_butRepository,subbutdata[0],subbutdata[1],subbutdata[2],subbutdata[3],subbutdata[4]);
		but->Create(hWnd, CRect(subbutdata[5], subbutdata[6], 0, 0),_T(""), WS_CHILD | WS_VISIBLE, 0, subbutdata[7]);
		but->ShowWindow(SW_SHOW);
		mbbut.push_back(but);
		but=NULL;
	}

	//CRect rc;
	//GetWindowRect(mywin,&rc);
	//WinPos.SetPoint(rc.left,rc.top);

	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, Hourrgn[0], 0, RGN_COPY);
	SetWindowRgn(hWnd,hBaseRgn,true);
	DeleteObject(hBaseRgn);

	CSize skinsize;
	Skin[0].GetSize(skinsize);
	int iX  = (GetSystemMetrics(SM_CXSCREEN)) / 2 - (skinsize.cx / 2);
	int iY  = (GetSystemMetrics(SM_CYSCREEN)) / 2 - (skinsize.cy / 2);
	SetWindowPos(hWnd,NULL,iX,iY,skinsize.cx, skinsize.cy,SWP_SHOWWINDOW);
}
//--------------------------------------------------------------
//|
//|그리기 함수
//|
//---------------------------------------------------------------
void CWatchDraw::DrawPaint(CDCHandle dc)
{
	if((int)Skin.size()>skincount&&!Skin[skincount].IsNull())
	{
		// 메모리데바이스콘테키스트를 작성해 , 비트 맵을 선택
		CSize skinsize;
		Skin[skincount].GetSize(skinsize);
		CDC dcMem;
		dcMem.CreateCompatibleDC(dc);
		HBITMAP hOldBitmap = dcMem.SelectBitmap(Skin[skincount]);
		dc.BitBlt(0, 0, skinsize.cx, skinsize.cy, dcMem, 0, 0, SRCCOPY);
		// 원의 비트 맵을 선택
		dcMem.SelectBitmap(hOldBitmap);
	}
}
void CWatchDraw::step(float et)
{
	CSize skinsize;
	Skin[skincount].GetSize(skinsize);
	GetLocalTime(&st);
	if(bkupSecond!=st.wSecond)
	{
		UINT _hour = ((st.wHour%12)*5)+(st.wMinute/12);
		HRGN hHourRgn = CreateRectRgn(0, 0, 0,0);
		HRGN hSecondRgn = CreateRectRgn(0, 0, 0, 0);
		HRGN hMinuteRgn = CreateRectRgn(0, 0, 0, 0);
		CombineRgn(hHourRgn, Hourrgn[_hour], 0, RGN_COPY);
		CombineRgn(hMinuteRgn, Minutergn[st.wMinute], 0, RGN_COPY);
		CombineRgn(hSecondRgn, Secondrgn[st.wSecond], 0, RGN_COPY);

		CombineRgn(hHourRgn, hSecondRgn, hHourRgn, RGN_OR);
		CombineRgn(hHourRgn, hMinuteRgn, hHourRgn, RGN_OR);
		SetWindowRgn(mywin,hHourRgn,true);
		DeleteObject(hHourRgn);
		DeleteObject(hSecondRgn);
		DeleteObject(hMinuteRgn);
		bkupSecond=st.wSecond;
		//RedrawWindow(mywin, NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
	}
}
void CWatchDraw::Draw()
{

}
void CWatchDraw::Show()
{

}
void CWatchDraw::Hide()
{

}
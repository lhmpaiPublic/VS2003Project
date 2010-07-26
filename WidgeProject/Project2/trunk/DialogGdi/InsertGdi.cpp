
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CInsertGdi::CInsertGdi()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CInsertGdi::~CInsertGdi()
{
}
void CInsertGdi::Release()
{
	for(int bt=0; bt<(int)mbbut.size(); bt++)
	{
		mbbut[bt]->DestroyWindow();
		SAFEDELETE(mbbut[bt]);
	}
	mbbut.clear();
	for(int et=0; et<(int)mbedit.size(); et++)
	{
		mbedit[et]->DestroyWindow();
		SAFEDELETE(mbedit[et]);
	}
	mbedit.clear();
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
void CInsertGdi::InitDlgGdi(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn,UINT _rgnindex, UINT _skin,UINT _skinindex,UINT _cursor,UINT _butstart,UINT _butend,UINT _editstart,UINT _editend)
{
	//마스크 값
	ButRepository=_butRepository;
	// 초기 세팅 좌표
	WinPos=_dlgpos;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//마스크 값
	rgn = _DlgRepository->GethRen(_rgn,_rgnindex);
	//스킨 값
	Skin = _DlgRepository->GetSkin(_skin,_skinindex);
	//버튼을 생성할 UI 저장 윈도우 성생후 버튼 생성하기 위해서
	startbut=_butstart;
	endbut=_butend+1;
	//에디트박스를 생성할 UI 저장 윈도우 생성후 에디트 생성
	startedit = _editstart;
	endedit = _editend+1;
}
void CInsertGdi::CallinitDlg(HWND hWnd)
{
	mywin=hWnd;
	for(int ubut=startbut;ubut<endbut; ubut++)
	{
		CSuperButton* but=new CSuperButton;
		CString substrbut;
		vecInt subbutdata;
		substrbut.LoadString(_RESMODULE, ubut);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrbut, subbutdata);

		but->init(ButRepository,subbutdata[0],subbutdata[1],subbutdata[2],subbutdata[3],subbutdata[4]);
		but->Create(hWnd, CRect(subbutdata[5], subbutdata[6], 0, 0),_T(""), WS_CHILD | WS_VISIBLE, 0, subbutdata[7]);
		mbbut.push_back(but);
		but=NULL;
		substrbut="";
		subbutdata.clear();
	}
	for(int ubut=startedit;ubut<endedit; ubut++)
	{
		CSuperEditImpl* edit=new CSuperEditImpl;
		CString substredit;
		vecInt subeditdata;
		substredit.LoadString(_RESMODULE, ubut);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substredit, subeditdata);

		edit->Create(hWnd,CRect(subeditdata[0],subeditdata[1],subeditdata[2],subeditdata[3]),NULL,WS_CHILD|WS_VISIBLE,WS_EX_CLIENTEDGE,subeditdata[4],NULL);
		mbedit.push_back(edit);
		edit=NULL;
	}
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, rgn, 0, RGN_COPY);
	SetWindowRgn(hWnd,hBaseRgn,true);
	DeleteObject(hBaseRgn);
	CSize skinsize;
	Skin.GetSize(skinsize);
	SetWindowPos(hWnd,NULL,WinPos.x-(skinsize.cx/2),WinPos.y-(skinsize.cy/2),skinsize.cx, skinsize.cy,SWP_SHOWWINDOW);
}
//--------------------------------------------------------------
//|
//|그리기 함수
//|
//---------------------------------------------------------------
void CInsertGdi::DrawPaint(CDCHandle dc)
{
	if(!Skin.IsNull())
	{
		// 메모리데바이스콘테키스트를 작성해 , 비트 맵을 선택
		CSize skinsize;
		Skin.GetSize(skinsize);
		CDC dcMem;
		dcMem.CreateCompatibleDC(dc);
		HBITMAP hOldBitmap = dcMem.SelectBitmap(Skin);
		dc.BitBlt(0, 0, skinsize.cx, skinsize.cy, dcMem, 0, 0, SRCCOPY);
		// 원의 비트 맵을 선택
		dcMem.SelectBitmap(hOldBitmap);
	}
}
void CInsertGdi::Show()
{

}
void CInsertGdi::Hide()
{

}
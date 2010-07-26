
#ifndef __INSERTGDI_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __INSERTGDI_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CInsertGdi : DlgGdiInterface
{
	//이미지 저장소 포인터
	ButRepoInterface* ButRepository;
	CWindow mywin;
	//마스크 값
	CRgnHandle rgn;
	//스킨 값
	CBitmapHandle Skin;
	//윈도우 위치 좌표
	CPoint WinPos;
	//스킨 사이즈(사이즈에 따라서 폼 사이즈 조정)
	CSize  SkinSize;
	//버튼 추가
	vector<CSuperButton*> mbbut;
	//에디트박스 추가
	vector<CSuperEditImpl*> mbedit;
	//버튼 생성 
	int startbut;
	int endbut;
	//에디트 생성 
	int startedit;
	int endedit;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
public:
	//생성자
	CInsertGdi();
	//소멸자
	~CInsertGdi();
	//애니메이션 루프 타임 체크
	void InitDlgGdi(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn,UINT _rgnindex, UINT _skin,UINT _skinindex,UINT _cursor,UINT _butstart,UINT _butend, UINT _editstart,UINT _editend);
	void CallinitDlg(HWND hWnd);
	void Release();
	//페인스 함수에서 호출할 함수
	virtual void DrawPaint(CDCHandle dc);
	virtual void Show();
	virtual void Hide();
};
#endif// __INSERTGDI_B7A15A9D01DC403996FC45F7F92F52D3_H__

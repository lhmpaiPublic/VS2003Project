
#ifndef __GDICONSTRUCT_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __GDICONSTRUCT_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//그래픽 이미지 저장 기능 함수 클래스
#define  _CONGDI	CGdiConstruct
class CGdiConstruct
{
public:
	//생성자
	CGdiConstruct(void);
	//소멸자
	~CGdiConstruct(void);
	//마스크를 만든다
	static BOOL SetShapeBitmap(CBitmapHandle hBitmap, COLORREF rgbstart,COLORREF rgbend, HRGN& rgn);
	static BOOL ImageLoadRgn(HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, HRGN& rgn);
	//버튼 이미지를 만든다
	static BOOL ImageLoadButton( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, vecbmBut& vechbit);
	static BOOL DivideHbitmap( CBitmapHandle hbit, vecbmBut& vechbit);
	//스킨 이미지 로드 함수
	static BOOL SkinLoad( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, CBitmapHandle& hbitmap);
	//이미지 파일 로딩
	static BOOL ImagefileLoad(LPCTSTR filename, HBITMAP& hbit);
	//팔래트 비트맵 생성함수
	static BOOL MakePalettte(CClientDC dc, CBitmapHandle hbit, CPaletteHandle& hpalette);
};
#endif// __GDICONSTRUCT_H__ 

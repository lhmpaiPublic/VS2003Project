
#ifndef __GDICONSTRUCT_H__
#define __GDICONSTRUCT_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _CONGDI	CGdiConstruct
class CGdiConstruct
{
public:
	//持失切
	CGdiConstruct(void);
	//社瑚切
	~CGdiConstruct(void);
	static BOOL SetShapeBitmap(CBitmapHandle hBitmap, COLORREF rgbstart,COLORREF rgbend, HRGN& rgn);
	static BOOL ImageLoadRgn(HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, HRGN& rgn);
	static BOOL ImageLoadButton( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, vecBut& vechbit);
	static BOOL ImagefileLoad(LPCTSTR filename, HBITMAP& hbit);
	static BOOL DivideHbitmap( CBitmapHandle hbit, vecBut& vechbit);
	static void Draw(HDC hdc,CBitmapHandle hbit, COLORREF alpha);
};
#endif// __GDICONSTRUCT_H__ 

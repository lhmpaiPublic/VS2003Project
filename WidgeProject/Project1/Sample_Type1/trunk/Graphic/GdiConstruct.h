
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
	static BOOL SetShapeBitmap(HWND hwnd, CBitmapHandle hBitmap, COLORREF rgbstart,COLORREF rgbend, _BitRgn& rgn);
	static BOOL SetMask(HWND hwnd, HRGN rgnBitmap, BOOL bRedraw);
	static BOOL ImageLoadRgn(HWND hwnd, HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, _BitRgn& rgn);
	static BOOL ImageLoadButton(HWND hwnd, HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, vecBut& vechbit);
	static BOOL ImagefileLoad(LPCTSTR filename, HBITMAP& hbit);
	static BOOL DivideHbitmap(HWND hwnd, CBitmapHandle hbit, vecBut& vechbit);
	static void Draw(HDC hdc,CBitmapHandle hbit, COLORREF alpha);
};
#endif// __GDICONSTRUCT_H__ 

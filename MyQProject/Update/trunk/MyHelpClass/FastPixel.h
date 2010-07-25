
#if !defined(AFX_FASTPIXEL_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_)
#define AFX_FASTPIXEL_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CFastPixel
{
public:
	CFastPixel(CDC* pSrc);
	~CFastPixel();
	COLORREF GetPixel(int x, int y);
protected:
	CFastPixel();
	LPVOID m_pBits;
	int m_nBytePerLine;
	BITMAPINFO* m_pbmi;

	COLORREF (CFastPixel::*m_pGetPixel) (int x, int y);


	COLORREF GetPixel8(int x, int y);
	COLORREF GetPixel16(int x, int y);
	COLORREF GetPixel24(int x, int y);
	COLORREF GetPixel32(int x, int y);

	COLORREF GetPixel16ByTable555(int x, int y);
	COLORREF GetPixel16ByTable565(int x, int y);
	COLORREF GetPixel32ByTable(int x, int y);
};
#endif //AFX_FASTPIXEL_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_
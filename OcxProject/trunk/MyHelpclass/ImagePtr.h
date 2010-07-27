
#if !defined(AFX_IMAGEPTR_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_)
#define AFX_IMAGEPTR_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CImagePtr
{
protected:
	BYTE** p8Line;
	RGBTRIPLE **p24Line;
	int rowCnt;
	int colCnt;
	int nBPP;
	RGBQUAD* colorTable;
	int maxColor;
public:
	CImagePtr(CImage &image)
	{
		colCnt = image.GetWidth();
		rowCnt = image.GetHeight();
		nBPP = image.GetBPP();
		if(nBPP==8)
		{
			maxColor = image.GetMaxColorTableEntries();
			colorTable = new RGBQUAD[maxColor];
			image.GetColorTable(0, maxColor, colorTable);

			p8Line = new BYTE*[rowCnt];
			int nPitch = image.GetPitch();
			BYTE *pLine = (BYTE*)image.GetBits();
			for(int y = 0; y<rowCnt; y++)
			{
				p8Line[y] = (BYTE*)pLine;
				pLine +=nPitch;
			}
		}
		else if(nBPP==24)
		{
			p24Line = new RGBTRIPLE*[rowCnt];
			int nPitch = image.GetPitch();
			BYTE *pLine = (BYTE*)image.GetBits();
			for(int y=0; y<rowCnt; y++)
			{
				p24Line[y] = (RGBTRIPLE*)pLine;
				pLine += nPitch;
			}
		}
	}

	~CImagePtr(void)
	{
		if(nBPP==8)
		{
			delete [] p8Line;
			delete(colorTable);
		}
		else if(nBPP==24)
		{
			delete [] p24Line;
		}
	}
	int GetWidth(){return colCnt;}
	int GetHeight(){return rowCnt;}
	BYTE GetPixelIndexed(int x, int y)
	{
		return p8Line[y][x];
	}
	void SetPixelIndexed(int x, int y, BYTE pixel)
	{
		p8Line[y][x] = pixel;
	}
	COLORREF GetPixel(int x, int y)
	{
		ASSERT(x>=0&&x<colCnt);
		ASSERT(y>=0&&y<rowCnt);
		int r,g,b;
		if(nBPP == 8)
		{
			r = colorTable[p8Line[y][x]].rgbRed;
			g = colorTable[p8Line[y][x]].rgbGreen;
			b = colorTable[p8Line[y][x]].rgbBlue;
		}
		else if(nBPP ==24)
		{
			r = p24Line[y][x].rgbtRed;
			g = p24Line[y][x].rgbtGreen;
			b = p24Line[y][x].rgbtBlue;
		}
		return RGB(r,g,b);
	}
	int GetGreyPixel(int x, int y)
	{
		ASSERT(x>=0&&x<colCnt);
		ASSERT(y>=0&&y<rowCnt);
		int r,g,b;
		if(nBPP == 8)
		{
			r = colorTable[p8Line[y][x]].rgbRed;
			g = colorTable[p8Line[y][x]].rgbGreen;
			b = colorTable[p8Line[y][x]].rgbBlue;
		}
		else if(nBPP ==24)
		{
			r = p24Line[y][x].rgbtRed;
			g = p24Line[y][x].rgbtGreen;
			b = p24Line[y][x].rgbtBlue;
		}
		return ((r+g+b)/3);		
	}
	int FindNerarColorIndex(int r, int g, int b)
	{
		int n = 0;
		int dist = 10000000;
		int dr, dg, db;
		int d;
		for(int i = 0; i < maxColor; i++)
		{
			dr = r - colorTable[i].rgbRed;
			dg = g - colorTable[i].rgbGreen;
			db = b - colorTable[i].rgbBlue;
			d = dr*dr + dg*dg + db*db;
			if(d == 0) return i;
			if(d<dist) {dist = d; n = i;}
		}
		return n;
	}
	void SetPixel(int x, int y,COLORREF pixel)
	{
		ASSERT(x>=0&&x<colCnt);
		ASSERT(y>=0&&y<rowCnt);
		if(nBPP == 8)
		{
			int r = GetRValue(pixel);
			int g = GetGValue(pixel);
			int b = GetBValue(pixel);
			p8Line[y][x] = FindNerarColorIndex(r,g,b);
		}
		else if(nBPP ==24)
		{
			BYTE &r = p24Line[y][x].rgbtRed;
			BYTE &g = p24Line[y][x].rgbtGreen;
			BYTE &b = p24Line[y][x].rgbtBlue;
			r = GetRValue(pixel);
			g = GetGValue(pixel);
			b = GetBValue(pixel);
		}
	}
	void SetPixelRGB(int x, int y,BYTE red, BYTE green, BYTE blue)
	{
		ASSERT(x>=0&&x<colCnt);
		ASSERT(y>=0&&y<rowCnt);
		if(nBPP == 8)
		{
			p8Line[y][x] = FindNerarColorIndex(red,green,blue);
		}
		else if(nBPP ==24)
		{
			BYTE &r = p24Line[y][x].rgbtRed;
			BYTE &g = p24Line[y][x].rgbtGreen;
			BYTE &b = p24Line[y][x].rgbtBlue;
			r = red;
			g = green;
			b = blue;
		}
	}

};

#endif //AFX_IMAGEPTR_H__674451FF_3A7C_4897_9BFC_0D3F6A0A2E51__INCLUDED_
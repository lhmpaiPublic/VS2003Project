
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CGdiConstruct::CGdiConstruct(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CGdiConstruct::~CGdiConstruct(void)
{
}
//--------------------------------------------------------------
//|
//|윈도우 비트맵으로 모양 만들기(Rgn 저장)
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::SetShapeBitmap(CBitmapHandle hBitmap, COLORREF rgbstart,COLORREF rgbend, HRGN& rgn)
{
	CRgn rgnBitmap;
	memset(&rgnBitmap,0,sizeof(CRgn));
	rgnBitmap.CreateRectRgn(0, 0, 0, 0);
	SIZE bmSize;
	hBitmap.GetSize(bmSize);
	BITMAPINFOHEADER Header32Bit;
	::memset(&Header32Bit, 0, sizeof(Header32Bit));
	Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
	Header32Bit.biWidth   = bmSize.cx;
	Header32Bit.biHeight  = bmSize.cy;
	Header32Bit.biPlanes  = 1;
	Header32Bit.biBitCount  = 32;
	Header32Bit.biCompression = BI_RGB;

	HDC hScreenDC = ::GetDC(NULL);
	HDC hMemDC = ::CreateCompatibleDC(hScreenDC);
	void *pBmpBits = NULL;
	CBitmapHandle h32BitBmp = CreateDIBSection(hMemDC, (BITMAPINFO*)&Header32Bit,	DIB_RGB_COLORS, &pBmpBits, NULL, 0);
	if(h32BitBmp)
	{
		BITMAP bmpInfo32;
		::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
		if(bmpInfo32.bmWidthBytes % 4 > 0)
			bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
		CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hBitmap);
		::BitBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, 0, 0, SRCCOPY);
		::SelectObject(hBmpDC, hOldBmp2);
		::DeleteDC(hBmpDC);
		DWORD dwMaxRect = 100;
		HANDLE hRgnData = ::GlobalAlloc(GHND, sizeof(RGNDATAHEADER) + (sizeof(RECT) * dwMaxRect));
		RGNDATA *pRgnData = (RGNDATA*)::GlobalLock(hRgnData);
		pRgnData->rdh.dwSize = sizeof(RGNDATAHEADER);
		pRgnData->rdh.iType  = RDH_RECTANGLES;
		pRgnData->rdh.nCount = 0;
		pRgnData->rdh.nRgnSize = 0;
		::SetRect(&pRgnData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0);

		BYTE lr = GetRValue(rgbstart);
		BYTE lg = GetGValue(rgbstart);
		BYTE lb = GetBValue(rgbstart);
		BYTE hr = min(0xff, lr+GetRValue(rgbend));
		BYTE hg = min(0xff, lg+GetGValue(rgbend));
		BYTE hb = min(0xff, lb+GetBValue(rgbend));

		BYTE *pPixel = (BYTE*)bmpInfo32.bmBits + ((bmpInfo32.bmHeight - 1) * bmpInfo32.bmWidthBytes);
		int x, y, nStartX;
		long *pRGB;
		RECT *pRect;
		for(y = 0; y < bmpInfo32.bmHeight; y++) 
		{
			for(x = 0; x < bmpInfo32.bmWidth; x++)
			{
				nStartX = x;
				pRGB = (long*)pPixel + x;
				while(x<bmpInfo32.bmWidth)
				{
					BYTE b = GetRValue(*pRGB);
					if(b>=lr&&b<=hr)
					{
						b=GetGValue(*pRGB);
						if(b>lg&&b<=hg)
						{
							b=GetBValue(*pRGB);
							if(b>=lb&&b<=hb)
								break;
						}
					}
					pRGB++;
					x++;
				}
				if(x > nStartX) 
				{
					if(pRgnData->rdh.nCount >= dwMaxRect)
					{
						::GlobalUnlock(hRgnData);
						dwMaxRect += 100;
						hRgnData = ::GlobalReAlloc(hRgnData, sizeof(RGNDATAHEADER)+ (sizeof(RECT) * dwMaxRect), GMEM_MOVEABLE);
						pRgnData = (RGNDATA*)::GlobalLock(hRgnData);     
					}
					pRect = (RECT*)&pRgnData->Buffer;
					::SetRect(pRect + pRgnData->rdh.nCount, nStartX, y, x, y + 1);  
					if(nStartX < pRgnData->rdh.rcBound.left) 
						pRgnData->rdh.rcBound.left = nStartX;
					if(y < pRgnData->rdh.rcBound.top) 
						pRgnData->rdh.rcBound.top = y;
					if(x > pRgnData->rdh.rcBound.right) 
						pRgnData->rdh.rcBound.right = x;
					if(y + 1 > pRgnData->rdh.rcBound.bottom) 
						pRgnData->rdh.rcBound.bottom = y + 1;
					pRgnData->rdh.nCount++;
					if(pRgnData->rdh.nCount == 2000)
					{
						CRgn NewRgn;
						if(NewRgn.CreateFromData(NULL, sizeof(RGNDATAHEADER) + (sizeof(RECT) * dwMaxRect), pRgnData))
						{
							rgnBitmap.CombineRgn(NewRgn.m_hRgn, RGN_OR);
							rgn=NULL;
							rgn=rgnBitmap.Detach();
						}
						pRgnData->rdh.nCount=0;
						SetRect(&pRgnData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0);
					}
				}
			}
			pPixel -= bmpInfo32.bmWidthBytes;
		}
		CRgn NewRgn;
		if(NewRgn.CreateFromData(NULL, sizeof(RGNDATAHEADER) + (sizeof(RECT) * dwMaxRect), pRgnData))
		{
			rgnBitmap.CombineRgn(NewRgn.m_hRgn, RGN_OR);
			rgn=NULL;
			rgn=rgnBitmap.Detach();
		}
		::GlobalUnlock(hRgnData);
		::GlobalFree(hRgnData);

		::SelectObject(hMemDC, hOldBmp);
		::DeleteObject(h32BitBmp);
	}
	::DeleteDC(hMemDC);
	::ReleaseDC(NULL, hScreenDC);
	if(rgn)
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::ImageLoadRgn(HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, HRGN& rgn)
//=============================================================================
{
	BOOL bResult = FALSE;
	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;
	hSource = FindResource(hModule, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return bResult;
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return bResult;
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return bResult;
	}
	nSize = (UINT)SizeofResource(hModule, hSource);
	IStream* pStream = NULL;
	if(CreateStreamOnHGlobal(NULL, TRUE,(LPSTREAM*)&pStream) == S_OK)
	{
		CImage Texture;
		ULONG ulWrite = 0;
		pStream->Write(lpVoid,nSize,&ulWrite);
		Texture.Load(pStream);
		CBitmapHandle hbit;
		hbit=(HBITMAP)Texture.Detach();
		if(SetShapeBitmap(hbit,RGB(254,254,254),RGB(255,255,255),rgn))
			bResult=TRUE;
		hbit.DeleteObject();
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return bResult;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::SkinLoad( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, CBitmapHandle& hbitmap)
//=============================================================================
{
	hbitmap=NULL;
	BOOL bResult = FALSE;

	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;
	hSource = FindResource(hModule, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return bResult;
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return bResult;
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return bResult;
	}
	nSize = (UINT)SizeofResource(hModule, hSource);
	IStream* pStream = NULL;
	if(CreateStreamOnHGlobal(NULL, TRUE,(LPSTREAM*)&pStream) == S_OK)
	{
		CImage Texture;
		ULONG ulWrite = 0;
		pStream->Write(lpVoid,nSize,&ulWrite);
		Texture.Load(pStream);
		hbitmap=(HBITMAP)Texture.Detach();
		if(hbitmap)
			bResult=TRUE;
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return bResult;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::ImageLoadButton( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, vecbmBut& vechbit)
//=============================================================================
{
	CBitmapHandle hbit;
	BOOL bResult = FALSE;

	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;
	hSource = FindResource(hModule, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return bResult;
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return bResult;
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return bResult;
	}
	nSize = (UINT)SizeofResource(hModule, hSource);
	IStream* pStream = NULL;
	if(CreateStreamOnHGlobal(NULL, TRUE,(LPSTREAM*)&pStream) == S_OK)
	{
		CImage Texture;
		ULONG ulWrite = 0;
		pStream->Write(lpVoid,nSize,&ulWrite);
		Texture.Load(pStream);
		hbit=(HBITMAP)Texture.Detach();
		if(DivideHbitmap(hbit,vechbit))
			bResult=TRUE;
		hbit.DeleteObject();
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return bResult;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::DivideHbitmap(CBitmapHandle hbit, vecbmBut& vechbit)
{
	SIZE bmSize;
	hbit.GetSize(bmSize);
	LONG width=bmSize.cx/BUT_MAXNUM;
	LONG Height=bmSize.cy;
	BITMAPINFOHEADER Header32Bit;
	::memset(&Header32Bit, 0, sizeof(Header32Bit));
	Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
	Header32Bit.biWidth   = width;
	Header32Bit.biHeight  = Height;
	Header32Bit.biPlanes  = 1;
	Header32Bit.biBitCount  = 32;
	Header32Bit.biCompression = BI_RGB;

	HDC hdc = GetDC(NULL);
	HDC hMemDC = ::CreateCompatibleDC(hdc);
	HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
	CBitmapHandle hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hbit);
	for(int bt = 0; bt<BUT_MAXNUM; bt++)
	{
		void *pBmpBits = NULL;
		CBitmapHandle h32BitBmp;
		if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
			//if(h32BitBmp)
		{
			BITMAP bmpInfo32;
			::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
			if(bmpInfo32.bmWidthBytes % 4 > 0)
				bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
			CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
			::StretchBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, width*bt, 0, width,Height, SRCCOPY);
			::SelectObject(hMemDC, hOldBmp);
			vechbit.push_back(h32BitBmp);
		}
	}
	::SelectObject(hBmpDC, hOldBmp2);
	::DeleteDC(hBmpDC);
	::DeleteDC(hMemDC);
	if(vechbit.size()==BUT_MAXNUM)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CGdiConstruct::ImagefileLoad(LPCTSTR filename, HBITMAP& hbit)
//=============================================================================
{
	hbit=NULL;
	//MapDialogRect()
	IPicture *p;
	IStream * s;
	HGLOBAL hG;
	void *pp;
	FILE *fp;
	fp = _tfopen(filename,_T("rb"));
	if(!fp) return FALSE;
	fseek(fp, 0, SEEK_END);
	int fs = ftell(fp);
	fseek(fp,0, SEEK_SET);
	hG = GlobalAlloc(GPTR, fs);
	if(!hG)
	{
		fclose(fp); return FALSE;
	}
	pp=(void*)hG;
	fread(pp,1,fs,fp);
	fclose(fp);
	CreateStreamOnHGlobal(hG, false, &s);
	if(!s)
	{
		GlobalFree(hG); return FALSE;
	}

	OleLoadPicture(s,0,false, IID_IPicture, (void**)&p);
	if(!p)
	{
		s->Release(); GlobalFree(hG); return FALSE;
	}
	s->Release();	GlobalFree(hG);

	OLE_HANDLE hB=NULL;
	p->get_Handle(&hB);
	hbit = (HBITMAP)CopyImage((HANDLE)hB, IMAGE_BITMAP, 0,0, LR_COPYRETURNORG);
	p->Release();
	return TRUE;
}
BOOL CGdiConstruct::MakePalettte(CClientDC dc, CBitmapHandle hbit, CPaletteHandle& hpalette)
{
	// 화상 파일 정보를 취득
	DIBSECTION ds;
	::GetObject(hbit, sizeof(DIBSECTION), &ds);
	// 화상의 색 가지수를 취득
	int nColors;
	if(ds.dsBmih.biClrUsed != 0)
		nColors = ds.dsBmih.biClrUsed;
	else
		nColors = 1 << ds.dsBmih.biBitCount;
	// 화상에 적절한 팔레트를 작성
	if(nColors > 256)
	{
		// 색 가지수가256색보다 많은 경우는 하프톤 팔레트를 작성
		hpalette.CreateHalftonePalette(dc);
	}
	else
	{
		// 색 가지수가256색 이하의 경우는 커스텀 팔레트를 작성
		RGBQUAD* pRGB = new RGBQUAD[nColors];
		CDC dcMem;
		dcMem.CreateCompatibleDC(dc);
		HBITMAP hOldBitmap = dcMem.SelectBitmap(hbit);
		dcMem.GetDIBColorTable(0, nColors, pRGB);
		dcMem.SelectBitmap(hOldBitmap);
		UINT nSize = sizeof(LOGPALETTE) + (sizeof(PALETTEENTRY) * (nColors - 1));
		LOGPALETTE* pLP = (LOGPALETTE*) new BYTE[nSize];
		pLP->palVersion = 0x300;
		pLP->palNumEntries = nColors;
		for(int i=0; i<nColors; i++)
		{
			pLP->palPalEntry[i].peRed = pRGB[i].rgbRed;
			pLP->palPalEntry[i].peGreen = pRGB[i].rgbGreen;
			pLP->palPalEntry[i].peBlue = pRGB[i].rgbBlue;
			pLP->palPalEntry[i].peFlags = 0;
		}
		hpalette.CreatePalette(pLP);
		delete[] pLP;
		delete[] pRGB;
	}
	return TRUE;
}
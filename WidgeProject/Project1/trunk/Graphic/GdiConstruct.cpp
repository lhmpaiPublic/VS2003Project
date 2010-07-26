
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
	memset(&rgn,0,sizeof(_BitRgn));
	CRgn rgnBitmap;
	memset(&rgnBitmap,0,sizeof(CRgn));
	//CRgn rgnBitmap; // 비트맵에서 추출한 영역을 저장하는 변수
	rgnBitmap.CreateRectRgn(0, 0, 0, 0);
	SIZE bmSize;
	hBitmap.GetSize(bmSize);
	//	BITMAP bmpInfo;
	//	::GetObject(hBitmap, sizeof(bmpInfo), &bmpInfo);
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
							//rgn = CreateRectRgn(0, 0, 0, 0);
							rgnBitmap.CombineRgn(NewRgn.m_hRgn, RGN_OR);
							//CombineRgn(rgn, rgnBitmap.Detach(), 0, RGN_COPY);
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
			//rgn = CreateRectRgn(0, 0, 31, 31);
			rgnBitmap.CombineRgn(NewRgn.m_hRgn, RGN_OR);
			//CombineRgn(rgn, rgnBitmap.Detach(), 0, RGN_COPY);
			rgn=rgnBitmap.Detach();
		}
		::GlobalUnlock(hRgnData);
		::GlobalFree(hRgnData);

		::SelectObject(hMemDC, hOldBmp);
		::DeleteObject(h32BitBmp);
	}
	::DeleteDC(hMemDC);
	::ReleaseDC(NULL, hScreenDC);
	if(!rgnBitmap.IsNull())
	{
		return TRUE;
	}
	return FALSE;
}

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
		return(FALSE);
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return(FALSE);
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
		SetShapeBitmap(hbit,RGB(254,254,254),RGB(255,255,255),rgn);
		hbit.DeleteObject();
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}
BOOL CGdiConstruct::ImageLoadButton( HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType, vecBut& vechbit)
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
		return(FALSE);
	}
	hGlobal = LoadResource(hModule, hSource);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return(FALSE);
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
		DivideHbitmap(hbit,vechbit);
		hbit.DeleteObject();
	}
	if(pStream)
	{
		pStream->Release();
	}
	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}
BOOL CGdiConstruct::DivideHbitmap(CBitmapHandle hbit, vecBut& vechbit)
{
	//BITMAP bmpInfo;
	//::GetObject(hbit, sizeof(bmpInfo), &bmpInfo);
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
		//h32BitBmp= CreateDIBSection(hMemDC, (BITMAPINFO*)&Header32Bit,	DIB_RGB_COLORS, &pBmpBits, NULL, 0);
		if(h32BitBmp.CreateDIBSection(hMemDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
			//if(h32BitBmp)
		{
			BITMAP bmpInfo32;
			::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
			if(bmpInfo32.bmWidthBytes % 4 > 0)
				bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
		//	SelectClipRgn(hMemDC,hrgn);
			CBitmapHandle hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
			::StretchBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, width*bt, 0, width,Height, SRCCOPY);
			::SelectObject(hMemDC, hOldBmp);
			//::SelectClipRgn(hMemDC, NULL);
			vechbit.push_back(h32BitBmp);
		}
	}
	::SelectObject(hBmpDC, hOldBmp2);
	::DeleteDC(hBmpDC);
	::DeleteDC(hMemDC);
	if(vechbit.size()==3)
		return TRUE;
	return FALSE;
}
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
void CGdiConstruct::Draw(HDC hdc,CBitmapHandle hbit, COLORREF alpha)
{
	CImage Texture;
	Texture.Attach(hbit);
	if(!Texture.IsNull())
	{
		//Texture.BitBlt(hdc,0,0,rc.right-rc.left, rc.bottom-rc.top,0,0,SRCCOPY);
		Texture.TransparentBlt(hdc,0,0,Texture.GetWidth(), Texture.GetHeight(),0,0,Texture.GetWidth(), Texture.GetHeight(),alpha);
	}
	Texture.Detach();
}
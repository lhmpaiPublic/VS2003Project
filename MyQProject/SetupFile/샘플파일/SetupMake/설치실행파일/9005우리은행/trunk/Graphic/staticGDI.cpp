
#include "StdAfx.h"
#include <afxinet.h>
#include <windows.h>
//stringstream은 sstream 헤더파일에 정의 되어 있습니다
#include <sstream> 

HMODULE  CStaticGDI::hUse=NULL;
CString CStaticGDI::OSversion="";
BOOL CStaticGDI::bOutLibrary=FALSE;
/************************************************************************/
/* 윈도우를 그림 모양으로 자르기                                                              */
/************************************************************************/
void CStaticGDI::SetShapeBitmap(HWND hwnd, HBITMAP hBitmap, COLORREF clrTransparent,COLORREF cTolerance,BOOL bRedraw)
{
	CRgn rgnBitmap; // 비트맵에서 추출한 영역을 저장하는 변수

	if(hBitmap == NULL)
	{
		return;
	}
	if(rgnBitmap.m_hObject)
	{
		rgnBitmap.DeleteObject();
	}
	rgnBitmap.CreateRectRgn(0, 0, 0, 0);
	BITMAP bmpInfo;
	::GetObject(hBitmap, sizeof(bmpInfo), &bmpInfo);
	BITMAPINFOHEADER Header32Bit;
	::memset(&Header32Bit, 0, sizeof(Header32Bit));
	Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
	Header32Bit.biWidth   = bmpInfo.bmWidth;
	Header32Bit.biHeight  = bmpInfo.bmHeight;
	Header32Bit.biPlanes  = 1;
	Header32Bit.biBitCount  = 32;
	Header32Bit.biCompression = BI_RGB;

	HDC hScreenDC = ::GetDC(NULL);
	HDC hMemDC = ::CreateCompatibleDC(hScreenDC);
	void *pBmpBits = NULL;
	HBITMAP h32BitBmp = CreateDIBSection(hMemDC, (BITMAPINFO*)&Header32Bit,	DIB_RGB_COLORS, &pBmpBits, NULL, 0);
	if(h32BitBmp)
	{
		BITMAP bmpInfo32;
		::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
		if(bmpInfo32.bmWidthBytes % 4 > 0)
			bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
		HBITMAP hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
		HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		HBITMAP hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hBitmap);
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

		BYTE lr = GetRValue(clrTransparent);
		BYTE lg = GetGValue(clrTransparent);
		BYTE lb = GetBValue(clrTransparent);
		BYTE hr = min(0xff, lr+GetRValue(cTolerance));
		BYTE hg = min(0xff, lg+GetGValue(cTolerance));
		BYTE hb = min(0xff, lb+GetBValue(cTolerance));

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
							rgnBitmap.CombineRgn(&rgnBitmap, &NewRgn, RGN_OR);
							NewRgn.DeleteObject();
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
			rgnBitmap.CombineRgn(&rgnBitmap, &NewRgn, RGN_OR);
			NewRgn.DeleteObject();
		}
		::GlobalUnlock(hRgnData);
		::GlobalFree(hRgnData);

		::SelectObject(hMemDC, hOldBmp);
		::DeleteObject(h32BitBmp);
	}
	::DeleteDC(hMemDC);
	::ReleaseDC(NULL, hScreenDC);
	::SetWindowPos(hwnd, NULL, 0, 0, bmpInfo.bmWidth, bmpInfo.bmHeight, SWP_NOZORDER | SWP_NOMOVE);
	::SetWindowRgn(hwnd, rgnBitmap, bRedraw);
}
/************************************************************************/
/* 윈도우를 그림 모양으로 자르기                                                              */
/************************************************************************/
void CStaticGDI::SetShapeBitmap(HWND hwnd, CImage* image, COLORREF clrTransparent,COLORREF cTolerance,BOOL bRedraw)
{
	CRgn rgnBitmap; // 비트맵에서 추출한 영역을 저장하는 변수

	if(image->IsNull())
	{
		return;
	}
	if(rgnBitmap.m_hObject)
	{
		rgnBitmap.DeleteObject();
	}
	rgnBitmap.CreateRectRgn(0, 0, 0, 0);
	//BITMAP bmpInfo;
	//::GetObject(hBitmap, sizeof(bmpInfo), &bmpInfo);
	BITMAPINFOHEADER Header32Bit;
	::memset(&Header32Bit, 0, sizeof(Header32Bit));
	Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
	Header32Bit.biWidth   = image->GetWidth();
	Header32Bit.biHeight  = image->GetHeight();
	Header32Bit.biPlanes  = 1;
	Header32Bit.biBitCount  = 32;
	Header32Bit.biCompression = BI_RGB;

	HDC hScreenDC = ::GetDC(NULL);
	HDC hMemDC = ::CreateCompatibleDC(hScreenDC);
	void *pBmpBits = NULL;
	HBITMAP h32BitBmp = CreateDIBSection(hMemDC, (BITMAPINFO*)&Header32Bit,	DIB_RGB_COLORS, &pBmpBits, NULL, 0);
	if(h32BitBmp)
	{
		BITMAP bmpInfo32;
		::GetObject(h32BitBmp, sizeof(bmpInfo32), &bmpInfo32);
		if(bmpInfo32.bmWidthBytes % 4 > 0)
			bmpInfo32.bmWidthBytes += (4 - (bmpInfo32.bmWidthBytes % 4));
		HBITMAP hOldBmp = (HBITMAP)::SelectObject(hMemDC, h32BitBmp);
		//HDC hBmpDC = ::CreateCompatibleDC(hMemDC);
		//HBITMAP hOldBmp2 = (HBITMAP)::SelectObject(hBmpDC, hBitmap);
		//::BitBlt(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight,hBmpDC, 0, 0, SRCCOPY);
		image->Draw(hMemDC, 0, 0, bmpInfo32.bmWidth, bmpInfo32.bmHeight);
		//::SelectObject(hBmpDC, hOldBmp2);
		//::DeleteDC(hBmpDC);
		DWORD dwMaxRect = 100;
		HANDLE hRgnData = ::GlobalAlloc(GHND, sizeof(RGNDATAHEADER) + (sizeof(RECT) * dwMaxRect));
		RGNDATA *pRgnData = (RGNDATA*)::GlobalLock(hRgnData);
		pRgnData->rdh.dwSize = sizeof(RGNDATAHEADER);
		pRgnData->rdh.iType  = RDH_RECTANGLES;
		pRgnData->rdh.nCount = 0;
		pRgnData->rdh.nRgnSize = 0;
		::SetRect(&pRgnData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0);

		BYTE lr = GetRValue(clrTransparent);
		BYTE lg = GetGValue(clrTransparent);
		BYTE lb = GetBValue(clrTransparent);
		BYTE hr = min(0xff, lr+GetRValue(cTolerance));
		BYTE hg = min(0xff, lg+GetGValue(cTolerance));
		BYTE hb = min(0xff, lb+GetBValue(cTolerance));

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
							rgnBitmap.CombineRgn(&rgnBitmap, &NewRgn, RGN_OR);
							NewRgn.DeleteObject();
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
			rgnBitmap.CombineRgn(&rgnBitmap, &NewRgn, RGN_OR);
			NewRgn.DeleteObject();
		}
		::GlobalUnlock(hRgnData);
		::GlobalFree(hRgnData);

		::SelectObject(hMemDC, hOldBmp);
		::DeleteObject(h32BitBmp);
	}
	::DeleteDC(hMemDC);
	::ReleaseDC(NULL, hScreenDC);
	::SetWindowPos(hwnd, NULL, 0, 0, Header32Bit.biWidth, Header32Bit.biHeight, SWP_NOZORDER|SWP_NOMOVE);
	::SetWindowRgn(hwnd, rgnBitmap, bRedraw);

}
//**----------------------------------------------------------
//** 마스크 만들기
//**----------------------------------------------------------
void CStaticGDI::PrepareMask( CBitmap* pBmpSource,
							  CBitmap* pBmpMask,
							  COLORREF clrpTransColor, // Pass null if unknown
							  int iTransPixelX,      // = 0
							  int iTransPixelY       // = 0
							  )
{
	BITMAP bm;

	//비트맵 정보 구한다
	pBmpSource->GetObject(sizeof(BITMAP), &bm);

	// 마크스 비트맵 생성
	pBmpMask->DeleteObject();
	pBmpMask->CreateBitmap( bm.bmWidth, bm.bmHeight, 1, 1, NULL);

	//비트맵 dc 생성
	CDC hdcSrc, hdcDst;

	hdcSrc.CreateCompatibleDC(NULL);
	hdcDst.CreateCompatibleDC(NULL);

	// Load the bitmaps into memory DC
	CBitmap* hbmSrcT = (CBitmap*) hdcSrc.SelectObject(pBmpSource);
	CBitmap* hbmDstT = (CBitmap*) hdcDst.SelectObject(pBmpMask);

	// Dynamically get the transparent color
	COLORREF clrTrans;
	if (clrpTransColor == NULL)
	{
		// User did not specify trans color so get it from bmp
		clrTrans = hdcSrc.GetPixel(iTransPixelX, iTransPixelY);
	}
	else
	{
		clrTrans = clrpTransColor;
	}

	// Change the background to trans color
	//백그라운드 색 변환
	COLORREF clrSaveBk  = hdcSrc.SetBkColor(clrTrans);

	// This call sets up the mask bitmap.
	hdcDst.BitBlt(0,0,bm.bmWidth, bm.bmHeight, &hdcSrc,0,0,SRCCOPY);

	
	COLORREF clrSaveDstText = hdcSrc.SetTextColor(RGB(255,255,255));
	hdcSrc.SetBkColor(RGB(0,0,0));

	hdcSrc.BitBlt(0,0,bm.bmWidth, bm.bmHeight, &hdcDst,0,0,SRCAND);

	// Clean up by deselecting any objects, and delete the
	// DC's.
	hdcDst.SetTextColor(clrSaveDstText);

	hdcSrc.SetBkColor(clrSaveBk);
	hdcSrc.SelectObject(hbmSrcT);
	hdcDst.SelectObject(hbmDstT);

	hdcSrc.DeleteDC();
	hdcDst.DeleteDC();
}
BOOL CStaticGDI::ImageLoad(HMODULE hModule,UINT ResourceName, LPCSTR ResourceType,CImage& image)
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
	if(LoadPictureData((BYTE*)hGlobal, nSize,image)) bResult = TRUE;

	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}
BOOL CStaticGDI::ImageLoad(UINT ResourceName, LPCSTR ResourceType,CImage& image)
//=============================================================================
{
	BOOL bResult = FALSE;

	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;
	hSource = FindResource(hUse, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return(FALSE);
	}
	hGlobal = LoadResource(hUse, hSource);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return(FALSE);
	}
	nSize = (UINT)SizeofResource(hUse, hSource);
	if(LoadPictureData((BYTE*)hGlobal, nSize,image)) bResult = TRUE;

	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}

BOOL CStaticGDI::LoadPictureData(BYTE *pBuffer, int nSize, CImage& image)
//=============================================================================
{
	BOOL bResult = FALSE;
	HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, nSize);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	void* pData = GlobalLock(hGlobal);
	memcpy(pData, pBuffer, nSize);
	GlobalUnlock(hGlobal);
	IStream* pStream = NULL;
	if(CreateStreamOnHGlobal(hGlobal, TRUE, &pStream) == S_OK)
	{
		if ( !image.IsNull() )
			image.Destroy();
		image.Load(pStream);

		pStream->Release();
		pStream = NULL;
		bResult = TRUE;
	}
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return(bResult);
}
BOOL CStaticGDI::ResourceMakeFile(UINT ResourceName, LPCSTR ResourceType,UINT FileName, LPCTSTR szMakePath)
//=============================================================================
{
	BOOL bResult = FALSE;
	HGLOBAL		hGlobal = NULL;
	HRSRC		hSource = NULL;
	LPVOID		lpVoid  = NULL;
	int			nSize   = 0;

	hSource = FindResource(hUse, MAKEINTRESOURCE(ResourceName), ResourceType);
	if(hSource == NULL)
	{
		return(FALSE);
	}
	hGlobal = LoadResource(hUse, hSource);
	if(hGlobal == NULL)
	{
		return(FALSE);
	}
	lpVoid = LockResource(hGlobal);
	if(lpVoid == NULL)
	{
		return(FALSE);
	}
	nSize = (UINT)SizeofResource(hUse, hSource);
	TCHAR szMakeFileName[MAX_PATH]={0,};
	CString str="";
	str.LoadString(hUse,FileName);
	sprintf(szMakeFileName,"%s\\%s",szMakePath,str);
	if(DataMakeFile(lpVoid, nSize,szMakeFileName)) bResult = TRUE;

	UnlockResource(hGlobal); // 16Bit Windows Needs This
	FreeResource(hGlobal); // 16Bit Windows Needs This (32Bit - Automatic Release)
	return TRUE;
}
BOOL CStaticGDI::ResourceRemoveFile(UINT FileName, LPCTSTR szMakePath)
//=============================================================================
{
	TCHAR szRemoveFileName[MAX_PATH]={0,};
	CString str="";
	str.LoadString(hUse,FileName);
	sprintf(szRemoveFileName,"%s\\%s",szMakePath,str);
	_SFILE::RemveFile(szRemoveFileName);
	return TRUE;
}
BOOL CStaticGDI::InstallFileCopyRemove(UINT FileName, LPCTSTR szMakePath,BOOL Del)
//=============================================================================
{
	TCHAR LocalPath[MAX_PATH];
	memset(LocalPath,0,sizeof(TCHAR)*MAX_PATH);
	::SHGetSpecialFolderPath( NULL, LocalPath, CSIDL_SYSTEM , TRUE );

	TCHAR szOldFileName[MAX_PATH]={0,};
	TCHAR szNewFileName[MAX_PATH]={0,};
	CString str="";
	str.LoadString(hUse,FileName);
	sprintf(szNewFileName,"%s\\%s",LocalPath,str);
	sprintf(szOldFileName,"%s\\%s",szMakePath,str);
	if(_SFILE::FileRemoveCopy(szOldFileName,szNewFileName,Del))
		return TRUE;
	return FALSE;
}
BOOL CStaticGDI::DataMakeFile(LPVOID pBuffer, int nSize, LPCTSTR szMakeFileName)
//=============================================================================
{
	HANDLE	hFile;
	DWORD	dwBytesWritten=nSize;
	BOOL bResult = FALSE;
	hFile = CreateFile( (LPTSTR) szMakeFileName,  // file name 
		GENERIC_READ | GENERIC_WRITE,			// open for read/write 
		0,										// do not share 
		NULL,									// default security 
		CREATE_ALWAYS,							// overwrite existing file
		FILE_ATTRIBUTE_NORMAL,					// normal file 
		NULL );									// no template 

	if( hFile == INVALID_HANDLE_VALUE)
	{ 
		return FALSE;
	} 
	bResult = WriteFile(hFile, pBuffer,nSize, &dwBytesWritten,NULL ); 	
	CloseHandle(hFile); 
	return(bResult);
}
BOOL CStaticGDI::EditSettingPos(CWnd* p, CWnd* pWnd, DWORD pos)
{
	BOOL retype=FALSE;
	if(hUse)
	{
		if(pWnd)
		{
			CString str;
			vector<int> data;
			str.LoadString(hUse,pos);
			_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
			RECT rcp;
			p->GetClientRect(&rcp);
			if(data.size())
			{
				if(data[0])
				{
					pWnd->SetWindowPos(p,rcp.left+data[1],rcp.top+data[2],data[3],data[4], SWP_NOZORDER);
					retype=TRUE;
				}
				else
					pWnd->SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
				data.clear();
			}
			else
				pWnd->SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
		}
	}
	return retype;
}
BOOL CStaticGDI::RIDIOSettingPos(CWnd* p, CWnd* pWnd, DWORD pos)
{
	BOOL retype=FALSE;
	if(hUse)
	{
		if(pWnd)
		{
			CString str;
			vector<int> data;
			str.LoadString(CStaticGDI::hUse,pos);
			_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
			RECT rcp;
			p->GetClientRect(&rcp);
			if(data.size())
			{
				if(data[0])
				{
					pWnd->SetWindowPos(p,rcp.left+data[1],rcp.top+data[2],data[3],data[4], SWP_NOSIZE|SWP_NOZORDER);
					retype=TRUE;
				}
				else
					pWnd->SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
				data.clear();
			}
			else
				pWnd->SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
		}
	}
	return retype;
}

BOOL CStaticGDI::SetWaitTime(DWORD wait)
{
	HANDLE hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	if(hEvent)
	{
		WaitForSingleObject(hEvent,wait);
		CloseHandle(hEvent);
		return TRUE;
	}
	return FALSE;
}
CString CStaticGDI::GetResourceNumString(DWORD resource,BYTE num)
{
	std::stringstream s;
	CString st;
	st.LoadString(hUse,resource);
	s << st;
	int count=0;
	while(1) 
	{ 
		char c[100]; 
		s >> c; 
		if( s.fail() ) 
			break; 
		if(num==count)
		{
			return c;
		}
		count++;
	} 
	CString st2;
	st2=s.str().c_str();
	return "";
}
#include <comutil.h>
HRESULT CStaticGDI::GetPostData(LPVARIANT pvPostData,CString postdata)
{
	HRESULT hr;
	LPSAFEARRAY psa;

	CString postInfo = postdata;
	LPCTSTR cszPostData = (LPCTSTR)postInfo;
	UINT cElems = lstrlen(cszPostData);
	LPSTR pPostData;
	if(!pvPostData)
		return E_POINTER;
	VariantInit(pvPostData);
	psa = SafeArrayCreateVector(VT_UI1,0,cElems);
	if(!psa)
		return E_OUTOFMEMORY;
	hr = SafeArrayAccessData(psa,(LPVOID*)&pPostData);
	memcpy(pPostData,cszPostData,cElems);
	hr = SafeArrayUnaccessData(psa);
	V_VT(pvPostData) = VT_ARRAY | VT_UI1;
	V_ARRAY(pvPostData) = psa;
	return NOERROR;
}
BOOL CStaticGDI::MyPostUrl(CString sUrl,CString hidedata)
{
	HRESULT hr;
	IWebBrowser2* pWebBrowser=NULL;
	if(pWebBrowser!=NULL)
	{
		pWebBrowser->Quit();
		pWebBrowser->Release();
		pWebBrowser=NULL;
	}
	if(FAILED(hr=CoInitialize(NULL)))
		return FALSE;
	if(FAILED(hr=::CoCreateInstance(CLSID_InternetExplorer,NULL,CLSCTX_LOCAL_SERVER,IID_IWebBrowser2,(void**)&pWebBrowser)))
	{
		CoUninitialize();
	}
	CString strHeader, strTarget;
	strHeader = "Content-Type: application/x-www-form-urlencoded\r\n";
	strTarget = "_top";
	VARIANT vtHeader={0};
	VARIANT vtPostData={0};
	VARIANT vtTarget={0};
	VARIANT vtEmpty={0};

	vtHeader.vt=VT_BSTR;
	vtHeader.bstrVal=strHeader.AllocSysString();

	vtTarget.vt=VT_BSTR;
	vtTarget.bstrVal=strTarget.AllocSysString();

	::VariantInit(&vtEmpty); //Variant 초기화
	GetPostData(&vtPostData,hidedata);

	pWebBrowser->put_Visible(VARIANT_TRUE);
	hr=pWebBrowser->Navigate(sUrl.AllocSysString(),&vtEmpty,&vtTarget,&vtPostData,&vtHeader);

	if(SUCCEEDED(hr))
	{

	}
	else
	{
		CString msg="HyperLink Error";
		if(E_INVALIDARG==hr) msg+=":Out of memory.";
		MessageBeep(MB_ICONEXCLAMATION);
		MessageBox(NULL,msg,"MYQ",MB_ICONEXCLAMATION|MB_OK);
	}
	SysFreeString(vtHeader.bstrVal);
	SysFreeString(vtTarget.bstrVal);
	pWebBrowser->Release();
	CoUninitialize();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|투명윈도우 설정
//|
//---------------------------------------------------------------
BOOL CStaticGDI::SetMyLayeredWindowAttrbutes(HWND hWnd, COLORREF crKey, BYTE Alpha, DWORD flag)
{
	SetWindowLong(hWnd, GWL_EXSTYLE, GetWindowLong(hWnd, GWL_EXSTYLE)|WS_EX_LAYERED);
	BOOL b=SetLayeredWindowAttributes(hWnd, crKey, Alpha, flag);
	return b;
}
BOOL CStaticGDI::ResourceLoadLibrary(LPCTSTR res)
{
	if(res!=NULL)
	{
		if(hUse&&bOutLibrary)
		{
			FreeLibrary(hUse);
			hUse=NULL;
		}
		hUse  = LoadLibrary(res);
		if(hUse)
		{
			bOutLibrary=TRUE;
			return TRUE;
		}
	}
	else
	{
		hUse  = AfxGetResourceHandle();
		if(hUse)
		{
			bOutLibrary=FALSE;
			return TRUE;
		}
	}
	return FALSE;
}
void CStaticGDI::ResourceFreeLibrary()
{
	if(hUse&&bOutLibrary)
	{
		FreeLibrary(hUse); bOutLibrary=FALSE;
	}
	 hUse=NULL;
}
BOOL CStaticGDI::SettingMask(HWND hwnd, DWORD mask, COLORREF TansColor1,COLORREF TansColor2)
{
	if(CStaticGDI::hUse)
	{
		CImage Image1;
		if(ImageLoad(hUse,mask,"IMAGE",Image1))
		{
			if(!Image1.IsNull())
			{
				SetShapeBitmap(hwnd,HBITMAP(Image1),TansColor1,TansColor2,TRUE);
				Image1.Destroy();;
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CStaticGDI::SettingMask(HWND hwnd, CImage* image, COLORREF TansColor1,COLORREF TansColor2)
{
	if(!image->IsNull())
	{
		SetShapeBitmap(hwnd, image,TansColor1,TansColor2,TRUE);
		return TRUE;
	}
	return FALSE;
}
BOOL CStaticGDI::SettingMask(HWND owhwnd, HWND hwnd, DWORD mask, COLORREF TansColor1,COLORREF TansColor2)
{
	if(CStaticGDI::hUse)
	{
		CImage Image;
		CBitmap mpMask;
		if(ImageLoad(CStaticGDI::hUse,mask,"IMAGE",Image))
		{
			if(!Image.IsNull())
			{
				mpMask.Attach(HBITMAP(Image));
				SetShapeBitmap(hwnd,mpMask,TansColor1,TansColor2,TRUE);
				mpMask.Detach();
				Image.Destroy();
				return TRUE;
			}
		}
	}
	return FALSE;
}

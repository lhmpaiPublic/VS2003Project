
#include "StdAfx.h"
#include <afxinet.h>
#include <windows.h>
#include "../MyQWidgetDlg.h"
//stringstream은 sstream 헤더파일에 정의 되어 있습니다
#include <sstream> 
#include "../PopupDlg/AutoLoginDlg.h"

HMODULE  CStaticGDI::hUse=NULL;
CMyQWidgetDlg* CStaticGDI::pMainWnd=NULL;

LONG CStaticGDI::WinWidth=0;
LONG CStaticGDI::WinHeight=0;
BOOL CStaticGDI::bforeground=FALSE;
BOOL CStaticGDI::bWinRc=FALSE;
BOOL CStaticGDI::bMemoryType=FALSE;
/************************************************************************/
/* 윈도우를 그림 모양으로 자르기                                                              */
/************************************************************************/
void CStaticGDI::SetShapeBitmap(HWND hwnd, HBITMAP hBitmap, COLORREF clrTransparent,COLORREF cTolerance,BOOL bRedraw,BOOL bMainSize)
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
	if(bMainSize)
	{
		WinWidth=Header32Bit.biWidth;
		WinHeight=Header32Bit.biHeight;
	}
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
		int rte =	rgnBitmap.CombineRgn(&rgnBitmap, &NewRgn, RGN_OR);
		CRect box(0, 0, 0, 0);
		GetRgnBox((HRGN)NewRgn.m_hObject, &box);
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
BOOL CStaticGDI::MainWndRect(RECT* r)
{
	if(pMainWnd)
	{
		pMainWnd->GetWindowRect(r); return TRUE;
	}
	return FALSE;
}
#define  AUTOLINK_PLUS	10
BOOL CStaticGDI::MyShellExecute(WORD flag, DWORD url)
{
	CString str="",str2="";
	if(flag&BUTTON_LINK)
	{
		str.LoadString(hUse, url); 	str2.LoadString(hUse,IDS_MYQLINK_MAIN);
		if((flag&BUTTON_AUTOLINK)&&str2.GetLength())
		{
			TCHAR buff[MAX_PATH];
			memset(buff,0,MAX_PATH);
			CString define;
			define.LoadString(CStaticGDI::hUse, IDS_TOOLTIP_MAIN_DEFINE);
			if(CAutoLoginDlg::autolog->bAutoLogin)
			{
				if(url==IDS_MYQLINK_0)
				{
					if(define.Compare("홈")==0)
					{
						sprintf(buff,"part=%s&list=%s",CAutoLoginDlg::autolog->uPass, CAutoLoginDlg::autolog->uId);
					}
					else
					{
						sprintf(buff,"%s",str);
						ShellExecute(pMainWnd->m_hWnd, _T("open"), _T("iexplore.exe"), _T(buff), NULL, SW_SHOWNORMAL);
						return TRUE;
					}
				}
				else
				{
					sprintf(buff,"part=%s&list=%s&referer=%s",CAutoLoginDlg::autolog->uPass, CAutoLoginDlg::autolog->uId,str);
				}
				str2+="/login_ok.php?";
				CStaticGDI::MyPostUrl(str2,buff);
				return TRUE;
			}
			else
			{
				if(url==IDS_MYQLINK_0)
				{
					sprintf(buff,"%s",str);
				}
				else
				{
					sprintf(buff,"%s%s",str2, str);
				}
				ShellExecute(pMainWnd->m_hWnd, _T("open"), _T("iexplore.exe"), _T(buff), NULL, SW_SHOWNORMAL);
				return TRUE;
			}

		}
		else
		{
			if(str.GetLength())
			{
				ShellExecute(pMainWnd->m_hWnd, _T("open"), _T("iexplore.exe"), _T(str), NULL, SW_SHOWNORMAL);
			}
			return TRUE;
		}
	}
	else if(flag&BUTTON_EXE)
	{
		str.LoadString(hUse, url);
		if(str.GetLength())
		{
			ShellExecute(pMainWnd->m_hWnd, _T("open"), str, NULL, NULL, SW_SHOW);
			return TRUE;
		}
	}
	return FALSE;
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
			str.LoadString(CStaticGDI::hUse,pos);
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
BOOL CStaticGDI::WindowShow(HWND bTomost)
{
	if(pMainWnd)
	{
		bforeground=TRUE;
		return ::SetWindowPos(pMainWnd->m_hWnd, bTomost, 0, 0, WinWidth, WinHeight, SWP_NOMOVE|SWP_NOSIZE);
	}
	return FALSE;
}
BOOL CStaticGDI::ForceSetForegroundWindow()
{
	BOOL succeeded=FALSE;
	if(bforeground)
	{
		DWORD fromId=GetCurrentThreadId();
		DWORD toId = GetWindowThreadProcessId(GetForegroundWindow(),NULL);
		AttachThreadInput(fromId, toId, TRUE);
		succeeded = SetForegroundWindow(pMainWnd->m_hWnd);
		AttachThreadInput(fromId, toId , FALSE);
		bforeground=FALSE;
	}
	return succeeded;
}
BOOL CStaticGDI::WindowHide()
{
	if(pMainWnd)
	{
		return ::SetWindowPos(pMainWnd->m_hWnd, NULL, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE);
	}
	return FALSE;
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
BOOL CStaticGDI::GetResourceNumString(DWORD resource,BYTE num, LPSTR str)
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
			memcpy(str,c,100);
		}
		count++;
	} 
	CString st2;
	st2=s.str().c_str();
	return TRUE;
}
#include <comutil.h>
#pragma comment(lib, "comsuppw.lib")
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
	//Sleep(1000);
	CStaticGDI::SetWaitTime(1000);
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
/*
#include <afxinet.h>

BOOL CStaticGDI::GetSourceHtml(CString theUrl) 
{

	CInternetSession session;
	CString totalData;
	totalData = "";
	//CString www_addr="HTTP://www.naver.com";
	CInternetFile* pFile = (CInternetFile*)session.OpenURL(theUrl);
	CStdioFile dataStore;
	if(pFile)
	{
		CString strData;
		pFile->SetReadBufferSize(4096);
		BOOL bIsOk = dataStore.Open(_T("C:\\rawHtml.txt"),
			CFile::modeCreate 
			| CFile::modeWrite 
			| CFile::shareDenyWrite
			| CFile::typeText);
		if (!bIsOk)
			return FALSE;
		while(pFile->ReadString(strData))
		{
			totalData = totalData + strData + "\r\n";
		}
		dataStore.WriteString(totalData);
		dataStore.Close();
		pFile->Close();
	}
	return FALSE;
}

//POST방식


/*
BOOL CStaticGDI::RequestPost(LPCTSTR lpUrl, CString strSendMsg, CString &strOutMsg)
{
	BOOL bRet = FALSE;

	DWORD dwSearviceType;
	CString strServer, strObject;
	INTERNET_PORT nPort;
	if(!AfxParseURL(lpUrl, dwSearviceType, strServer, strObject, nPort))
	{
		ASSERT(0);
		return bRet;
	}
	CString strReciveMessage("");
	DWORD dwReadSize;
	CInternetSession Session;
	CHttpConnection* pServer = NULL;
	CHttpFile *pFile = NULL;
	CString strHeader = _T("Content-Type: application/x-www-form-urlencoded"); 

	try
	{
		pServer = Session.GetHttpConnection(strServer, nPort);
		//pServer = Session.GetHttpConnection(strServer, INTERNET_FLAG_SECURE, INTERNET_DEFAULT_HTTPS_PORT, "", "");  
		pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_POST, strObject);
		//pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_POST, strObject, lpUrl, 1, NULL, "HTTP/1.1", INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_NO_AUTO_REDIRECT);

		BOOL b = pFile->SendRequest(strHeader, (LPVOID)strSendMsg.GetBuffer(strSendMsg.GetLength()), strSendMsg.GetLength());
		strSendMsg.ReleaseBuffer();
	}
	catch (CInternetException* e)
	{
		TCHAR szError[255];
		e->GetErrorMessage(szError,255);
		e->Delete();
		return bRet;
	}
	/*dwReadSize = pFile->Read(strReciveMessage.GetBuffer(pFile->GetLength()+1), pFile->GetLength());
	strReciveMessage.ReleaseBuffer();

	if(dwReadSize != (DWORD)strReciveMessage.GetLength())
		bRet = FALSE;
	else
		bRet = TRUE;
	strOutMsg = strReciveMessage;*/
/*	CString ret;
	pFile->ReadString(ret);
	strOutMsg = ret;
	if(pFile)
	{
		pFile->Close();
		delete pFile;
		pFile = NULL;
	}
	if(pServer)
	{
		pServer->Close();
		delete pServer;
		pServer = NULL;
	}
	Session.Close();
	return bRet;
}



/*예제)

CString strSendMsg;

CString strOutMsg;

strSendMsg = "val=1234&val2=5678";

RequestPost("http://localhost/check.php", strSendMsg, strOutMsg);
*/

//GET방식


/*
BOOL CStaticGDI::RequestGet(LPCTSTR lpUrl, CString &strOutMsg)
{
	/*BOOL bRet = FALSE;

	DWORD dwSearviceType;
	CString strServer, strObject;
	INTERNET_PORT nPort;

	if(!AfxParseURL(lpUrl, dwSearviceType, strServer, strObject, nPort))
	{
		ASSERT(0);
		return bRet;
	}

	CString strReciveMessage("");
	DWORD dwReadSize;
	CString strHeader = "Accept: * / *\r\n";

	CInternetSession Session;
	CHttpConnection* pServer = NULL;
	CHttpFile *pFile = NULL;

	try
	{
		pServer = Session.GetHttpConnection(strServer, nPort);
		pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_GET, strObject);

		pFile->SendRequest(strHeader, (LPVOID)strHeader.GetBuffer(0), strHeader.GetLength());
		strHeader.ReleaseBuffer();
	}
	catch (CInternetException* e)
	{
		TCHAR szError[255];
		e->GetErrorMessage(szError,255);
		e->Delete();
		return bRet;
	}

	pFile->ReadString(strReciveMessage);
	strReciveMessage.ReleaseBuffer();
	strOutMsg = strReciveMessage;

	if(pFile)
	{
		pFile->Close();
		delete pFile;
		pFile = NULL;
	}

	if(pServer)
	{
		pServer->Close();
		delete pServer;
		pServer = NULL;
	}

	Session.Close();

	return bRet;*/
	/*CString strReceive;
	DWORD dwHttpRequestFlags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_DONT_CACHE | INTERNET_FLAG_NO_AUTO_REDIRECT;

	CInternetSession session("My Session"); 
	CHttpConnection* pServer = NULL; 
	CHttpFile *pFile = NULL; 

	BOOL bRet = FALSE;
	try 
	{ 
		CString strServerName; 
		INTERNET_PORT nPort; 
		DWORD dwServiceType, dwRet; 
		CString strObject; 

		// 웹 주소 분리
		AfxParseURL(lpUrl, dwServiceType, strServerName, strObject, nPort); 
		// HTTP 컨넥션 연결
		pServer = session.GetHttpConnection(strServerName, nPort); 
		// GET 방식으로 파일 요청
		pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_GET, strObject, NULL, 1, NULL, NULL, dwHttpRequestFlags);

		// 요청 전송
		pFile->SendRequest(); 
		// 요청 결과 수신
		pFile->QueryInfoStatusCode(dwRet); 

		// 만약 요청이 정상이라면
		if(dwRet == HTTP_STATUS_OK) 
		{ 
			CString strLength; 
			int nTotal = 0; 
			UINT nRead; 
			BYTE szBuff[1024]; 

			// 파일 크기 수신
			if(pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strLength, NULL)) 
				nTotal = atoi(strLength); 
			else
				nTotal = 100000000;

			int nDown = 0;
			int nPacket = nTotal > 1024 ? 1024 : nTotal;

			// 패킷 단위로 데이터를 받아 파일에 저장
				CStdioFile dataStore;
				CString strBuf;
			BOOL bIsOk = dataStore.Open(_T("C:\\Html.htm"),
				CFile::modeCreate 
				| CFile::modeWrite 
				| CFile::typeText);
			if (!bIsOk)
				return FALSE;
			/*while (nTotal - nDown > 0) 
			{ 
				// 데이터 수신
				nRead = pFile->Read(szBuff, nPacket);
				if(nRead == 0)  break;

				nDown += nRead;
				szBuff[nRead] = 0x00;
				//strReceive +=(char*)szBuff;
				dataStore.WriteString((char*)szBuff);
				nPacket = (nTotal - nDown) > 1024 ? 1024 : (nTotal - nDown);
			} */
	/*		while(pFile->ReadString(strBuf))
			{
				dataStore.WriteString(strBuf);
			}

			dataStore.Close();
			bRet = TRUE;
		} 
	} 
	catch (CInternetException* pEx) 
	{ 
		pEx->Delete();
	} 

	// 컨넥션을 닫고 종료
	pFile->Close(); 
	pServer->Close(); 
	delete pFile; 
	delete pServer; 
	session.Close(); 
	return bRet;
}
*/
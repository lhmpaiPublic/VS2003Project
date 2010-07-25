
#ifndef __STATICGDI_H__
#define __STATICGDI_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _GRAPHICGDI  CStaticGDI
class CStaticGDI
{
public:
	//생성자
	CStaticGDI(void){};
	//소멸자
	~CStaticGDI(void){};
/*****************변수*****************************************************************************/
	//ImageDll 인스턴스 핸들
	static HMODULE  hUse;
	static CString OSversion;
	static BOOL bOutLibrary;
/*****************함수*****************************************************************************/
	//RGN 윈도우 비트맵으로 다양한 윈도우모양 생성
	static void SetShapeBitmap(HWND hwnd, HBITMAP hBitmap, COLORREF clrTransparent,COLORREF cTolerance=RGB(0,0,0), BOOL bRedraw=TRUE);
	static void SetShapeBitmap( HWND hwnd, CImage* image, COLORREF clrTransparent,COLORREF cTolerance=RGB(0,0,0), BOOL bRedraw=TRUE);
	//비트맵 마스크 생성함수
	static void PrepareMask( CBitmap* pBmpSource,	CBitmap* pBmpMask,	COLORREF clrpTransColor, int iTransPixelX, 	int iTransPixelY );
	//png, bmp, jpg 파일 로드 CImage 클래스로 로드함수
	static BOOL LoadPictureData(BYTE *pBuffer, int nSize, CImage& image);
	static BOOL ImageLoad(HMODULE hModule,UINT ResourceName, LPCSTR ResourceType,CImage& image);
	static BOOL ImageLoad(UINT ResourceName, LPCSTR ResourceType,CImage& image);

	//링크 연결 한다 exe파일 실행
	static BOOL MyShellExecute( WORD flag, DWORD url);
	//Edit 위치을 설정한다
	static BOOL EditSettingPos(CWnd* p, CWnd* pWnd, DWORD pos);
	//라디오 버튼의 위치를 설정한다
	static BOOL RIDIOSettingPos(CWnd* p, CWnd* pWnd, DWORD pos);

	//잠시 대기 상태로 설정하는 함수
	static BOOL SetWaitTime(DWORD wait);
	//리소스의 num 번째 스트링을 가지고 온다
	static CString GetResourceNumString(DWORD resource,BYTE num);

	//투명윈도우 설정
	static BOOL SetMyLayeredWindowAttrbutes(HWND hWnd, COLORREF crKey, BYTE Alpha, DWORD flag);
	//
	static BOOL MyPostUrl(CString sUrl,CString hidedata);
	static HRESULT GetPostData(LPVARIANT pvPostData,CString postdata);
/*******************리소스 로드 제거함수***************************************************************************************/
	static BOOL ResourceLoadLibrary(LPCTSTR res);
	static void ResourceFreeLibrary();
/*****************************윈도우 마스크*******************************************************/
	static BOOL SettingMask(HWND hwnd, DWORD mask, COLORREF TansColor1=RGB(254,254,254),COLORREF TansColor2=RGB(1,1,1));
	static BOOL SettingMask(HWND owhwnd, HWND hwnd, DWORD mask, COLORREF TansColor1=RGB(254,254,254),COLORREF TansColor2=RGB(1,1,1));
	static BOOL SettingMask(HWND hwnd, CImage* image, COLORREF TansColor1=RGB(254,254,254),COLORREF TansColor2=RGB(1,1,1));
/***********************************핸들******************************************************/

	static BOOL ResourceMakeFile(UINT ResourceName, LPCSTR ResourceType,UINT FileName, LPCTSTR szMakePath);
	static BOOL DataMakeFile(LPVOID pBuffer, int nSize, LPCTSTR szMakeFileName);
	static BOOL ResourceRemoveFile(UINT FileName, LPCTSTR szMakePath);
	static BOOL InstallFileCopyRemove(UINT FileName, LPCTSTR szMakePath,BOOL Del);
};
#endif//#ifndef __STATICMYFILE_H__

#ifndef __STATICGDI_H__
#define __STATICGDI_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Imageresource.h"
#include "resource.h"		// 주 기호
typedef enum
{
	eNon,
	eWidget,
	ePlug
} EAPPLICATION;

typedef enum
{
	eNonActive,
	eCdRomActive,
	eDownloadActive,
	eWidgetActive,
	eMomoryActive,
	ePlugActive
} EACTIVEWINDOW;
class CMyQWidgetDlg;
class CStaticGDI
{
public:
	//생성자
	CStaticGDI(void){};
	//소멸자
	~CStaticGDI(void){};
	static BOOL bforeground;
	//RGN 윈도우 비트맵으로 다양한 윈도우모양 생성
	static void SetShapeBitmap(HWND hwnd, HBITMAP hBitmap, COLORREF clrTransparent,COLORREF cTolerance=RGB(0,0,0), BOOL bRedraw=FALSE,BOOL bMainSize=FALSE);
	//비트맵 마스크 생성함수
	static void PrepareMask( CBitmap* pBmpSource,	CBitmap* pBmpMask,	COLORREF clrpTransColor, int iTransPixelX, 	int iTransPixelY );
	//png, bmp, jpg 파일 로드 CImage 클래스로 로드함수
	static BOOL LoadPictureData(BYTE *pBuffer, int nSize, CImage& image);
	static BOOL ImageLoad(HMODULE hModule,UINT ResourceName, LPCSTR ResourceType,CImage& image);
	//ImageDll 인스턴스 핸들
	static HMODULE  hUse;
	//메인 dlg 포인터
	static CMyQWidgetDlg* pMainWnd;
	//메인 dlg 윈도우 영역 크기 리턴
	static BOOL  MainWndRect(RECT* r);
	//링크 연결 한다 exe파일 실행
	static BOOL MyShellExecute( WORD flag, DWORD url);
	//Edit 위치을 설정한다
	static BOOL EditSettingPos(CWnd* p, CWnd* pWnd, DWORD pos);
	//라디오 버튼의 위치를 설정한다
	static BOOL RIDIOSettingPos(CWnd* p, CWnd* pWnd, DWORD pos);
	//메인 Dlg 넒이 높이
	static LONG WinWidth;
	static LONG WinHeight;
	//메인 dlg를 Show한다
	static BOOL WindowShow(HWND bTomost=HWND_TOPMOST);
	//메인 dlg를 Hide한다
	static BOOL WindowHide();
	//최상의 윈도우로 올린다
	static BOOL ForceSetForegroundWindow();
	//잠시 대기 상태로 설정하는 함수
	static BOOL SetWaitTime(DWORD wait);
	//리소스의 num 번째 스트링을 가지고 온다
	static BOOL GetResourceNumString(DWORD resource,BYTE num, LPSTR str);

	//투명윈도우 설정
	static BOOL SetMyLayeredWindowAttrbutes(HWND hWnd, COLORREF crKey, BYTE Alpha, DWORD flag);
	//
	static BOOL MyPostUrl(CString sUrl,CString hidedata);
	static HRESULT GetPostData(LPVARIANT pvPostData,CString postdata);
	
	//팝업 윈도우 좌표
	static RECT staticRc;
	static BOOL bWinRc;
	//컴퓨터의 버전:XP, VISTA냐 
	static CString OSversion;
	//제품 타입이 메모리 타입 이냐? 
	static BOOL bMemoryType;
	//인터넷 소스 가지고 오기
	/*static BOOL GetSourceHtml(CString theUrl);
	static BOOL RequestPost(LPCTSTR lpUrl, CString strSendMsg, CString &strOutMsg);
	static BOOL RequestGet(LPCTSTR lpUrl, CString &strOutMsg);*/
};
#endif//#ifndef __STATICMYFILE_H__
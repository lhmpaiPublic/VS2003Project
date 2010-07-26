
#ifndef __MYINTERFACE_H__
#define __MYINTERFACE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//--------------------------------------------------------------
//|
//|ini파일
//|
//---------------------------------------------------------------
#define ISSUEINFO "Issueinfo.ini"
#define  MAX_INIDATA	32
//--------------------------------------------------------------
//|
//|스트링 저장 벡터
//|
//---------------------------------------------------------------
struct _ScardInfo
{
	CString ReaderKey;
	CString SCardName;
};
typedef vector<CString> vecString;
typedef vector<CString>::iterator vecStringIt;
typedef vector<int> vecInt;
typedef vector<int>::iterator vecIntIt;
typedef vector<_ScardInfo> vecSCard;
typedef vector<_ScardInfo>::iterator vecSCardIt;
//--------------------------------------------------------------
//|
//|cap 파일 저장소
//|
//---------------------------------------------------------------
#define LOAD_MAXBUFFER        30720 
#define LOAD_MAXNAME		64
#define  MAX_THREAD 5
#define  APPLET_DIVEDESIZE	 5
#define  APPLET_DEVICELISTSIZE	 5
struct COMPONENT_DATA
{
	int nTag ;
	int nLen ;
	char name[LOAD_MAXNAME];
	BYTE szData[LOAD_MAXBUFFER] ;
};
typedef vector<COMPONENT_DATA> vecCap;
typedef vector<COMPONENT_DATA>::iterator vecCapIt;

#define APPLET_FILENAME		128
struct APPLET_DATA
{
	int appLen;
	int CompoLen;
	char name[APPLET_FILENAME];
	BYTE Component[MAX_PATH];
	vecCap data ;
};
typedef vector<APPLET_DATA> vecApplet;
typedef vector<APPLET_DATA>::iterator vecAppletIt;

//ISSUE APDU 값 설정
typedef enum
{	
	ISSUE_LINK_GET_MANAGER = 1,  //메니저
	ISSUE_LINK_GET_CERTIK  = 2, // 키분배용
	ISSUE_LINK_GET_CERTIS  = 3, // 서명용
	ISSUE_LINK_GET_MANI    = 4, //메니지
	ISSUE_LINK_GET_MYBI    = 5 //마이비
} APPLETAPPLINK;

//ISSUE APDU 값 설정
typedef enum
{	
	APPKIND_NULL    = 0,
	APPKIND_CERTIK  = 1, // 키분배용
	APPKIND_CERTIS  = 2, //서명용
	APPKIND_MANI    = 3, //메니지
	APPKIND_MYBI    = 4 //마이비
} APPLETKIND;
//Thread 
typedef enum
{	
	THREAD_0    = 0,
	THREAD_1  = 1, 
	THREAD_2  = 2, 
	THREAD_3    = 3, 
	THREAD_4    = 4
} THREADID;
//리스트 테스트, 백그라운드 칼라 구조체
struct ListColorBackup 
{
	COLORREF grand_rgb;
	COLORREF text_rgb;
};
struct AppletColor
{
	int item;
	int subitem;
	COLORREF grand_rgb;
	COLORREF text_rgb;
};
typedef vector<AppletColor> vecDelColback;
typedef vector<AppletColor>::iterator vecDelColbackIt;
struct _AppletDelete 
{
	THREADID  Threadindex;
	vector<APPLETKIND> Appkind;
};

//--------------------------------------------------------------
//|
//|Bitmap 버튼 이미지 저장 구조체
//|
//---------------------------------------------------------------
typedef vector<CBitmapHandle> vecBut;
typedef vector<CBitmapHandle>::iterator vecButIt;
//--------------------------------------------------------------
//--------------------------------------------------------------
//|
//|Bitmap 마스크를 이용한 윈도 모양 바꾸기 위한 구조체
//|
//---------------------------------------------------------------
struct _BitRgn
{
	LONG width;
	LONG height;
	HRGN hRgn;
};
//--------------------------------------------------------------
typedef vector<_AppletDelete> vecDelApp;
typedef vector<_AppletDelete>::iterator vecDelAppIt;
#include "myTSCard.h"
#include "myTSCardIssue.h"
#include "myTEncrypt.h"
#include "myTDESEncrypt.h"

#endif //__MYINTERFACE_H__
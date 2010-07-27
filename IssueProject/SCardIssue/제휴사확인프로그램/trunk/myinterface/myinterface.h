
#ifndef __MYINTERFACE_H__
#define __MYINTERFACE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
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
typedef vector<_ScardInfo> vecSCard;
typedef vector<_ScardInfo>::iterator vecSCardIt;
//--------------------------------------------------------------
//|
//|cap 파일 저장소
//|
//---------------------------------------------------------------
#define LOAD_MAXBUFFER        30720 

struct COMPONENT_DATA
{
	int nTag ;
	int nLen ;
	BYTE szData[LOAD_MAXBUFFER] ;
};
typedef vector<COMPONENT_DATA> vecCap;
typedef vector<COMPONENT_DATA>::iterator vecCapIt;
//ISSUE APDU 값 설정
typedef enum
{	
	ISSUE_LINK_GET_MANAGER = 1,
	ISSUE_LINK_GET_CERTIK  = 2,
	ISSUE_LINK_GET_CERTIS  = 3,
	ISSUE_LINK_GET_MANI    = 4,
	ISSUE_LINK_GET_MYBI    = 5,
} APPLETAPPLINK;

#include "myTSCard.h"
#include "myTSCardIssue.h"
#include "myTEncrypt.h"
#include "myTDESEncrypt.h"

#endif //__MYINTERFACE_H__
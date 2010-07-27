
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


#include "myTSCard.h"
#include "myTSCardIssue.h"
#include "myTEncrypt.h"

#endif //__MYINTERFACE_H__
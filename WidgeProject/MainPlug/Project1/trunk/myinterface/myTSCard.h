
#ifndef __MYTSCARD_H__
#define __MYTSCARD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|스마트카드 인터페이스
//|
//---------------------------------------------------------------
#define _SCARD CInitSCardinfo::GetSCPointer()
interface myTSCard
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual int TakeSCardInfo()=0;
	virtual CString SCardInfo(LPTSTR _info)=0;
	virtual CString SCardInfoDel(LPTSTR _info)=0;
	virtual void step(float _et=0)=0;
	virtual BOOL SCardConnect(int index,DWORD& ActiveProtocol, SCARDHANDLE& hCard)=0;
	virtual BOOL SCardDisConnect(SCARDHANDLE hCard)=0;
	virtual BOOL CommandT0(SCARDHANDLE scard, CString apdu, CString& recv, int nCount=0, BOOL brecv=0)=0;
	virtual BOOL CommandT1(SCARDHANDLE scard,CString apdu, CString& recv, int nCount=0, BOOL brecv=0)=0;
	virtual BOOL CommandAll(SCARDHANDLE scard,DWORD protocol,CString apdu, CString& recv, int nCount=0, BOOL brecv=0)=0;
};

#endif //__MYTSCARD_H__
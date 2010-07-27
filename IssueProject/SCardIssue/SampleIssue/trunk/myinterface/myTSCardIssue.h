
#ifndef __MYTSCARDISSUE_H__
#define __MYTSCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|ISSUE 인터페이스
//|
//---------------------------------------------------------------
#define _ISSUE CinitSCardIssue::GetIssuePointer()
interface myTSCardIssue
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual int TakeSCardInfo(vecSCard vSCard)=0;
	virtual int DeleteSCardInfo(int index)=0;
	virtual int PrograssSetting(int index, int bar)=0;
	virtual int PrograssString(int index, CString str)=0;
	virtual void IssueFunc(int index)=0;
	virtual BOOL IssueThreadFind()=0;
	virtual void step(float _et=0)=0;
};

#endif //__MYTSCARDISSUE_H__
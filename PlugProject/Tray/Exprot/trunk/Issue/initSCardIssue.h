#ifndef __INITSCARDISSUE_H__
#define __INITSCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CinitSCardIssue
{
	static myTSCardIssue* Issue;
public:
	//持失切
	CinitSCardIssue(void);
	//社瑚切
	~CinitSCardIssue(void);
	void init();
	void StartEvent();
	static myTSCardIssue* GetIssuePointer(){return Issue;}
};
#endif//#ifndef __INITSCARDISSUE_H__

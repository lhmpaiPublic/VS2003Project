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
	void init(vecString capdata);
	void StartEvent(BOOL binit, BOOL bapp, BOOL bMag, BOOL bquiry, BOOL bmybiinfo);
	void CapFileLoading(vecString cappath);
	void AppletDel(vecDelApp Appdel);
	void FuseSet(BOOL bFuse);
	static myTSCardIssue* GetIssuePointer(){return Issue;}
};
#endif//#ifndef __INITSCARDISSUE_H__

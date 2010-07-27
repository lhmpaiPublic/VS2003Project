#ifndef __SCARDISSUE_H__
#define __SCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "../MainDlg.h"
#define  MAX_THREAD 5
class CSCardIssue
{
	CListCtrl* pList;
	HANDLE hThreads[MAX_THREAD];
	DWORD dwThId[MAX_THREAD];
	HANDLE thEvent[MAX_THREAD];
	bool loop[MAX_THREAD];
public:
	static CRITICAL_SECTION g_CriticalSection; 
	//생성자
	CSCardIssue(void);
	//소멸자
	~CSCardIssue(void);
	void init();
	void Callfunc(UINT callfunc);
	void StartEvent();
	void MakeThread();
	void LoadSCardInfo(int index);
	int TakeSCardInfo(vecSCard vSCard);
	int DeleteSCardInfo(int index);
	int PrograssSetting(int index, int bar);
	int PrograssString(int index, CString str);
	static DWORD WINAPI ThreadFunc(LPVOID param);
	void IssueFunc(int index);
	//카드 칩 초기화 함수
	void InitChip(int index);

};
#endif//#ifndef __SCARDISSUE_H__

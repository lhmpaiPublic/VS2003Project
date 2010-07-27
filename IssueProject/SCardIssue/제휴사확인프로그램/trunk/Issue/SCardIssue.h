#ifndef __SCARDISSUE_H__
#define __SCARDISSUE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "../MainDlg.h"
#define  MAX_THREAD 5
#define  MAX_CAPFILE 6
class CSCardIssue
{
	CListCtrl* pList;
	HANDLE hThreads[MAX_THREAD];
	DWORD dwThId[MAX_THREAD];
	HANDLE thEvent[MAX_THREAD];
	bool loop[MAX_THREAD];
	vecCap LoadCap[MAX_CAPFILE];
	BOOL bFuse;
	COLORREF back_rgbBackground;
	COLORREF back_rgbText;
	COLORREF back_rgbBackground4;
	COLORREF back_rgbText4;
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
	int TakeSCardInfo(vecSCard vSCard);
	int DeleteSCardInfo(int index);
	int PrograssSetting(int index, int bar);
	int PrograssString(int index, CString str);
	static DWORD WINAPI ThreadFunc(LPVOID param);
	void IssueFunc(int index);
	//카드 칩 초기화 함수
	BOOL InitChip(int index);
	//cap파일 저장
	int FindInformation(int selectcap, CString szToken, int nPos, BYTE szReadFile[], long lDataSize);
	//cap파일 로딩
	BOOL CapFileLoadding(int selectcap,CString fName);
	//애플릿 조회 카드에 애플릿 포팅 상태를 점검한다
	BOOL FindApplet(SCARDHANDLE scard, DWORD protocol, APPLETAPPLINK select);
	BOOL AppletRead(int index);
	//키 인증 (마이비 키)
	BOOL InitExternalAuth(SCARDHANDLE scard, DWORD protocol);
	//
	void LoadSCardInfo(int index);

};
#endif//#ifndef __SCARDISSUE_H__

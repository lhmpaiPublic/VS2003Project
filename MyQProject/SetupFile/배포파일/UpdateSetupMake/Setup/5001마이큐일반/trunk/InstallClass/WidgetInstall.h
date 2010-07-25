#ifndef __THREADBASE_WIDGETINSTALLL_H__
#define __THREADBASE_WIDGETINSTALLL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWidgetInstall : public CThreadBase
{
public:
public:
	//생성자
	CWidgetInstall(void);
	//소멸자
	virtual ~CWidgetInstall(void);
/***********************초기화 함수*****************************************/
	//초기화 함수
	virtual BOOL init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	virtual BOOL reinit();
/*************진행 함수**************************************************/
	virtual void step(BYTE et=0);
	virtual void Draw();
	virtual BOOL CallFunc(UINT flag);
/*************메버 변수**************************************************/
	TCHAR WidgetFolder[MAX_PATH];
	//스래드 Wait 이벤트
	HANDLE hWaitEvent;
/***********************일반 함수***********************************************/
	BOOL SetWaitEvent(DWORD wait);
	BOOL WidgetSetup();
	BOOL FindVersion(UINT file, UINT version);
	int VersionCompare(CString newb, CString oldb);
/*************스래드 가상 함수**************************************************/
protected:
	virtual unsigned int ThreadFunction();
};
#endif//#ifndef __THREADBASE_WIDGETINSTALLL_H__
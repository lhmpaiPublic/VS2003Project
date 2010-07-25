#ifndef __GENBASE_DRIVERINSTALL_H__
#define __GENBASE_DRIVERINSTALL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDriverInstall : public CGenBase
{
public:
	BOOL (*m_ANYQ_bInstall)(PCHAR);
	BOOL (*m_ANYQ_Uninstall)(BOOL);
	BOOL (*m_ANYQ_bIsInstalled)(PDWORD);
	BOOL (*m_ANYQ_bIsConnected)(VOID);
	HMODULE	m_hAnyQDll;
	//생성자
	CDriverInstall(void);
	//소멸자
	~CDriverInstall(void);
/**************************변수 ******************************/

/***********************초기화 함수*****************************************/
	//초기화 함수
	BOOL init();
	//dll이 로드 되면서 초기화 되어져야할 dlg 클래스
	BOOL reinit();
	//스텝 함수
	BOOL initMenu();

/*****************메인 스래드 생성******************************************************************/
/*****스래드 객체, 변수****/
	//윈스래드 객체
	CWinThread* pThread;
	//이벤트 객체
	HANDLE threadEvent;
	//딜레이 타임
	static DWORD threaddelay;
	//스래드 Wait 이벤트
	HANDLE hWaitEvent;
	UINT threadflag;
/*******함수********************/
	//스래드 this 루프
	BOOL ThreadLoop();
	//스래드 설정
	BOOL SetThread();
	//스래드 제거
	BOOL StopDevFind();
	//스래드 함수
	static UINT ThreadProc(LPVOID param);
	BOOL SetWaitEvent(DWORD wait);

/*************진행 함수**************************************************/
	void step(BYTE et=0);
	void Draw();
	BOOL CallFunc(UINT flag);
/*****************************일반함수********************************************/
	BOOL AppMakeFile();
	BOOL AppDeleteFile();
	BOOL DriverInstall();
	BOOL DeviceLinked();
	BOOL DriverUnstall();
	DWORD DriverStatus();
	BOOL AppMakeFileProc();
	BOOL InstallProc();
	BOOL UnInstallProc();
	BOOL ConnectProc();
	BOOL installLoadlibrary();
/*****************************서비스등록********************************************/
	//스마트카드 스마트 타입
	DWORD StartType;
	//서비스 등록(스마트카드)
	BOOL StartRemoteRegistry(LPCTSTR lpServicName);
	BOOL MyStartService(SC_HANDLE schService, char* szServiceName);
	BOOL ServiceProc();
	BOOL SCardService();
};
#endif//#ifndef __GENBASE_DRIVERINSTALL_H__
#ifndef __DATADOWNLOAD_H__
#define __DATADOWNLOAD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CProgreessDlg;
class CDataDownLoad
{
public:
	//버전이 낮아서 다운로드 되어야 할때..
	BOOL bDonwload;
	//win startup이 초기화해야 하는가?
	BOOL bwsstartup;
	//소켓
	SOCKET sock;
	LONGLONG iTotalSize;
	LONGLONG iRecvSize;
	CString szNewVersion;
	CString szFileName;
	//프로그래스바
	CProgreessDlg* ProgressDlg;
	BOOL bEnableDlgProgress;
	//생성자
	CDataDownLoad(void);
	//소멸자
	~CDataDownLoad(void);
	BOOL init();
	//dlg close
	void DlgClose();
	//스텝 함수
	void stepLoop(BYTE et=0);
	int recvn(SOCKET s, char* buf, int len , int flags);
	int connectn(const char* ip, u_short port);
	BOOL GetVersionData();
	void CloseAllItem();
	BOOL Download();
	BOOL PeekAndPump();
	BOOL ServerRecvdata(LPCSTR dt, DWORD dwlen);
	CString UpdateFiles;
};
#endif//#ifndef __DATADOWNLOAD_H__
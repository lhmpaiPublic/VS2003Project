#include "stdAfx.h"
#include "../PopupDlg/ProgreessDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "../NoticDlg/AnyquitousNotic.h"
#include "DataDownLoad.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SERVER_ADD "121.254.234.138"
#define SERVER_PORT 6001

//생성자
CDataDownLoad::CDataDownLoad(void):
iTotalSize(0),
sock(INVALID_SOCKET),
bwsstartup(0),
bEnableDlgProgress(FALSE),
ProgressDlg(NULL),
bDonwload(FALSE)
{
}
//소멸자
CDataDownLoad::~CDataDownLoad(void)
{
	if(ProgressDlg)
	{
		delete ProgressDlg; ProgressDlg=NULL; bDonwload=FALSE;
	}
}
void CDataDownLoad::stepLoop(BYTE et)
{
}
BOOL CDataDownLoad::init()
{
	iTotalSize=0;
	sock=INVALID_SOCKET;
	szNewVersion="";
	szFileName="";
	if(connectn(SERVER_ADD,SERVER_PORT)==0)
	{
		_SFILE::logfile("13003_%s_%d",SERVER_ADD,SERVER_PORT);
		if(GetVersionData())
		{
			_SFILE::logfile("13005");
			bDonwload=TRUE;			return TRUE;
		}
		else
		{
			_SFILE::logfile("13004");
		}
		CloseAllItem();
	}
	else
		_SFILE::logfile("13002");
	return FALSE;
}
void CDataDownLoad::DlgClose()
{
	if(ProgressDlg)
		ProgressDlg->StopProgress();
}
int CDataDownLoad::recvn(SOCKET s, char* buf, int len , int flags)
{
	int received=0,backdata=0;
	char ptr[DOWNLOAD_BUF];
	ZeroMemory(ptr,DOWNLOAD_BUF);
	int left = len;
	while(left>0)
	{
		backdata=recv(s,ptr,left, 0);
		if(received==SOCKET_ERROR)
			return SOCKET_ERROR;
		else if(backdata)
		{
			memcpy(buf+received,ptr,backdata);
			received+=backdata;
		}
		if((received + iRecvSize == iTotalSize)||(len == received))
			break;
		backdata=0;
		ZeroMemory(ptr,DOWNLOAD_BUF);
	}
	return received;
}
 int CDataDownLoad::connectn(const char* ip, u_short port)
{
	int retval;
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
		return SOCKET_ERROR;
	bwsstartup=TRUE;
	//socket()
	sock = socket(AF_INET, SOCK_STREAM,IPPROTO_TCP);
	if(sock==INVALID_SOCKET)
	{
		CloseAllItem(); return SOCKET_ERROR;
	}
	//connect()
	SOCKADDR_IN serveraddr;
	ZeroMemory(&serveraddr, sizeof(serveraddr));
	serveraddr.sin_family=AF_INET;
	serveraddr.sin_port=htons(port);
	serveraddr.sin_addr.s_addr=inet_addr(ip);

	retval=connect(sock,(SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR) 
	{
		CloseAllItem();
		return SOCKET_ERROR;
	}
	return 0;
}
BOOL CDataDownLoad::GetVersionData()
{
	if(CBIniFile::ini)
	{
		CString version="";
		int len=0;
		version =CBIniFile::ini->ini_downloadcooperupdate(CSmartCardInfo::cardinfo->cooper);
		len = version.GetLength();
		_SFILE::logfile("13006_%s",version);
		if(len)
		{
			int iResult=0;
			CString szTotalSize;
			szTotalSize="";
			if(send(sock,version, (int)len, 0 )!=SOCKET_ERROR)
			{
				char recvbuf[ONEKBYTE_BUF];
				memset(recvbuf,0x00,sizeof(recvbuf));
				iResult=recv( sock, recvbuf, sizeof(recvbuf), 0 );
				if(iResult!=SOCKET_ERROR)
				{
					ServerRecvdata(recvbuf,iResult);
					if(version.Compare(szNewVersion)<0)
					{
						szTotalSize = UpdateFiles.Mid(12,10);
						szFileName = UpdateFiles.Mid(22,UpdateFiles.GetLength()-22);
						iTotalSize=_atoi64(szTotalSize.GetBuffer(0));
						return TRUE;
					}
				}			
			}
		}
	}
	return FALSE;
 }
void CDataDownLoad::CloseAllItem()
{
	if(sock!=INVALID_SOCKET)
	{
		closesocket(sock); sock=INVALID_SOCKET;
	}
	if(bwsstartup)
		WSACleanup();
}
BOOL CDataDownLoad::Download()
{
	ProgressDlg=new CProgreessDlg;
	if(ProgressDlg)
	{
		ProgressDlg->Create(CProgreessDlg::IDD);
		ProgressDlg->SetWindowText("WidgetDownload");
		iRecvSize = 0;
		int iTempSize = 0;
		char recvbuf[DOWNLOAD_BUF];
		int iResult=0;
		char Path[128];
		GetModuleFileName(0,Path,sizeof(Path));
		char * ActiveName =strrchr(Path,'\\');
		ActiveName++;
		strcpy(ActiveName,szFileName);
		CFile* destFile=new CFile(Path, CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite | CFile::typeBinary);
		ProgressDlg->RunProgress((int)iTotalSize);
		ProgressDlg->ShowWindow(SW_SHOW);
		iResult = send(sock, "I", 1, 0 );
		while(iRecvSize < iTotalSize)
		{
			memset(recvbuf,0x00,sizeof(recvbuf));
			iResult = recvn( sock, recvbuf, sizeof(recvbuf), 0 );	
			if(iResult == SOCKET_ERROR) 
			{
				break;;
			}
			else
			{
				iTempSize = 0;
				iTempSize = iResult;
				if(iResult + iRecvSize == iTotalSize)
				{
					iResult = send(sock, "T", 1, 0 );
				}
				else
				{
					iResult = send(sock, "I", 1, 0 );
				}
			}
			iRecvSize += iTempSize;
			ProgressDlg->StepProgress((int)iRecvSize);
			if(PeekAndPump()==FALSE)
				break;
			destFile->Write(recvbuf, iTempSize); 
		}
		destFile->Close();
		delete destFile;
		DlgClose();
		CloseAllItem();
		if(iRecvSize >= iTotalSize)
		{
			CBIniFile::ini->ini_cooperupdate(CSmartCardInfo::cardinfo->cooper,szNewVersion);
			return TRUE;
		}
	}
	_SFILE::logfile("13008");
	MessageBox(NULL,"다운로드 실패","위젯업데이트",MB_OK);
	return FALSE;
}
BOOL CDataDownLoad::PeekAndPump()
{
	static MSG msg;
	while(::PeekMessage(&msg,NULL,0,0,PM_NOREMOVE))
	{
		if(msg.message==WM_MYTHREADCLOSE)
		{
			return FALSE;
		}
		else if(!AfxGetApp()->PumpMessage())
		{
			::PostQuitMessage(0);
			return FALSE;
		}
	}
	return TRUE;
}
BOOL CDataDownLoad::ServerRecvdata(LPCSTR dt, DWORD dwlen)
{
	DWORD uplen=(DWORD)strlen(dt);
	UpdateFiles=dt;
	szNewVersion = UpdateFiles.Mid(0,12);
	dt+=((uplen+1));
	DWORD noticlen =(DWORD) strlen(dt);
	CAnyquitousNoticDlg::NoticFiles=dt;
	return TRUE;
}
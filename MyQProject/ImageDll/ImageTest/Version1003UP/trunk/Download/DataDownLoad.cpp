#include "stdAfx.h"
#include "../PopupDlg/ProgreessDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "DataDownLoad.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define SERVER_ADD "202.158.145.89"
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
	memset(szNewVersion,0,sizeof(szNewVersion));
	memset(szFileName,0,sizeof(szFileName));
	if(connectn(SERVER_ADD,SERVER_PORT)==0)
	{
		if(GetVersionData())
		{
			bDonwload=TRUE;			return TRUE;
		}
		CloseAllItem();
	}
	return FALSE;
}
void CDataDownLoad::DlgClose()
{
	if(ProgressDlg)
		ProgressDlg->StopProgress();
}
int CDataDownLoad::recvn(SOCKET s, char* buf, int len , int flags)
{
	//받은 데이타 와 백업한 데이타 크기가 같으면 루프를 빠져 나온다
	int received,backdata=0;
	//버퍼 포이터
	char *ptr=buf;
	//데이타를 받을 길이
	int left = len;
	while(left>0)
	{
		received=recv(s,ptr,left, MSG_PEEK);
		if(received==SOCKET_ERROR)
			return SOCKET_ERROR;
		else if(received==backdata)
		{
			received=recv(s,ptr,left, 0);
			break;
		}
		backdata=received;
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
		if(len)
		{
			int iResult=0;
			char szTotalSize[11];
			memset(szTotalSize,0,sizeof(szTotalSize));
			if(send(sock,version, (int)len, 0 )!=SOCKET_ERROR)
			{
				char recvbuf[ONEKBYTE_BUF];
				memset(recvbuf,0x00,sizeof(recvbuf));
				iResult=recv( sock, recvbuf, sizeof(recvbuf), 0 );
				if(iResult!=SOCKET_ERROR)
				{
					_SFILE::logfile("업그레이드 서버에서 받은데이타:%s",recvbuf);
					memcpy(szNewVersion,recvbuf,12);
					if(memcmp(version,szNewVersion,12)<0)
					{
						memcpy(szTotalSize,recvbuf+12,10);
						iTotalSize=atoi(szTotalSize);
						memcpy(szFileName,recvbuf+22,iResult - 22);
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
		__int64 iRecvSize = 0;
		int iTempSize = 0;
		char recvbuf[ONEKBYTE_BUF];
		int iResult=0;
		char Path[128];
		GetModuleFileName(0,Path,sizeof(Path));
		char * ActiveName =strrchr(Path,'\\');
		ActiveName++;
		strcpy(ActiveName,szFileName);
		CFile* destFile=new CFile(Path, CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite | CFile::typeBinary);
		ProgressDlg->RunProgress((int)iTotalSize);
		ProgressDlg->ShowWindow(SW_SHOW);
		iResult = send(sock, "H", 1, 0 );
		while(iRecvSize < iTotalSize)
		{
			memset(recvbuf,0x00,sizeof(recvbuf));
			iResult = recv( sock, recvbuf, sizeof(recvbuf), 0 );	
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
					iResult = send(sock, "H", 1, 0 );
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
	AfxMessageBox("다운로드 실패");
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
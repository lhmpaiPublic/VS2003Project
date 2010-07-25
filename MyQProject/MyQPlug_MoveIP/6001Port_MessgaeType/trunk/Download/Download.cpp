#include "stdAfx.h"
#include "DataDownLoad.h"
#include "Download.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  SERVERUPDATE_TIMEOUT 5000
CDownload* CDownload::pDownload=NULL;
//생성자
CDownload::CDownload(void):
bcomplete(0),
dataload(NULL)
{
	pDownload=this;
}
//소멸자
CDownload::~CDownload(void)
{
}
void CDownload::stepLoop(BYTE et)
{
}
void CDownload::init()
{
	bcomplete=FALSE;
	dataload = new CDataDownLoad;
}
void CDownload::DlgClose()
{
	if(dataload)
	{
		dataload->DlgClose();
	}
}
void CDownload::Draw()
{
}
BOOL CDownload::DownLoadStart()
{
	init();
	if(dataload)
	{
		if(SetThread(dataload))
		{
			DWORD wait = WaitForSingleObject(pThread->m_hThread, SERVERUPDATE_TIMEOUT);
			if(wait==WAIT_TIMEOUT)
			{
				_SFILE::logfile("13001");
				StopThread();
			}
			delete pThread; pThread = NULL;
		}
		if(dataload->bDonwload)
		{
			return TRUE;
		}
		delete dataload; dataload=NULL;
	}
	return FALSE;
}
BOOL CDownload::DownLoad()
{
	BOOL b=FALSE;
	if(dataload->Download())
	{
		bcomplete=TRUE;
		b=TRUE;
	}
	delete dataload; dataload=NULL;
	return b;
}
BOOL CDownload::SetThread(CDataDownLoad* d)
{
	pThread=NULL;
	pThread = AfxBeginThread(ThreadProc,(PVOID)d);
	if(pThread)
	{                                                                                                                                                   
		pThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL CDownload::StopThread()
{
	if(pThread)
	{
		if(pThread->m_hThread)
		{
			TerminateThread(pThread->m_hThread,0); 
			WaitForSingleObject(pThread->m_hThread, INFINITE);
		}
	}
	return 0;
}
UINT CDownload::ThreadProc(LPVOID param)
{
	CDataDownLoad* d=(CDataDownLoad*)param;
	if(d->init())
	{
		_SFILE::logfile("서버업그레이드...");
	}
	return TRUE;
}
 
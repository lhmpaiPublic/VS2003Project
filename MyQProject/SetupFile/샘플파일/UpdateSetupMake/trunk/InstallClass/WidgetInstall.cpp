#include "stdAfx.h"
#include "WidgetInstall.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//생성자
CWidgetInstall::CWidgetInstall(void):
hWaitEvent(NULL)
{
}
//소멸자
CWidgetInstall::~CWidgetInstall(void)
{
}
/***************초기화 함수******************************************************/
BOOL CWidgetInstall::init()
{
	return TRUE;
}
BOOL CWidgetInstall::reinit()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CWidgetInstall::step(BYTE et)
{
}
void CWidgetInstall::Draw()
{
}
BOOL CWidgetInstall::CallFunc(UINT flag)
{
	return FALSE;
}
/*************스래드 가상 함수**************************************************/
unsigned int CWidgetInstall::ThreadFunction()
{
	_SFILE::logfile("위젯 설치 쓰래드 스타트");
	WidgetSetup();
	return RETN_OK;
}
/***********************일반 함수***********************************************/
BOOL CWidgetInstall::WidgetSetup()
{
	TCHAR path[MAX_PATH]={0,};
	_SFILE::GetCLSIDToFolderpath(NULL, CSIDL_PROGRAM_FILES, path);
	memset(WidgetFolder,0,sizeof(TCHAR)*MAX_PATH);
	wsprintf(WidgetFolder,"%s\\%s",path,"AnyMyQWidget");

	if(!_SFILE::FindFileAndFolder(WidgetFolder))
	{
		CreateDirectory(WidgetFolder,NULL);
	}
	if(FindVersion(IDS_MYQDLL_WIDGET,IDS_MYQDLL_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_MYQDLL_WIDGET,"ANYQWIDGET",IDS_MYQDLL_WIDGET,WidgetFolder);
	if(FindVersion(IDS_MYQ_WIDGET,IDS_MYQ_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_MYQ_WIDGET,"ANYQWIDGET",IDS_MYQ_WIDGET,WidgetFolder);
	if(FindVersion(IDS_MYQDB_WIDGET,IDS_MYQDB_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_MYQDB_WIDGET,"ANYQWIDGET",IDS_MYQDB_WIDGET,WidgetFolder);
	if(FindVersion(IDS_ENCODEWEB_WIDGET,IDS_ENCODEWEB_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_ENCODEWEB_WIDGET,"ANYQWIDGET",IDS_ENCODEWEB_WIDGET,WidgetFolder);
	if(FindVersion(IDS_UDLL_WIDGET,IDS_UDLL_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_UDLL_WIDGET,"ANYQWIDGET",IDS_UDLL_WIDGET,WidgetFolder);
	if(FindVersion(IDS_WINLOCKDLL_WIDGET,IDS_WINLOCKDLL_VERSION))
		_GRAPHICGDI::ResourceMakeFile(IDR_WINLOCKDLL_WIDGET,"ANYQWIDGET",IDS_WINLOCKDLL_WIDGET,WidgetFolder);
	_SFILE::logfile("위젯 설치 완료");
	SetEvent(hWaitEvent);
	return TRUE;
}
BOOL CWidgetInstall::FindVersion(UINT file, UINT version)
{
	BOOL b=FALSE;
	TCHAR szMakeFileName[MAX_PATH]={0,};
	CString str="";
	str.LoadString(_GRAPHICGDI::hUse,file);
	sprintf(szMakeFileName,"%s\\%s",WidgetFolder,str);
	if(!_SFILE::FindFileAndFolder(szMakeFileName))
	{
		b = TRUE;
	}
	else
	{
		CString newver="";
		newver.LoadString(_GRAPHICGDI::hUse,version);
		if(newver.GetLength()==1)
		{
			if(newver.Compare("0")==0)
			{
				b = FALSE;
			}
			if(newver.Compare("1")==0)
			{
				b = TRUE;
			}
		}
		else
		{
			CString oldver = _SFILE::GetFileVersion_P(szMakeFileName);
			if(oldver.GetLength())
				if(newver.Compare(oldver)>0)
					b = TRUE;
		}
		if(b)
		{
			_SFILE::RemveFile(szMakeFileName);
		}
	}
	return b;
}
BOOL CWidgetInstall::SetWaitEvent(DWORD wait)
{
	_SFILE::logfile("위젯 설치 타임아웃 이벤트 시작");
	BOOL b=FALSE;
	DWORD waitobject=0;
	hWaitEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	if(hWaitEvent)
	{
		waitobject = WaitForSingleObject(hWaitEvent,wait);
		if(waitobject==WAIT_TIMEOUT)
		{
			b=FALSE;
		}
		else if(waitobject==WAIT_OBJECT_0)
		{
			b=TRUE;
		}
		CloseHandle(hWaitEvent); hWaitEvent=NULL;
	}
	_SFILE::logfile("위젯 설치 타임아웃 이벤트 종료");
	return b;
}
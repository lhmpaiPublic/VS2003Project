

#include "StdAfx.h"
#include "staticmyfile.h"
#include <Shlwapi.h>
#include "installdata.h"
#include "PCSCControl.h"

#define  MAX_COOPER_NUM 60

#define INF_FILE  "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf"
#define DLL_FILE  "C:\\Program Files\\AnyQuitous\\PokoUSB\\WinLockDll.dll"
#define UDLL_FILE "C:\\Program Files\\AnyQuitous\\PokoUSB\\UDll.dll"

std::deque<CString> inf;
CInstalldata::CInstalldata(void):
mcooper("0000"),
hEvent(NULL),
pointerflag(0),
szNewVersion("")
{
}
DWORD WINAPI CInstalldata::ThreadProc(LPVOID param)
{
	HANDLE Event = (HANDLE)param;
	CStaticMyFile::ProcessKill("Poko.exe");
	CStaticMyFile::ExistKillProcess(inf);
	while(TRUE)
	{
		if(!CStaticMyFile::ExistProcess("Poko.exe")&&!CStaticMyFile::FindProcess(inf))
		{
			SetEvent(Event);
			break;
		}
		Sleep(50);
		CStaticMyFile::ProcessKill("Poko.exe");		CStaticMyFile::ExistKillProcess(inf);
	}
	return 0;
}

CInstalldata::~CInstalldata(void)
{
}
BOOL CInstalldata::initPCSCControl()
{
	
	DWORD ThreadId=NULL;
	HANDLE hThread=NULL;
	BOOL b=FALSE;
	int fileversion=0;
	int currentversion=0;
	CString curinf;

	CardConnect();
	ReadVersion();
	if(NewCompare(COOPER))
	{
		b=TRUE;
		for(std::set<CString>::iterator t=verinf.begin(); t!=verinf.end();t++)
		{
			inf.push_back(t->Mid(1,4)+"PokoUSB.e");
		}
		hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
		hThread = CreateThread(NULL, 0, CInstalldata::ThreadProc, (PVOID)hEvent, 0, &ThreadId);
		CloseHandle(hThread);
		
	}
	if(b)
	{
		CStaticMyFile::logfile("install 설치파일 설치한다");
		UpDateFiledata();
	}
	if(hEvent)
	{
		CloseHandle(hEvent);  hEvent =NULL;
	}
	return b;
}
BOOL CInstalldata::UpDateFiledata()
{
	BOOL b=FALSE;
	CString topath, frompath;
	char CurrentName[256];
	GetModuleFileName(0,CurrentName,sizeof(CurrentName));
	char * ActiveName =strrchr(CurrentName,'\\');
	ActiveName++;
	strcpy(ActiveName,".\\PokoUSB\\*.*");
	CStaticMyFile::logfile("%s\n",CurrentName);

	frompath = CurrentName;
	topath = "C:\\Program Files\\AnyQuitous\\PokoUSB";

	CString PokoUSB =		"C:\\Program Files\\AnyQuitous\\PokoUSB\\"+ mcooper+"PokoUSB.e";
	CString Security =		"C:\\Program Files\\AnyQuitous\\PokoUSB\\"+ mcooper+"Security.e";
	CString Poko =			POKO;
	CString Vsion =		INF_FILE;
	CString WinDLLLock =	DLL_FILE;
	CString UDLL = UDLL_FILE;
	if(!CStaticMyFile::FindFileAndFolder(Poko))
	{
		CString strDestDir[2];
		strDestDir[0] = "C:\\Program Files\\AnyQuitous\\";
		strDestDir[1] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\";
		for(int i = 0; i < 2;i++)
			CreateDirectory(strDestDir[i],NULL);
	}
	else
	{
		WaitForSingleObject(hEvent, INFINITE);
		CStaticMyFile::RemveFile(Poko);
		CStaticMyFile::RemveFile(PokoUSB);
		CStaticMyFile::RemveFile(Security);
		CStaticMyFile::RemveFile(WinDLLLock);
		CStaticMyFile::RemveFile(UDLL);
		b=TRUE;
		
	}
	//디렉토리 전체를 카피한다
	CStaticMyFile::FileCopy(AfxGetMainWnd()->m_hWnd, frompath, topath);
	//inf파일 갱신하기 위해서 바뀐 부분만 저장한다
	CStaticMyFile::logfile("플러그 복사 완료");
	WriteVersion();
	return b;
}
void CInstalldata::AttributeNormal(CString topath, CString cooper)
{
	CString PokoPath = topath + "\\" + cooper + "PokoUSB.e";
	CString SecurityPath = topath + "\\" + cooper + "Security.e";
	CString Poko = topath + "\\Poko.exe";
	CString version = topath + "\\version.inf";

	SetFileAttributes((LPCSTR)topath, FILE_ATTRIBUTE_NORMAL);
	SetFileAttributes((LPCSTR)PokoPath, FILE_ATTRIBUTE_NORMAL);
	SetFileAttributes((LPCSTR)SecurityPath, FILE_ATTRIBUTE_NORMAL);
	SetFileAttributes((LPCSTR)Poko, FILE_ATTRIBUTE_NORMAL);
	SetFileAttributes((LPCSTR)version, FILE_ATTRIBUTE_NORMAL);
}
BOOL CInstalldata::CardConnect()
{
	szNewVersion=COOPER;	mcooper= szNewVersion.Mid(1,4); 
	return TRUE;
}
//--------------------------------------------------------------
//|
//|inf 버전정보를 읽는다 inf가 없으면 만들고 
//|
//---------------------------------------------------------------
bool CInstalldata::ReadVersion()
{
	CString str1;
	int cardcooper = 0;
	char fname[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf";
	HANDLE hFile; 
	if(CStaticMyFile::FindFileAndFolder(fname))
	{
		hFile = CreateFile(fname,		   // open .geb 					
			GENERIC_ALL,              // open for reading 
			FILE_SHARE_READ,           // share for reading 
			NULL,                      // no security 
			OPEN_EXISTING,             // existing file only 
			FILE_ATTRIBUTE_NORMAL,     // normal file 
			NULL);                     // no attr. template 

		if (hFile == INVALID_HANDLE_VALUE) 
		{ 
			AfxMessageBox("inf파일을 찾거나 만들지 못했다 재부팅해주세요");
			return false;
		} 

		// Read to Cooper code
		DWORD dwSize=GetFileSize(hFile,NULL);
		CloseHandle(hFile);
		if(dwSize==0) return true;
		// read file
		FILE *stream;
		if((stream=fopen(fname,"rb")) == NULL) 
		{
			AfxMessageBox("파일이 없습니다 재부팅해주세요");
			return false;
		}

		char  strbuffer[13];
		while(!feof(stream))
		{
			fscanf(stream, "%s", strbuffer);
			if(strcmp(strbuffer,"")==0) continue;
			CStaticMyFile::logfile("%s",strbuffer);
			verinf.insert(strbuffer);
		}
		for(std::set<CString>::iterator t=verinf.begin(); t!=verinf.end();t++)
		{
			CStaticMyFile::logfile("%s",*t);
		}
		fclose(stream);	
	}
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// version 기록한다
//
//////////////////////////////////////////////////////////////////////////
bool CInstalldata::WriteVersion()
{
	char fname[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf";
	//	HANDLE hFile; 
	CStaticMyFile::logfile("inf파일에 로그 갱신");
	if(CStaticMyFile::FindFileAndFolder(fname))
	{
		CStaticMyFile::logfile("파일이 있을때 들어온다.....");
		CStaticMyFile::logfile("inf파일에 로그 열고.........");
		std::deque<CString> sstring;
		CString dat;
		CStaticMyFile::logfile("데큐, 생성, 맵,.....");
		if(verinf.empty())
		{
			CStaticMyFile::logfile("파일이 비엇다"); return FALSE;
		}
		CStaticMyFile::logfile("파일 이 있다");
		for(std::set<CString>::iterator t=verinf.begin(); t!=verinf.end();t++)
		{
			CStaticMyFile::logfile("%s",*t);
			sstring.push_back(*t);
		}
		CStaticMyFile::logfile("맵데이타를 데큐에 넣는다....");
		FILE *stream;
		stream = fopen(fname, "w");
		if(stream)
		{
			for(int i=0; i< (int)sstring.size()-1; i++)
			{
				fprintf(stream,"%s\n",(LPSTR)(LPCTSTR)sstring[i]);
			}
			fprintf(stream,"%s",(LPSTR)(LPCTSTR)sstring[i]);
		}
		fclose(stream);
		return TRUE;
	}
	return FALSE;
}
bool CInstalldata::NewCompare(CString New)
{
	CString code="";
	CString dat;
	std::set<CString>::iterator it=verinf.find(New);
	if(it!=verinf.end())
	{
		if(memcmp((LPSTR)(LPCTSTR)*it,New,12)>=0)
			return false;
	}
	verinf.insert(New);
	for(std::set<CString>::iterator t=verinf.begin(); t!=verinf.end();t++)
	{
		CStaticMyFile::logfile("%s",*t);
	}
	return true;
}

#include "stdAfx.h"
#include "resistandinf.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CInfFileReg* CInfFileReg::pinf=NULL;
//생성자
CInfFileReg::CInfFileReg(void)
{
}
//소멸자
CInfFileReg::~CInfFileReg(void)
{
	
}
void CInfFileReg::init()
{
	pinf=this;
	ReadVersion();
}
//--------------------------------------------------------------
//|
//|inf 버전정보를 읽는다 inf가 없으면 만들고 
//|
//---------------------------------------------------------------
bool CInfFileReg::ReadVersion()
{
	CString str1;
	int cardcooper = 0;
	char fname[] = MYQ_PLUGINF;
	HANDLE hFile; 
	hFile = CreateFile(fname,		   // open .geb 					
		GENERIC_READ,              // open for reading 
		FILE_SHARE_READ,           // share for reading 
		NULL,                      // no security 
		OPEN_ALWAYS,             // existing file only 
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

	// read file
	FILE *stream;
	if((stream=fopen(fname,"rb")) == NULL) 
	{
		AfxMessageBox("파일이 없습니다 재부팅해주세요");
		return false;
	}

	char  strbuffer[32];
	char  alliance[5];
	char  version[13];
	while(!feof(stream))
	{
		fscanf(stream, "%s", strbuffer);
		if(strcmp(strbuffer,"")==0) continue;
		ZeroMemory(alliance,sizeof(alliance));
		ZeroMemory(version,sizeof(version));
		memcpy(alliance,strbuffer+1,4);
		memcpy(version,strbuffer,12);
		verinf[alliance]=version;
	}
	fclose(stream);	
	/*for(mapit it = verinf.begin(); it!=verinf.end(); it++)
	{
		_SFILE::logfile("%s, %s\n",it->first, it->second);
	}*/
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// version 기록한다
//
//////////////////////////////////////////////////////////////////////////
bool CInfFileReg::WriteVersion(CString alliance, CString version)
{
	verinf[alliance]=version;
	FILE *stream;
	char fname[] = MYQ_PLUGINF;
	stream = fopen(fname, "w");
	if(stream)
	{
		for(mapit it = verinf.begin(); it!=verinf.end(); it++)
		{
			fprintf(stream,"%s\n",(LPSTR)(LPCTSTR)it->second);
		}
	}
	fclose(stream);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
BOOL CInfFileReg::Resist_SecurityActive()
{
	CString subk="Software\\AnyQuitous\\";
	CString cooper = Resist_GetString("Cooper");
	CString setting=_MFILE::GetHkeyReadStringData(HKEY_CURRENT_USER,subk+cooper+"PokoUSB\\Setting","Security");
	if(setting == "TRUE")
		return TRUE;
	else if(setting == "FALSE")
		return FALSE;
	return FALSE;
}

CString CInfFileReg::Resist_GetString(LPCTSTR entry)
{
	return AfxGetApp()->GetProfileString("Setting", entry);
}
BOOL CInfFileReg::Resist_SettingString(LPCTSTR entry,LPCTSTR values)
{
	if(AfxGetApp()->WriteProfileString("Setting", entry, values))
		return TRUE;
	return FALSE;
}

CString CInfFileReg::inf_GetCooperVersion(CString cooper)
{
	mapit it = verinf.find(cooper);
	if(it==verinf.end())
		return "";
	return it->second;
}
CString CInfFileReg::inf_SetCooperVersion(LPCSTR cooper, CString version)
{
	char tversion[VERSION_LEN];
	memset(tversion,0,VERSION_LEN);
	memcpy(tversion,version,version.GetLength());
	if(_tcslen(tversion)<VERSION_LEN-1)
	{
		sprintf(tversion,"S%s_000001",cooper);
	}
	if(Resist_SettingString("Cooper",cooper))
	{
		WriteVersion(cooper,tversion);
		return tversion;
	}
	return "";
}
CString CInfFileReg::inf_downloadcooperupdate(LPCSTR cooper)
{
	CString str;
	str =inf_GetCooperVersion(cooper);
	if(str.GetLength()==0)
	{
		//dll이 없으면 무조건 다운로드
		str = inf_SetCooperVersion(cooper,"");
	}
	return str;
}
BOOL CInfFileReg::Resist_GetDownloadComplet()
{
	CString downcode = Resist_GetString("DownLoadComplet");
	if(downcode.Compare("TRUE")==0)
	{
		if(Resist_SettingString("DownLoadComplet","FALSE"))
			return TRUE;
	}
	return FALSE;
}
// BIniFile.cpp: implementation of the CBIniFile class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "BIniFile.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

CBIniFile* CBIniFile::ini=NULL;
char CBIniFile::getpath[MAX_PATH]={0,};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CBIniFile::CBIniFile()
{
	::memset(m_szFileName, 0x00, MAX_PATH);
}

CBIniFile::CBIniFile(LPCTSTR lpFileName)
{
	::lstrcpy(m_szFileName, lpFileName);
	ini=this;
}

CBIniFile::~CBIniFile()
{

}

void CBIniFile::SetFileName(LPCTSTR lpFileName)
{
	::lstrcpy(m_szFileName, lpFileName);
}

BOOL CBIniFile::WriteProfileSection(LPCTSTR lpszSection, LPCTSTR lpString)
{
	return ::WritePrivateProfileSection(lpszSection, lpString, m_szFileName);
}


BOOL CBIniFile::WriteProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpString)
{
	return ::WritePrivateProfileString(lpszSection, lpKeyName, lpString, m_szFileName);
}

BOOL CBIniFile::WriteProfileStruct(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPVOID lpStruct, UINT uSizeStruct)
{
	return ::WritePrivateProfileStruct(lpszSection, lpKeyName, lpStruct, uSizeStruct, m_szFileName);
}

DWORD CBIniFile::GetProfileSectionNames(LPTSTR lpszReturnBuffer, DWORD nSize)
{
	return ::GetPrivateProfileSectionNames(lpszReturnBuffer, nSize, m_szFileName);
}

DWORD CBIniFile::GetProfileSection(LPCTSTR lpszSection, LPTSTR lpReturnedString, DWORD nSize)
{
	return ::GetPrivateProfileSection(lpszSection, lpReturnedString, nSize, m_szFileName);
}

DWORD CBIniFile::GetProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpDefault, LPTSTR lpReturnedString, DWORD nSize)
{
	return ::GetPrivateProfileString(lpszSection, lpKeyName, lpDefault, lpReturnedString, nSize, m_szFileName);
}
DWORD CBIniFile::GetProfileString(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPCTSTR lpDefault)
{
	ZeroMemory(getpath,MAX_PATH);
	return ::GetPrivateProfileString(lpszSection, lpKeyName, lpDefault, getpath, MAX_PATH, m_szFileName);
}

UINT CBIniFile::GetProfileInt(LPCTSTR lpszSection, LPCTSTR lpKeyName, INT nDefault)
{
	return ::GetPrivateProfileInt(lpszSection, lpKeyName, nDefault, m_szFileName);
}

BOOL CBIniFile::GetProfileStruct(LPCTSTR lpszSection, LPCTSTR lpKeyName, LPVOID lpStruct, UINT uSizeStruct)
{
	return ::GetPrivateProfileStruct(lpszSection, lpKeyName, lpStruct, uSizeStruct, m_szFileName);
}
void CBIniFile::initsetting()
{
	if(GetProfileString("Security","설정",NULL)==0)
	{
		WriteProfileString("Security","cooper","");
		WriteProfileString("Security","설정","FALSE");
		WriteProfileString("Security","카드번호","");
		WriteProfileString("Security","PictuePath","");
		ini_SetSecrityActive("");
		WriteProfileString("Update","설정","");
		WriteProfileString("Update","Auto","");
		WriteProfileString("Driver","AQ20A","");
		WriteProfileString("Widget","DownLoad","");
	}
	WriteProfileString("AECTIVEWINDOW","COOPER","");
}
BOOL CBIniFile::Update_Settingfind()
{
	GetProfileString("Update","설정",NULL);
	if(strcmp(getpath,"TRUE")==0)
	{
		ini_Widgetupdate("");
		return TRUE;
	}
	return FALSE;
}
BOOL CBIniFile::Security_Settingfind()
{
	GetProfileString("Security","설정",NULL);
	if(strcmp(getpath,"TRUE")==0)
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CBIniFile::SetSettingCooperVersion(LPCSTR cooper, CString version)
{
	if(WriteProfileString("Security","cooper",cooper))
	{
		if(GetProfileString("Setting",cooper,NULL)==0)
		{
			if(version.GetLength()==0)
			{
				sprintf(version.GetBuffer(13),"S%s_000001",cooper);
			}
			WriteProfileString("Setting",cooper,version);
		}
		return TRUE;
	}
	return FALSE;
}

void CBIniFile::Ini_securitysetting(LPCSTR set, LPCSTR serial, LPCSTR path)
{
	WriteProfileString("Security","설정",set);
	WriteProfileString("Security","카드번호",serial);
	WriteProfileString("Security","PictuePath",path);
}
void CBIniFile::ini_cooperupdate(LPCSTR cooper, LPCSTR version)
{
	WriteProfileString("Setting",cooper,version);
}

void CBIniFile::ini_driverAQ20Aupdate(LPCSTR cooper)
{
	GetProfileString("Driver","AQ20A",NULL);
	if(strcmp(getpath,"TRUE")!=0)
	{
		WriteProfileString("Driver","AQ20A","TRUE");
	}
	WriteProfileString("AECTIVEWINDOW","COOPER",cooper);
}
void CBIniFile::ini_Widgetupdate(LPCSTR set)
{
	WriteProfileString("Update","설정",set);
}
BOOL CBIniFile::ini_WidgetActiveWindow()
{
	if(GetProfileString("AECTIVEWINDOW","COOPER",NULL)==0)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CBIniFile::ini_InstallDriver()
{
	GetProfileString("Driver","AQ20A",NULL);
	if(strcmp(getpath,"TRUE")!=0)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CBIniFile::ini_InstallWidget(LPCSTR cooper)
{
	if(GetProfileString("Setting",cooper,NULL)==0)
	{
		return FALSE;
	}
	return TRUE;
}
void CBIniFile::ini_initActiveWindowInstance()
{
	WriteProfileString("AECTIVEWINDOW","COOPER","");
}
void CBIniFile::ini_SetSecrityActive(CString set)
{
	WriteProfileString("Security","작동",set);
}
BOOL CBIniFile::ini_GetSecrityActive()
{
	GetProfileString("Security","작동",NULL);	
	if(strcmp(getpath,"TRUE")==0)
	{
		return TRUE;
	}
	return FALSE;
}

//다운로드가 완료 되면 ini파일에 기록한다
BOOL CBIniFile::SetDownloadComplet(LPCSTR set)
{
	if(WriteProfileString("Widget","DownLoad",set))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CBIniFile::GetDownloadComplet()
{
	GetProfileString("Widget","DownLoad",NULL);	
	if(strcmp(getpath,"TRUE")==0)
	{
		if(SetDownloadComplet(""))
			return TRUE;
	}
	return FALSE;
}
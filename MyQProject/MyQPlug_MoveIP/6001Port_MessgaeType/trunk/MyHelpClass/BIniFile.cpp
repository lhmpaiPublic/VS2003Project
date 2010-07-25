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
TCHAR CBIniFile::getpath[MAX_PATH]={0,};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CBIniFile::CBIniFile()
{
	::memset(m_szFileName, 0x00, sizeof(TCHAR)*MAX_PATH);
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
	GetProfileString("Security","설정",NULL);
	if(_tcslen(getpath)==0)
	{
		WriteProfileString("Security","cooper","");
		WriteProfileString("Security","설정","FALSE");
		WriteProfileString("Security","카드번호","");
		WriteProfileString("Security","PictuePath","");
		ini_SetSecrityActive("");
		WriteProfileString("Update","설정","");
		WriteProfileString("Driver","AQ20A","");
		WriteProfileString("Driver","M350","");
		WriteProfileString("Widget","DownLoadday","");
		WriteProfileString("Widget","DownLoadcode","");
	}
	WriteProfileString("AECTIVEWINDOW","COOPER","");
}
void CBIniFile::Update_Settingcooper(LPCTSTR cooper)
{
	WriteProfileString("Security","cooper",cooper);
	WriteProfileString("Update","설정",cooper);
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
CString CBIniFile::SetSettingCooperVersion(LPCSTR cooper, CString version)
{
	ZeroMemory(getpath,MAX_PATH);
	memcpy(getpath,version,version.GetLength());
	if(version.GetLength()<VERSION_LEN-1)
	{
		sprintf(getpath,"S%s_000001",cooper);
	}
	if(WriteProfileString("Setting",cooper,getpath))
		return getpath;
	return "";
}

void CBIniFile::Ini_securitysetting(LPCSTR set, LPCSTR serial, LPCSTR path)
{
	WriteProfileString("Security","설정",set);
	WriteProfileString("Security","카드번호",serial);
	WriteProfileString("Security","PictuePath",path);
}
CString CBIniFile::Ini_Getchipserial()
{
	GetProfileString("Security","카드번호",NULL);
	if(_tcslen(getpath))
	{
		return getpath;
	}
	return "";
}
void CBIniFile::ini_cooperupdate(LPCSTR cooper, LPCSTR version)
{
	WriteProfileString("Setting",cooper,version);
	Update_Settingcooper(cooper);
}

CString CBIniFile::ini_GetWidgetupdatecooper()
{
	GetProfileString("Update","설정",NULL);
	if(_tcslen(getpath))
	{
		WriteProfileString("Update","설정","");
		return getpath;
	}
	return "";
}
BOOL CBIniFile::ini_WidgetActiveWindow()
{
	GetProfileString("AECTIVEWINDOW","COOPER",NULL);
	if(_tcslen(getpath))
	{
		return TRUE;
	}
	return FALSE;
}
CString CBIniFile::GetActiveCooper()
{
	GetProfileString("AECTIVEWINDOW","COOPER",NULL);
	if(_tcslen(getpath))
	{
		return getpath;
	}
	return "";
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
	GetProfileString("Setting",cooper,NULL);
	if(_tcslen(getpath))
	{
		return TRUE;
	}
	return FALSE;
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
	if(_tcscmp(getpath,"TRUE")==0)
	{
		if(SetDownloadComplet(""))
			return TRUE;
	}
	return FALSE;
}
void CBIniFile::ini_driverupdate(LPCTSTR drivername)
{
	GetProfileString("Driver",drivername,NULL);
	if(strcmp(getpath,"TRUE")!=0)
	{
		WriteProfileString("Driver",drivername,"TRUE");
	}
}
void CBIniFile::ini_Activecooperupdate(LPCSTR cooper)
{
	WriteProfileString("AECTIVEWINDOW","COOPER",cooper);
	if(_tcslen(cooper))
		WriteProfileString("Security","cooper",cooper);
}

CString CBIniFile::ini_downloadcooperupdate(LPCSTR cooper)
{
	GetProfileString("Setting",cooper,NULL);
	if(_tcslen(getpath)==0)
	{
		//dll이 없으면 무조건 다운로드
		return SetSettingCooperVersion(cooper,"");
	}
	return getpath;
}

BOOL CBIniFile::ini_downloadday(LPCSTR cooper)
{
	TCHAR day[MAX_DAT];
	memset(day,0,sizeof(TCHAR)*MAX_DAT);
	time_t  t;
	struct  tm* tm=NULL;
	time(&t);
	tm = localtime( &t );
	wsprintf(day,"%04d%02d%02d",1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
	GetProfileString("Widget","DownLoadday",NULL);
	if(_tcscmp(day,getpath)!=0)
	{
		WriteProfileString("Widget","DownLoadday",day);
		WriteProfileString("Widget","DownLoadcdoe",cooper);
		return TRUE;
	}
	else
	{
		return ini_downloadcodefind(cooper);
	}
	return FALSE;
}
BOOL CBIniFile::ini_downloadcodefind(LPCSTR cooper)
{
	GetProfileString("Widget","DownLoadcdoe",NULL);
	if(_STRING::findCString(getpath, cooper)==FALSE)
	{
		TCHAR path[MAX_PATH];
		wsprintf(path,"%s,%s",getpath,cooper);
		WriteProfileString("Widget","DownLoadcdoe",path);
		return TRUE;
	}
	return FALSE;
}
CString CBIniFile::ini_GetSecuritycooper()
{
	GetProfileString("Security","cooper",NULL);
	if(_tcslen(getpath))
	{
		return getpath;
	}
	return "";
}
//--------------------------------------------------------------
//|
//|제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
BOOL CBIniFile::Resist_PlugSecurityActive(DWORD code)
{
	TCHAR regvalue[MAX_PATH];
	sprintf(regvalue,"%s\\%04d%s","Software\\AnyQuitous",code,"PokoUSB\\Setting");
	CString setting=_REGCL::GetHkeyReadStringData(HKEY_CURRENT_USER,regvalue,"Security");
	if(setting.Compare("TRUE")==0)
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Notic Date(날짜 설정)
//|
//---------------------------------------------------------------
void CBIniFile::NoticChackDateSetting(LPCSTR Cooper, LPCSTR curdate)
{
	char buf[32];
	sprintf(buf,"%s_Chack",Cooper);
	WriteProfileString("Notic",buf,curdate);

	LONG64 chcount = GetNoticChackCount(Cooper)+1;
	sprintf(buf,"%s_ChackCount",Cooper);
	char countbuf[4];
	WriteProfileString("Notic",buf,_i64toa(chcount,countbuf,10));
}
BOOL CBIniFile::GetNoticPeriodChack(LPCSTR Cooper, LPCSTR curdate)
{
	if(_atoi64(curdate) - GetNoticPeriodPeriod(Cooper)>0)
		return FALSE;
	return TRUE;
}
BOOL CBIniFile::GetNoticChackDate(LPCSTR Cooper, LPCSTR curdate)
{
	char buf[32];
	sprintf(buf,"%s_Chack",Cooper);
	GetProfileString("Notic",buf,NULL);
	LONG64 num=0;
	if(_tcslen(getpath))
	{
		num = _atoi64(getpath);
	}
	if((_atoi64(curdate)-num)>0)
		return TRUE;
	return FALSE;
}

void CBIniFile::NoticPeriodRenewSetting(LPCSTR Cooper, LPCSTR renew)
{
	if(_atoi64(renew)-GetNoticPeriodRenew(Cooper)>0)
	{
		char buf[32];
		sprintf(buf,"%s_ReNew",Cooper);
		WriteProfileString("Notic",buf,renew);

		sprintf(buf,"%s_ChackCount",Cooper);
		WriteProfileString("Notic",buf,_T("0"));
	}
}
void CBIniFile::NoticPeriodPeriodSetting(LPCSTR Cooper, LPCSTR period)
{
	if(_atoi64(period)-GetNoticPeriodPeriod(Cooper)>0)
	{
		char buf[32];
		sprintf(buf,"%s_Period",Cooper);
		WriteProfileString("Notic",buf,period);
	}
}
LONG64 CBIniFile::GetNoticPeriodRenew(LPCSTR Cooper)
{
	char buf[32];
	sprintf(buf,"%s_ReNew",Cooper);
	GetProfileString("Notic",buf,NULL);
	if(_tcslen(getpath))
	{
		return _atoi64(getpath);
	}
	return 0;
}
LONG64 CBIniFile::GetNoticPeriodPeriod(LPCSTR Cooper)
{
	char buf[32];
	sprintf(buf,"%s_Period",Cooper);
	GetProfileString("Notic",buf,NULL);
	if(_tcslen(getpath))
	{
		return _atoi64(getpath);
	}
	return 0;
}
LONG64 CBIniFile::GetNoticChackCount(LPCSTR Cooper)
{
	char buf[32];
	sprintf(buf,"%s_ChackCount",Cooper);
	GetProfileString("Notic",buf,NULL);
	if(_tcslen(getpath))
	{
		return _atoi64(getpath);
	}
	return 0;
}
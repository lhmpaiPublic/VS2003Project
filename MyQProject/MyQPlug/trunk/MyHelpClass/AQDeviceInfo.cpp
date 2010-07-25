
#include "stdAfx.h"
#include <setupapi.h>
#include <cfgmgr32.h>

strList CAQDeviceInfo::SCard;
strList CAQDeviceInfo::MemCon;
strList CAQDeviceInfo::SCDeviceInfo;
strList CAQDeviceInfo::SCardPort;
strList CAQDeviceInfo::MemPort;
CString CAQDeviceInfo::SCardConnect="";
CString CAQDeviceInfo::MemConnect="";
BOOL  CAQDeviceInfo::bstartMemory=FALSE;

#define  AQ20AVIDPID "Vid_0471&Pid_040f"
#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CAQDeviceInfo::CAQDeviceInfo(void)
{
	SCard.clear();
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CAQDeviceInfo::~CAQDeviceInfo(void)
{
}
//--------------------------------------------------------------
//|
//|스마트카드 정보 저장
//|
//---------------------------------------------------------------
BOOL CAQDeviceInfo::SmartCardSetting(strList _scard)
{
	if(GetMemoryCard()&&_scard.empty())
	{
		MessageBox(NULL,"스마트카드를 다시 장착해주세요","스마트카드",MB_OK);
	}
	if(_scard.size()==SCard.size())
		return FALSE;
	for (int i=0; i<(int)_scard.size(); i++)
	{
		CString str=_scard[i];
		if(SCard.size())
		{
			strListIt it = find(SCard.begin(), SCard.end(), str);
			if(it==SCard.end())
			{
				SCard.push_back(str);
			}
		}
		else
		{
			SCard.push_back(str);
		}
	}
	CString DeleteSCard="";
	for (int i=0; i<(int)SCard.size(); i++)
	{
		strListIt it = find(_scard.begin(), _scard.end(), SCard[i]);
		if(it==_scard.end())
		{
			DeleteSCard=SCard[i];
			_STRING::DeleteVector(SCard, i);
		}
	}
	for (int i=0; i<(int)SCard.size(); i++)
	{
		_SFILE::logfile("스마트카드리스트:%d번째:%s",i,SCard[i]);
	}
	if(DeleteSCard.GetLength()&&SCardConnect.Compare(DeleteSCard)==0)
	{
		SCardConnect="";
		return TRUE;
	}
	return FALSE;
}
BOOL CAQDeviceInfo::SCardConnectGrasp()
{
	if(SCardConnect.Compare("")==0&&SCard.size())
		return TRUE;
	return FALSE;
}
UINT CAQDeviceInfo::SCardSize()
{
	return (UINT)SCard.size();
}
void CAQDeviceInfo::SCardConnectFail()
{
	if(SCard.size()&&SCardConnect.GetLength())
		SCardConnect="";
}
CString CAQDeviceInfo::SCardConnectName()
{
	if(SCard.size())
	{
		SCardConnect=SCard[0];
		return SCardConnect;
	}
	return "";
}
//--------------------------------------------------------------
//|
//|메모리 정보 저장
//|
//---------------------------------------------------------------
BOOL CAQDeviceInfo::MemoryInfoSetting(strList _meminfo)
{
	BOOL b=FALSE;
	for (int i=0; i<(int)_meminfo.size(); i++)
	{
		CString str=_meminfo[i];
		if(MemCon.size())
		{
			strListIt it = find(MemCon.begin(), MemCon.end(), str);
			if(it==MemCon.end())
			{
				MemCon.push_back(str); b=TRUE;
			}
		}
		else
		{
			MemCon.push_back(str); b=TRUE;
		}
	}
	for (int i=0; i<(int)MemCon.size(); i++)
	{
		strListIt it = find(_meminfo.begin(), _meminfo.end(), MemCon[i]);
		if(it==_meminfo.end())
		{
			_STRING::DeleteVector(MemCon, i); b=TRUE;
		}
	}
	for (int i=0; i<(int)MemCon.size(); i++)
	{
		_SFILE::logfile("메모리컨트롤목록:%d번째:%s",i,MemCon[i]);
	}
	return b;
}
CString CAQDeviceInfo::MemContrlConnectName()
{
	if(MemCon.size())
	{
		MemConnect=MemCon[0];
		return MemConnect;
	}
	return "";
}
BOOL CAQDeviceInfo::TypeMemory()
{
	if(MemCon.size())
	{
		return TRUE;
	}
	return FALSE;
}
void CAQDeviceInfo::SetMemoryCard()
{
	bstartMemory=TRUE;
}
BOOL CAQDeviceInfo::GetMemoryCard()
{
	if(bstartMemory)
	{
		bstartMemory=FALSE; return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트카드 디바이스 정보 저장
//|
//---------------------------------------------------------------
CString CAQDeviceInfo::SCDeviceInfoAdd(LPSTR _deviceinfo)
{
	vector<CString> data;
	CString InVidPid="";
	_STRING::Tokenize(_deviceinfo,data,"#");
	_SFILE::logfile("--------추가할 디바이스------------------");
	_SFILE::logfile("VPID:%s",data[1]);
	_SFILE::logfile("리더네임:%s",data[2]);
	_SFILE::logfile("디바이스형태:%s",data[3]);
	if(data.size()>=4)
	{
		InVidPid=data[1];
		if(InVidPid.Compare(AQ20AVIDPID)==0)
		{
			if(SCDeviceInfo.size())
			{
				strListIt it = find(SCDeviceInfo.begin(), SCDeviceInfo.end(), _deviceinfo);
				if(it==SCDeviceInfo.end())
				{
					SCDeviceInfo.push_back(_deviceinfo);
				}
			}
			else
			{
				SCDeviceInfo.push_back(_deviceinfo);
			}
			_SFILE::logfile("--------디바이스(스마트카드)------------------");
			for (int i=0; i<(int)SCDeviceInfo.size(); i++)
			{
				data.clear();
				_STRING::Tokenize((LPSTR)(LPCTSTR)SCDeviceInfo[i],data,"#");
				_SFILE::logfile("-----%d번------",i);
				_SFILE::logfile("VPID:%s",data[1]);
				_SFILE::logfile("리더네임:%s",data[2]);
				_SFILE::logfile("디바이스형태:%s",data[3]);
			}
		}
	}
	return InVidPid;
}
CString CAQDeviceInfo::SCDeviceInfoDelete(LPSTR _deviceinfo)
{
	vector<CString> data;
	CString InVidPid="";
	_STRING::Tokenize(_deviceinfo,data,"#");
	_SFILE::logfile("--------지워야할 디바이스------------------");
	_SFILE::logfile("VPID:%s",data[1]);
	_SFILE::logfile("리더네임:%s",data[2]);
	_SFILE::logfile("디바이스형태:%s",data[3]);
	if(data.size()>=4)
	{
		InVidPid=data[1];
		if(InVidPid.Compare(AQ20AVIDPID)==0)
		{
			for (int i=0; i<(int)SCDeviceInfo.size(); i++)
			{
				CString compare = SCDeviceInfo[i];
				if(compare.Compare(_deviceinfo)==0)
				{
					_STRING::DeleteVector(SCDeviceInfo, i);
					break;
				}
			}
			_SFILE::logfile("--------디바이스(스마트카드)------------------");
			for (int i=0; i<(int)SCDeviceInfo.size(); i++)
			{
				data.clear();
				_STRING::Tokenize((LPSTR)(LPCTSTR)SCDeviceInfo[i],data,"#");
				_SFILE::logfile("-----%d번------",i);
				_SFILE::logfile("VPID:%s",data[1]);
				_SFILE::logfile("리더네임:%s",data[2]);
				_SFILE::logfile("디바이스형태:%s",data[3]);
			}
		}
	}
	return InVidPid;
}




BOOL CAQDeviceInfo::CheckSmartCard(strList _scardport)
{
	BOOL b=FALSE;
	for (int i=0; i<(int)_scardport.size(); i++)
	{
		CString str=_scardport[i];
		if(SCardPort.size())
		{
			strListIt it = find(SCardPort.begin(), SCardPort.end(), str);
			if(it==SCardPort.end())
			{
				SCardPort.push_back(str); b=TRUE;
			}
		}
		else
		{
			SCardPort.push_back(str); b=TRUE;
		}
	}
	for (int i=0; i<(int)SCardPort.size(); i++)
	{
		strListIt it = find(_scardport.begin(), _scardport.end(), SCardPort[i]);
		if(it==_scardport.end())
		{
			_STRING::DeleteVector(SCardPort, i); b=TRUE;
		}
	}
	return b;
}
BOOL CAQDeviceInfo::CheckMemory(strList _scardport)
{
	BOOL b=FALSE;
	for (int i=0; i<(int)_scardport.size(); i++)
	{
		CString str=_scardport[i];
		if(MemPort.size())
		{
			strListIt it = find(MemPort.begin(), MemPort.end(), str);
			if(it==MemPort.end())
			{
				MemPort.push_back(str); b=TRUE;
			}
		}
		else
		{
			MemPort.push_back(str); b=TRUE;
		}
	}
	for (int i=0; i<(int)MemPort.size(); i++)
	{
		strListIt it = find(_scardport.begin(), _scardport.end(), MemPort[i]);
		if(it==_scardport.end())
		{
			_STRING::DeleteVector(MemPort, i); b=TRUE;
		}
	}
	return b;
}
/*
BOOL CAQDeviceInfo::UdateDevicePort(CString szDevId,UINT Type)
{
	szDevId.MakeUpper();
	int idx = szDevId.Find('\\');
	ASSERT(-1!=idx);
	CString szClass=szDevId.Left(idx);
	DWORD dwFlag = DIGCF_ALLCLASSES|DIGCF_PRESENT;
	HANDLE hDevInfo = SetupDiGetClassDevs(NULL, szClass, NULL, dwFlag);
	if(INVALID_HANDLE_VALUE == hDevInfo)
	{
		AfxMessageBox("SetupDiGetClassDevs에러");
		return FALSE;
	}
	SP_DEVINFO_DATA* pspDevInfoData = (SP_DEVINFO_DATA*)HeapAlloc(GetProcessHeap(),0, sizeof(SP_DEVINFO_DATA));
	pspDevInfoData->cbSize = sizeof(SP_DEVINFO_DATA);
	strList List;
	for(int i=0; SetupDiEnumDeviceInfo(hDevInfo,i,pspDevInfoData); i++)
	{
		DWORD DataT;
		DWORD nSize=0;
		TCHAR buf[MAX_PATH];
		if(!SetupDiGetDeviceInstanceId(hDevInfo, pspDevInfoData,buf, sizeof(buf),&nSize))
		{
			_SFILE::logfile("SetupDiGetDeviceInstanceId에러");break;
		}
		CString PidVid=buf;
		int index = PidVid.ReverseFind('\\');
		if(szDevId.Compare(PidVid.Left(index))==0)
		{
			if(SetupDiGetDeviceRegistryProperty(hDevInfo,pspDevInfoData,SPDRP_PHYSICAL_DEVICE_OBJECT_NAME,&DataT, (PBYTE)buf,sizeof(buf),&nSize))
			{
				if(strlen(buf))
				{
					CString port=buf;
					int index=port.ReverseFind('-');
					CString tmp=port.Right((port.GetLength())-(index+1));
					List.push_back(tmp);
				}
			}
		}
	}
	if(pspDevInfoData) HeapFree(GetProcessHeap(),0,pspDevInfoData);
	SetupDiDestroyDeviceInfoList(hDevInfo);
	if(Type==USBTYPE_SCARD)
		return CheckSmartCard(List);
	else
		return CheckMemory(List);
	return FALSE;
}
*/

typedef struct tagvolumninfo
{
	char name[32];
	char filesystem[32]; 
	DWORD serialno;
	DWORD maxcomponentlen;
	DWORD flags;
}VOLUMN_INFO;

typedef struct tagdiskspace
{
	DWORD sectorspercluster;
	DWORD bytespersector;
	DWORD freeclusters;
	DWORD clusters;
}DISK_SPACE;

const char* GetDriveTypeCap(UINT type);
int CAQDeviceInfo::LogicalName()
{
	_SFILE::logfile("==========LogicalName=============");
	DWORD diskmask,drivetype;
	char drive[4]=" :\\";
	VOLUMN_INFO vi;
	DISK_SPACE ds;
	int i;
	diskmask = GetLogicalDrives();
	for(i=0 ;i<26 ;i++)
	{
		if(diskmask&(1<<i))
		{
			_SFILE::logfile("Drive %c:",'A'+i);
			drive[0]='A'+i;
			if(!GetVolumeInformation(drive,vi.name,sizeof(vi.name),&vi.serialno,&vi.maxcomponentlen,&vi.flags,vi.filesystem,sizeof(vi.filesystem)))
			{
				continue;
			}
			drivetype = GetDriveType(drive);
			_SFILE::logfile("Type: %s",GetDriveTypeCap(drivetype));
			_SFILE::logfile("Name: %s",vi.name);
			_SFILE::logfile("Serial No: %u",vi.serialno);
			_SFILE::logfile("MaxComponentLength: %u",vi.maxcomponentlen);
			_SFILE::logfile("Flags: %X",vi.flags);
			GetDiskFreeSpace(drive,&ds.sectorspercluster,&ds.bytespersector,&ds.freeclusters,&ds.clusters);
		}
	}
	return 0;
}

const char* CAQDeviceInfo::GetDriveTypeCap(UINT type)
{
	switch(type){
   case 1:
	   return ("없음");
	   break;
   case DRIVE_REMOVABLE:
	   return("착탈식디스크");
	   break;
   case DRIVE_FIXED:
	   return("고정디스크");
	   break;
   case DRIVE_REMOTE:
	   return("원격디스크");
	   break;
   case DRIVE_CDROM:
	   return("CDROM");
	   break;
   case DRIVE_RAMDISK:
	   return("램디스크");
	   break;
	}
	return "";
}
BOOL CAQDeviceInfo::StartRemoteRegistry(LPCTSTR lpServicName)
{
	SC_HANDLE scm = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);//SC_MANAGER_LOCK);//
	SC_HANDLE schRegistryService;
	SERVICE_STATUS ssRegistryStatus;
	LPQUERY_SERVICE_CONFIG lpRegistryConfig;
	DWORD dwConfigSize;
	lpRegistryConfig = (LPQUERY_SERVICE_CONFIG) LocalAlloc(LPTR, MYHELP_BUFOK);
	if (lpRegistryConfig == NULL)
	{
		return FALSE;
	}

	schRegistryService = OpenService( scm, lpServicName, SERVICE_START | SERVICE_CHANGE_CONFIG| SERVICE_QUERY_STATUS|SERVICE_QUERY_CONFIG);
	if (schRegistryService == NULL)
	{
		return FALSE;
	}

	if (!QueryServiceConfig(schRegistryService, lpRegistryConfig, MYHELP_BUFOK, &dwConfigSize))
	{
		return FALSE;
	}

	DWORD StartType = lpRegistryConfig->dwStartType;
	LocalFree(lpRegistryConfig);
	if (StartType == SERVICE_DISABLED||StartType == SERVICE_DEMAND_START)
	{
		if (!ChangeServiceConfig(schRegistryService, 
			SERVICE_NO_CHANGE, 
			SERVICE_AUTO_START, 
			SERVICE_NO_CHANGE, 
			NULL, NULL, NULL, NULL, NULL, NULL,NULL))
		{
			return FALSE;
		}
	}

	if (!QueryServiceStatus(schRegistryService, &ssRegistryStatus))
	{
		return FALSE;
	}
	if (ssRegistryStatus.dwCurrentState != SERVICE_RUNNING)
	{
		if (!MyStartService(schRegistryService, "Smart Card"))
			return FALSE;
	}
	CloseServiceHandle(schRegistryService); 
	return TRUE;
}
BOOL CAQDeviceInfo::MyStartService(SC_HANDLE schService, char* szServiceName)
{
	DWORD dwWaitTime;
	DWORD dwOldCheckPoint;
	DWORD dwStartTickCount;
	SERVICE_STATUS ssStatus;
	if (!(StartService(schService, 0, NULL)))
	{
		_SFILE::logfile ("24001");
		return FALSE;
	}
	if (!(QueryServiceStatus(schService, &ssStatus)))
	{
		_SFILE::logfile ("24002_%s",szServiceName);
	}
	dwStartTickCount = GetTickCount();
	dwOldCheckPoint = ssStatus.dwCheckPoint;
	while ( ssStatus.dwCurrentState == SERVICE_START_PENDING)
	{
		dwWaitTime = ssStatus.dwWaitHint / 10;
		if( dwWaitTime < 1000 )
			dwWaitTime = 1000;
		else if ( dwWaitTime > 10000 )
			dwWaitTime = 10000;
		Sleep(dwWaitTime);
		// Check the status again. 
		if (!QueryServiceStatus(schService, &ssStatus))
			break; 
		if ( ssStatus.dwCheckPoint > dwOldCheckPoint )
		{
			// The service is making progress.
			dwStartTickCount = GetTickCount();
			dwOldCheckPoint = ssStatus.dwCheckPoint;
		}
		else
		{
			if(GetTickCount()-dwStartTickCount > ssStatus.dwWaitHint)
			{
				// No progress made within the wait hint
				break;
			}
		}
	}
	if ( ssStatus.dwCurrentState == SERVICE_RUNNING )
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CAQDeviceInfo::SCardService()
{
	if(StartRemoteRegistry(SCardSvr))
	{
		return TRUE;
	}
	return FALSE;
}
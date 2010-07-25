#include "StdAfx.h"
#include "CUSBLib.h"
#include "DLLWrapper.h"
#include "../PopupDlg/ProgreessDlg.h"
#include "UDLLControl.h"
#include "../MyQWidgetDlg.h"

#define  DEAAULT_MEMORYPASSWORD "AnyQ5763"
#define  DEAAULT_MEMORYPASSWORDHINT "CompNume"
//--------------------------------------------------------------
//|
//|전역 스텍 메모리 객체 초기화
//|
//---------------------------------------------------------------
CUDLLControl* CUDLLControl::UDLL=NULL;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CUDLLControl::CUDLLControl(void):
m_wrapper(NULL),
m_devptr(NULL),
devcnt(0),
bSPortDisable(FALSE),
bMemoryFormat(FALSE),
winkilltime(0),
strSectorKind(""),
TotalMemory(0),
SecurityMemory(0),
PublicMemory(0),
dwFormatTime(0),
bSportUrl(0),
pProgress(NULL),
DeviceString(""),
bMemoryKill(FALSE),
bSystemSetKill(FALSE),
bAutoActiveKill(FALSE)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CUDLLControl::~CUDLLControl(void)
{
	RefreshFileSystem();
	if(m_devptr)
	{
		m_wrapper->UDLL_DestroyCUSBDevice(m_devptr);
		m_devptr=NULL;
	}
	if(m_wrapper)
	{
		delete m_wrapper; m_wrapper=NULL;
	}
	if(pProgress)
	{
		delete pProgress; pProgress=NULL;
	}
}
BOOL CUDLLControl::CreateUSB_UDLL()
{
	UDLL=this;
	//메모리 포맷 프로그래스바
	pProgress=new CProgreessDlg;
	if(pProgress)
	{
		pProgress->Create(CProgreessDlg::IDD);
		pProgress->SetWindowText("보안메모리");
	}
	//클래스를 포인터 선언르 생성한다
	m_wrapper= new CDLLWrapper;
	if(m_wrapper)
	{
		//UDLL.dll 파일 찾는 함수
		if (m_wrapper->Is_UDLL_CreateCUSBDevice())
		{
			m_devptr = m_wrapper->UDLL_CreateCUSBDevice();
			CStaticGDI::bMemoryType=IsMemory();
			if (!m_wrapper->UDLL_DeviceExist(m_devptr) )
			{
				return FALSE;
			}
			if(m_devptr)
			{
				if(CountDevice())
				{
					_SFILE::logfile("14010");
					return TRUE;
				}
			}
		}
	}
	_SFILE::logfile("14009");
	return FALSE;
}
BOOL CUDLLControl::CountDevice()
{
	RefreshFileSystem();
	BYTE str[256];
	if (m_wrapper->Is_UDLL_GetNumberOfDrive())
		devcnt = m_wrapper->UDLL_GetNumberOfDrive(m_devptr);
	else
		devcnt = 1;
	for (int i = 0; i < devcnt; i++)
	{
		m_wrapper->UDLL_SetCurrentDriveNumber(m_devptr, i);
		m_wrapper->UDLL_GetDeviceString(m_devptr, str);
		DeviceString=str;
		WORD PID, VID;
		m_wrapper->UDLL_GetDeviceID(m_devptr,&VID, &PID);
		if(VID==0x1307&&(PID==0x1169||PID==0x0165))
		{
			AllSectorRescue();
			bMemoryKill=TRUE;
			bSystemSetKill=TRUE;
			bAutoActiveKill=TRUE;
			return TRUE;
		}
	}
	DeviceString="";
	TotalMemory=0;	SecurityMemory=0;	PublicMemory=0;
	bMemoryKill=FALSE;
	bSystemSetKill=FALSE;
	bAutoActiveKill=FALSE;
	return FALSE;
}

//--------------------------------------------------------------
//|
//|CD DK 드라이버 네임
//|
//---------------------------------------------------------------
BOOL CUDLLControl::GetDriverRoot(BYTE root, char& letter) 
{
	letter=0;
	BYTE str[255];
	m_wrapper->UDLL_GetDriveLetter(m_devptr, root, str); //DRIVER_CDROM:get CDROM drive letter, DRIVER_DISK:get RMV drive letter
	letter = *((char *)str);
	if(letter!=0)
	{
		return TRUE;
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//|섹터 
//|
//---------------------------------------------------------------
CString CUDLLControl::SectorKind()
{
	strSectorKind="";
	if(DeviceString.GetLength())
	{
		DWORD DevState = m_wrapper->UDLL_GetDeviceState(m_devptr);
		if(DevState & CUSBDEV_STATUS_LUN1_EXIST)
		{
			if (DevState & CUSBDEV_STATUS_AUTORUN_ENABLE)
			{
				strSectorKind ="CDROM";
			}
			else
			{
				strSectorKind="Public2";
			}
		}
	}
	return strSectorKind;
}
BOOL CUDLLControl::SectorCDROM()
{
	if(SectorKind()=="CDROM")
	{
		_SFILE::logfile("16008");
		return TRUE;
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//|스마트 포트를 연결하는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortEnable() 
{
	// TODO: Add your control notification handler code here
	//스마트 포트를 연결하는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 3을 준다)
	if(m_wrapper->UDLL_EnableExternalPort(m_devptr,3))
	{
		bSPortDisable=FALSE; //bSportUrl=TRUE;
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트 포트를 끊는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SPortDisable() 
{
	// TODO: Add your control notification handler code here
	//스마트 포트를 끊는 함수(UDLL_CreateCUSBDevice로 생성한디바이스함수포인터,인수로 2을 준다)
	if(m_wrapper->UDLL_EnableExternalPort(m_devptr,2))
	{
		bSPortDisable=TRUE; bSportUrl=TRUE;
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트 포트
//|
//---------------------------------------------------------------
BOOL CUDLLControl::GetSPort()
{
	if(bSportUrl==TRUE)
	{
		bSportUrl=FALSE;	return FALSE;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|스마트메모리 패스워드를 바꾸는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ChangePW(CString oldpw, CString newpw, BOOL bhint)
{
	BOOL b=FALSE;
	if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
	{
		char *password = newpw.GetBuffer(newpw.GetLength());
		char *Oldpassword = oldpw.GetBuffer(oldpw.GetLength());
		if (m_wrapper->UDLL_TestPassword(m_devptr,Oldpassword,0))
		{
			if(bhint)
			{
				char oldhint[128];
				m_wrapper->UDLL_GetPasswordHint(m_devptr, oldhint );
				if(m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, oldhint))
					return TRUE;
			}
			else
			{
				char hint[128];
				sprintf(hint,"hint:%s",DEAAULT_MEMORYPASSWORDHINT);
				if(m_wrapper->UDLL_ChangePassword(m_devptr, Oldpassword, password, hint))
					return TRUE;
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트메모리 자동 패스워드 설정 해지
//|
//---------------------------------------------------------------
BOOL CUDLLControl::AutoChangePW(CString at)
{
	BOOL b=FALSE;
	if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
	{
		//char hint[128];
		//m_wrapper->UDLL_GetPasswordHint(m_devptr, hint );
		//CString h = hint;
		//CString pw = h.Mid(5,8);
		CString pw = DEAAULT_MEMORYPASSWORD;
		char *password = pw.GetBuffer(pw.GetLength());
		if (m_wrapper->UDLL_TestPassword(m_devptr,password,0))
		{
			char sethint[128];
			sprintf(sethint,"%s:%s",at,DEAAULT_MEMORYPASSWORDHINT);
			if(m_wrapper->UDLL_ChangePassword(m_devptr, password, password, sethint))
				return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|스마트메모리 Auto Pass
//|
//---------------------------------------------------------------
BOOL CUDLLControl::AutoPassworld(BOOL bIn)
{
	BOOL b=FALSE;
	if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
	{
		char hint[128]={0,};
		m_wrapper->UDLL_GetPasswordHint(m_devptr, hint);
		CString h = hint;
		if(bIn&&h.GetLength())
		{
			CString passhint = h.Right(8);
			if(passhint=="00000000") MemoryLogIn("00000000");
			else if(passhint=="CompNume")  MemoryLogIn(DEAAULT_MEMORYPASSWORD);
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리 로그인한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogIn(CString pw)
{
	DWORD DevState = m_wrapper->UDLL_GetDeviceState(m_devptr);
	if (DevState & CUSBDEV_STATUS_SECURITY_EXIST)
	{
		if(SecurityMemory>PublicMemory)
		{
			if(m_wrapper->UDLL_IsPasswordRegistered(m_devptr))
			{				
				char *password = pw.GetBuffer();
				m_wrapper->UDLL_FlushFileBuffer(m_devptr); 
				if(m_wrapper->UDLL_GetLastError(m_devptr) == FAIL_COUNT_OVER) 
				{
					_SFILE::logfile("14001");
					return FALSE;
				}
				else
				{
					//char oldhint[128];
					//m_wrapper->UDLL_GetPasswordHint(m_devptr, oldhint );
					_SFILE::logfile("14004_%s",password);
					if(m_wrapper->UDLL_TestPassword(m_devptr,password,1))
					{
						return TRUE;
					}
					else
					{
						_SFILE::logfile("14002");
						MessageBox(NULL,"보안메모리 로그인 실패","보안메모리",MB_OK);
					}
				}
			}
		}
		else
		{
			_SFILE::logfile("14003");
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리로그아웃한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::MemoryLogOut()
{
	if(m_wrapper)
	{
		m_wrapper->UDLL_FlushFileBuffer(m_devptr);//FlashBuffer Two Disk
		if(m_wrapper->UDLL_Logout(m_devptr))
		{
			_SFILE::logfile("14011");
			return TRUE;
		}
		_SFILE::logfile("14011");
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Refresh 함수
//|
//---------------------------------------------------------------
void CUDLLControl::RefreshFileSystem() 
{
	if(m_devptr)
	{
		m_wrapper->UDLL_RefreshFileSystem(m_devptr); 
	}
}
//--------------------------------------------------------------
//|
//|SafetyRemoval 함수
//|
//---------------------------------------------------------------
void CUDLLControl::SafetyRemoval() 
{
	m_wrapper->UDLL_SafetyRemoval(m_devptr);
}
//--------------------------------------------------------------
//|
//|메모리 팝업창을 닫는 함수
//|
//---------------------------------------------------------------
void CUDLLControl::SetKillMemoryWindow(void)
{
	winkilltime= 3000;
}
//--------------------------------------------------------------
//|
//|메모리 팝업창을 닫는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::KillMemoryWindow(void)
{
	char root;
	if(GetDriverRoot(DRIVER_DISK,root))
	{
		HWND d=NULL;
		char WinName[64];
		sprintf(WinName,"SmartMemory (%c:)", root);
		d = FindWindow(NULL, WinName);
		if(bMemoryKill)
		{
			if(d)
			{
				SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0); bMemoryKill=FALSE;
			}
			else
			{
				sprintf(WinName,"이동식 디스크 (%c:)", root);
				d = FindWindow(NULL, WinName);
				if(d)
				{
					SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0); bMemoryKill=FALSE;
				}
				else
				{
					sprintf(WinName,"%c:\\", root);
					d = FindWindow(NULL, WinName);
					if(d)
					{
						SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0); bMemoryKill=FALSE;
					}
				}

			}
		}
		if(_PROC::IsVISTA())
		{
			sprintf(WinName,"자동 실행");
			d = FindWindow(NULL, WinName);
			if(bAutoActiveKill)
			{
				if(d)
				{
					SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0); bAutoActiveKill=FALSE;
				}
			}
		}
		if(bSystemSetKill)
		{
			CWnd* pWnd=NULL;
			pWnd= CWnd::FindWindow(NULL,"시스템 설정 변경");
			if(pWnd)
			{
				CButton* pBut =(CButton*) CWnd::FindWindowEx(pWnd->m_hWnd,NULL,"Button","아니오(&N)");
				pBut->SendMessage(BM_CLICK,0,0); bSystemSetKill=FALSE;
			}
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|UT169 메모리 포맷  함수
//|
//---------------------------------------------------------------
void CUDLLControl::Memory_Format(DWORD bootflag,DWORD partop, DWORD Quick,DWORD totalszie,DWORD publicsize, DWORD securitysize,LPCSTR pass) 
{

	if(bMemoryFormat==FALSE)
	{	
		FillMemory (&m_param, sizeof(Format_Param), 0);
		switch(bootflag)
		{ 
		case NON_BOOT:
			m_param.Boot_Flag = 0;
			break;
		case ZIP_BOOT:
			m_param.Boot_Flag = ZIP_BOOT;
			break;
		case HDD_BOOT:
			m_param.Boot_Flag = HDD_BOOT;
			break;
		}
		//Part_Flag
		switch(partop)
		{
		case NON_PARTITION:
			m_param.Part_Flag = 0;
			m_param.LUN0_Size = totalszie;
			break;
		case DUAL_PARTITION:
			m_param.Part_Flag = DUAL_PARTITION|ENABLE_SECURITY;
			m_param.LUN0_Size = publicsize+securitysize;
			m_param.Security_Size = securitysize;
			break;
		case ENABLE_AUTORUN:
			m_param.Part_Flag = DUAL_PARTITION | ENABLE_AUTORUN|ENABLE_SECURITY;
			m_param.LUN0_Size = publicsize+securitysize;
			m_param.Security_Size = securitysize;
			break;
		}
		//Format_Flag
		if(Quick==QUICK_FORMAT)
			m_param.Fmt_Flag = QUICK_FORMAT;
		else
			m_param.Fmt_Flag = COMP_FORMAT;
		//m_device.m_param.Part_Flag = DUAL_PARTITION | ENABLE_SECURITY;

		//Password
		strcpy(m_param.password, pass);	
		sprintf(m_param.Hint,"hint:%s", DEAAULT_MEMORYPASSWORDHINT);

		ShowProgress();

		m_thread_param.handle = m_devptr;
		m_thread_param.pwrapper = (void *)m_wrapper;
		m_thread_param.pparam = (void *)&m_param;

		::AfxBeginThread(CUDLLControl::ThreadFunc,
			&m_thread_param,
			THREAD_PRIORITY_NORMAL,
			0,
			0,
			NULL);
		dwFormatTime=GetTickCount();
		bMemoryFormat=TRUE;
	}

}
//--------------------------------------------------------------
//|
//|메모리 포맷 스래드 함수
//|
//---------------------------------------------------------------
UINT CUDLLControl::ThreadFunc(LPVOID ThreadArg)
{
	Thread_Param *th_param = (Thread_Param *)ThreadArg;
	Format_Param *p = (Format_Param *)th_param->pparam;
	CDLLWrapper *pwrapper = (CDLLWrapper *)th_param->pwrapper;
	pwrapper->UDLL_Format(th_param->handle, p);
	return 0;
}
//--------------------------------------------------------------
//|
//|스텝 함수
//|
//---------------------------------------------------------------
void CUDLLControl::stepLoop(BYTE et)
{
	Fomat_Progress();
	if(winkilltime)
	{
		KillMemoryWindow();
		winkilltime-=et;
		if(winkilltime<0)
		{
			winkilltime=0;
		}
	}
}
//--------------------------------------------------------------
//|
//|포맷 할때 프로그래스바 생성 함수
//|
//---------------------------------------------------------------
void CUDLLControl::ShowProgress()
{
	if(pProgress)
	{
		pProgress->RunProgress(100);
		pProgress->ShowWindow(SW_SHOW);
	}
}
//--------------------------------------------------------------
//|
//|프로그래스바 스텝함수에서 호출하는 함수
//|
//---------------------------------------------------------------
void CUDLLControl::Fomat_Progress()
{
	if(bMemoryFormat)
	{
		DWORD progress = m_wrapper->UDLL_GetFormatProgress(m_devptr);
		pProgress->StepProgress(progress);
		if (progress >= 100)
		{
			if(pProgress)
				pProgress->ShowWindow(SW_HIDE);
			bMemoryFormat=FALSE;
			DlgClose();
			m_wrapper->UDLL_FlushFileBuffer(m_devptr);
			DWORD status = m_wrapper->UDLL_GetLastError(m_devptr);
			if(status==FMT_DEV_LOGIN)
			{
				_SFILE::logfile("14005");
				MessageBox(CStaticGDI::pMainWnd->m_hWnd,"Device  is  Login  can't  Format!","메모리보안",MB_OK);
			}
			else
			{
				MessageBox(CStaticGDI::pMainWnd->m_hWnd,Memory_Securityset()?"보안설정완료!":"보안해제완료!","메모리보안",MB_OK);
				if (m_wrapper->UDLL_DeviceExist(m_devptr) )
				{
					AutoPassworld(TRUE);
				}
			}
		}
	}
}
void CUDLLControl::DlgClose()
{
}
//--------------------------------------------------------------
//|
//|섹터 크기를 가지고 오는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::GetSectorNum(int flag, DWORD& size) 
{
	size=0;
	DWORD sector_num;
	switch(flag)
	{
	case SECTOR_TOTAL:
		{
			if(m_wrapper->UDLL_GetTotalSectorNum(m_devptr, &sector_num))
			{
				size= sector_num/(2*ONEKBYTE_BUF);
			}
		}
		break;
	case SECTOR_PUBLIC:
		{
			if(m_wrapper->UDLL_GetPublicSectorNum(m_devptr, &sector_num))
			{
				size= sector_num/(2*ONEKBYTE_BUF);
			}
		}
		break;
	case SECTOR_SECURITY:
		{
			if(m_wrapper->UDLL_GetSecureSectorNum(m_devptr, &sector_num))
			{
				size= sector_num/(2*ONEKBYTE_BUF);
			}
		}
		break;
	}
	if(size!=0)
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|단순히 Public 영역과 Security 영역를 바꾸어 포맷하는 함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ChangeSecuritySector(HWND hwnd, BOOL bSet)
{
	if(TotalMemory!=0)
	{
		DWORD se,pu,to; 
		if(bSet)
		{
			if(SecurityMemory<PublicMemory)
			{
				_SFILE::logfile("14006");
				MessageBox(hwnd, "보안메모리 해제 상태입니다","보안메모리",MB_OK);
				return TRUE;
			}
			to = SecurityMemory+PublicMemory;se=1; pu = to-1;
		}
		else
		{
			if(PublicMemory<SecurityMemory)
			{
				_SFILE::logfile("14007");
				MessageBox(hwnd, "보안메모리 설정 상태입니다","보안메모리",MB_OK);
				return TRUE;
			}
			to = SecurityMemory+PublicMemory; se=to-1; pu = 1;
		}
		if(MessageBox(hwnd, "포멧을 할 경우 데이타가 모두 손실 됩니다 그래도 하시겠습니까?","보안메모리",MB_OKCANCEL)==IDOK)
		{
			_SFILE::logfile("14008");
			MemoryLogOut();
			SecurityMemory = se; PublicMemory=pu;
			Memory_Format(NON_BOOT,ENABLE_AUTORUN,QUICK_FORMAT,TotalMemory,PublicMemory,SecurityMemory,DEAAULT_MEMORYPASSWORD);
			return TRUE;

		}
		else
			return FALSE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|각섹터영역의 크기를 구한다
//|
//---------------------------------------------------------------
BOOL CUDLLControl::AllSectorRescue(void)
{
	if(GetSectorNum(SECTOR_TOTAL, TotalMemory))
	{
		if(GetSectorNum(SECTOR_SECURITY, SecurityMemory))
		{
			if(GetSectorNum(SECTOR_PUBLIC, PublicMemory))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|보안설정 메모리 상태인가를 판단
//|
//---------------------------------------------------------------
BOOL CUDLLControl::Memory_Securityset(void)
{
	return SecurityMemory>PublicMemory;
}
//--------------------------------------------------------------
//|
//|메모리 초기화함수
//|
//---------------------------------------------------------------
BOOL CUDLLControl::initMemoryDevice()
{
	if(m_wrapper->UDLL_DeviceExist(m_devptr))
	{
		if(CountDevice())
			return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리 타입인가?
//|
//---------------------------------------------------------------
BOOL CUDLLControl::IsMemory()
{
	if(_DEVCE::FindExistingDevice("USB\\Vid_1307&Pid_0169",USB_GUIDSTRING))
	{
		return TRUE;
	}
	if(_DEVCE::FindExistingDevice("USB\\Vid_1307&Pid_0165",USB_GUIDSTRING))
	{
		return TRUE;
	}
	return FALSE;
}

//--------------------------------------------------------------
//|
//|CDROM HIDE 0:show, 1:hide
//|
//---------------------------------------------------------------
BOOL CUDLLControl::CdromShowHide(int flag)
{
	return m_wrapper->UDLL_HideCDROM(m_devptr, flag);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CUDLLControl::ReciveWebCashData(CString redata, LPTSTR senddata)
{
	_SFILE::logfile("장치인식:데이타%s",redata);
	char ia = redata.GetAt(0);
	CString temp = redata.Mid(1,redata.GetLength()-1);
	if(temp.Compare("SPORT")==0)
	{
		if(SportDEable(ia))
		{
			_tcscpy(senddata,"TRUE");
			return TRUE;
		}
	}
	_tcscpy(senddata,"FALSE");
	return FALSE;
}
//--------------------------------------------------------------
//|
//|WebCash
//|
//---------------------------------------------------------------
BOOL CUDLLControl::SportDEable(char a)
{
	switch(a)
	{
	case '0':
		if(SPortDisable())
		{
			return TRUE;
		}
		break;
	case '1':
		if(SPortEnable())
		{
			return TRUE;
		}
		break;
	}
	return FALSE;
}

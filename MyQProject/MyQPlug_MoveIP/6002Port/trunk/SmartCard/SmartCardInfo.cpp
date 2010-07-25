#include "stdAfx.h"
#include "SmartCardControl.h"
#include "../PopupDlg/AutoLoginDlg.h"
#include "SmartCardApdu.h"
#include "SmartCardInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CSmartCardInfo* CSmartCardInfo::cardinfo=NULL;
CString CSmartCardInfo::passworld="";
#define  SMARTCARDLOOPTIME	1500
//생성자
CSmartCardInfo::CSmartCardInfo(void):
mSmartCard(NULL),
SmartCardLogin(LOGIN_INVALID),
cooperdll(""),
ConnectImagedll(""),
dwLoopTime(SCARD_LOOPTIME),
bWdigetKill(FALSE)
{
	SCardList.clear();
}
//소멸자
CSmartCardInfo::~CSmartCardInfo(void)
{
	if(mSmartCard)
	{
		delete mSmartCard; mSmartCard=NULL;
	}
}

BOOL CSmartCardInfo::init()
{
	cardinfo=this;
	if(mSmartCard==NULL)
	{
		mSmartCard=new CSmartCardControl;
		mSmartCard->SCardinit();
	}
	return TRUE;
}
void CSmartCardInfo::stepLoop(BYTE et)
{
	if(mSmartCard)
	{
		if(CBIniFile::ini->ini_WidgetActiveWindow()==TRUE)
		{
			dwLoopTime-=et;
			if(dwLoopTime<0)
				dwLoopTime=0;
		}
		else
		{
			dwLoopTime=0;
		}
		if(dwLoopTime==0&&bWdigetKill==FALSE)
		{
			if(mSmartCard->GetSCardList())
			{
				AQCardinvalidinfo();
			}
			if(_AQDEFO::SCardConnectGrasp())
			{
				DeviceConnect();
			}
			dwLoopTime=SCARD_LOOPTIME;
		}
	}
}
void CSmartCardInfo::DeviceConnect()
{
	if(mSmartCard)
	{
		//카드 접속 체크
		SMARCARDCHECK check = mSmartCard->ScardConnect();
		if(check==SCARD_AQ20A)
		{
			if(AQCardLoadInfo())
			{
				int code = atoi((LPSTR)(LPCSTR)cooper);
				//장치가 장착될 때 카드 읽고 난후에 검사해야한다
				//장착된 디바이스가 Widget 코드일경우 Plug 보안설정상태에서는 eNon리턴한다
				if(CBIniFile::ini->Resist_PlugSecurityActive(code)==FALSE)
				{
					if(code>WIDGETPLUGPATITION)
					{
						if(cdromPluscooperversionnot())
						{
							bWdigetKill=TRUE;
						}
						else
						{
							cooperdll=cooper+AnyQDllName;
							AfxGetApp()->PostThreadMessage(WM_USER_DEVICECALL,0,0);
						}
					}
				}
			}
			else
			{
				MessageBox(NULL,"Applet이 없다", "스마트카드정보",MB_OK);
			}
		}
		mSmartCard->ReleaseCardHandle();
		if(bWdigetKill)
		{
			mSmartCard->ReleaseinitHandle();
			AfxGetApp()->PostThreadMessage(WM_USER_CLOSE,0,0);
		}
	}
}
BOOL CSmartCardInfo::IsConnectDllFile()
{
	return cooperdll.GetLength();
}

CString CSmartCardInfo::GetFindDll()
{
	return cooperdll;
}
BOOL CSmartCardInfo::AQCardLoadInfo()
{
	CString te;
	if(mSmartCard->CommandT0(_SCAPDU::Mang_Roots,te))
	{
		if(mSmartCard->CommandT0(_SCAPDU::Mang_Chipnums,Chipnum))
		{
			Chipnum = Chipnum.Mid(0,16);
			if(mSmartCard->CommandT0(_SCAPDU::Mang_AppVersions,AppVersion))
			{
				AppVersion = AppVersion.Left(4);
			}
			if(mSmartCard->CommandT0(_SCAPDU::Mang_Info,SCardInfo))
			{
				kind = SCardInfo.Mid(18,4);
				if(kind.Compare("0003")==0)
					CStaticGDI::bMemoryType=TRUE;
				cooper = Chipnum.Mid(2,4);
				year = SCardInfo.Mid(10,8);
				if(cooper.Compare("2006")==0)
					cooper="5001";
				truecooper=cooper;
				_SFILE::logfile("12022_%s_%s",truecooper,cooper);
				return TRUE;
			}

		}
	}
	cooperdll="";
	ConnectImagedll="";
	Chipnum="";
	AppVersion="";
	SCardInfo="";
	kind="";
	cooper="";
	year="";
	CBIniFile::ini->WriteProfileString("AECTIVEWINDOW","COOPER","");
	CStaticGDI::bMemoryType=FALSE;
	truecooper="";
	SmartCardLogin=LOGIN_INVALID;
	_AQDEFO::SCardConnectFail();
	return FALSE;
}
BOOL CSmartCardInfo::AQCardinvalidinfo()
{
	if(mSmartCard)
	{
		cooperdll="";
		ConnectImagedll="";
		Chipnum="";
		AppVersion="";
		SCardInfo="";
		kind="";
		cooper="";
		year="";
		CBIniFile::ini->WriteProfileString("AECTIVEWINDOW","COOPER","");
		CStaticGDI::bMemoryType=FALSE;
		truecooper="";
		SmartCardLogin=LOGIN_INVALID;
		_AQDEFO::SCardConnectFail();
		AfxGetApp()->PostThreadMessage(WM_USER_DEVICECDELETE,0,0);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|CDROM이고 설치되지 않은 제휴 사 일 경우
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::cdromPluscooperversionnot()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR p[MAX_PATH];
	wsprintf(p,"%s\\%s%s","AnyMyQWidget",cooper,"MyQDll.dll");
	if((kind=="0003")&&(_SFILE::FindProgramFile(p)==FALSE))
		return TRUE;
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardMangLogin(CString pass)
{
	CString  recvdata = "";
	CString roots=_SCAPDU::Mang_Roots;
	if(mSmartCard->CommandT0(roots, recvdata))
	{
		CString confirms=_SCAPDU::Mang_Confirms + pass;
		if(mSmartCard->CommandT0(confirms , recvdata))
		{
			return TRUE;
		}
		else
		{
			_SFILE::logfile("12040_%s",confirms);
		}
	}
	else
	{
		_SFILE::logfile("12039_%s",roots);
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardCertiKModify(CString pass,CString modipass)
{

	CString  recvdata = "";
	CString roots=_SCAPDU::CertiK_Roots;
	if(mSmartCard->CommandT0(roots, recvdata))
	{
		CString confirms=_SCAPDU::CertiK_Confirms + pass;
		if(mSmartCard->CommandT0(confirms, recvdata))
		{
			CString save=_SCAPDU::CertiK_Saves + modipass;
			if(mSmartCard->CommandT0(save, recvdata))
			{
				return TRUE;
			}
			else
			{
				_SFILE::logfile("12047_%s",save);
			}
		}
		else
		{
			_SFILE::logfile("12046_%s",confirms);
		}
	}
	else
	{
		_SFILE::logfile("12045_%s",roots);
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardCertiSModify(CString pass,CString modipass)
{
	CString  recvdata = "";
	CString roots=_SCAPDU::CertiS_Roots;
	if(mSmartCard->CommandT0(roots, recvdata))
	{
		CString confirms=_SCAPDU::CertiS_Confirms + pass;
		if(mSmartCard->CommandT0(confirms, recvdata))
		{
			CString save=_SCAPDU::CertiS_Saves + modipass;
			if(mSmartCard->CommandT0(save, recvdata))
			{
				return TRUE;
			}
			else
			{
				_SFILE::logfile("12044_%s",save);
			}
		}
		else
		{
			_SFILE::logfile("12043_%s",confirms);
		}
	}
	else
	{
		_SFILE::logfile("12042_%s",roots);
	}
	return FALSE;
}

BOOL CSmartCardInfo::SmartCardMangModify(CString pass,CString modipass)
{

	CString  recvdata = "";
	CString roots=_SCAPDU::Mang_Roots;
	if(mSmartCard->CommandT0(roots, recvdata))
	{
		CString confirms=_SCAPDU::Mang_Confirms + pass;
		if(mSmartCard->CommandT0(confirms , recvdata))
		{
			CString save=_SCAPDU::Mang_Saves + modipass;
			if(mSmartCard->CommandT0(save, recvdata))
			{
				return TRUE;
			}
			else
			{
				_SFILE::logfile("12041_%s",save);
			}
		}
		else
		{
			_SFILE::logfile("12040_%s",confirms);
		}
	}
	else
	{
		_SFILE::logfile("12039_%s",roots);
	}
	return FALSE;
}

bool CSmartCardInfo::checkPwdUse(HWND hwnd, CString oldpass, CString newpass, CString repass)
{
	if(oldpass.GetLength()!=8||newpass.GetLength()!=8)
	{
		MessageBox(hwnd,"패스워드는 8자입니다", "changepass", MB_OK); return false;
	}
	if(newpass!=repass)
	{
		MessageBox(hwnd,"새로운비밀번호를 확인하십시요", "changepass", MB_OK); return false;
	}
	if(specialletters(hwnd, newpass)==false)
	{
		return false; 
	}
	return true;
}
bool CSmartCardInfo::checkPwdUse_num(HWND hwnd, CString oldpass, CString newpass, CString repass)
{
	if(oldpass.GetLength()!=8||newpass.GetLength()!=8)
	{
		MessageBox(hwnd,"패스워드는 8자입니다", "changepass", MB_OK); return false;
	}
	if(newpass!=repass)
	{
		MessageBox(hwnd,"새로운비밀번호를 확인하십시요", "changepass", MB_OK); return false;
	}
	if(specialletters_num(hwnd, newpass)==false)
	{
		return false; 
	}
	return true;
}
bool CSmartCardInfo::specialletters_num(HWND hwnd, CString tex)
{
	int len=tex.GetLength();
	char* recv=new char[len+1];
	memset(recv,0,len+1);
	CStaticSmartCard::ChangStringtoChar(tex,recv);
	if(recv[0]==48)
	{
		MessageBox(hwnd,"첫글자는 0으로 시작 할 수 없습니다", "changepass", MB_OK);
		return false;
	}
	for(int i = 0; i < len; i++ )
	{
		if(recv[i] > 57 || recv[i] < 48)
		{
			MessageBox(hwnd,"숫자만 가능합니다", "changepass", MB_OK);
			return false;
		}
	}
	return true;
}
bool CSmartCardInfo::specialletters(HWND hwnd, CString tex)
{
	int len=tex.GetLength();
	char* recv=new char[len+1];
	memset(recv,0,len+1);
	CStaticSmartCard::ChangStringtoChar(tex,recv);
	if(recv[0]==48)
	{
		MessageBox(hwnd,"첫글자는 0으로 시작 할 수 없습니다", "changepass", MB_OK);
		return false;
	}
	for(int i = 0; i < len; i++ )
	{
		if(recv[i] > 57 || recv[i] < 48)
		{
			if(recv[i] < 65 || recv[i] > 90)
			{
				if(recv[i] < 97 || recv[i] > 122)
				{
					MessageBox(hwnd,"특수문자는 사용하실수 없습니다.", "changepass", MB_OK);
					return false;
				}
			}
		}
	}
	return true;
}
BOOL CSmartCardInfo::SmartCardPassChange(HWND hwnd, CString pass,CString modipass)
{
	if(mSmartCard)
	{
		if(mSmartCard->ScardConnect()==SCARD_AQ20A)
		{
			CString  repass = "", remodipass = "";
			CStaticSmartCard::Changcharbyhex(pass,repass);
			CStaticSmartCard::Changcharbyhex(modipass,remodipass);
			if(SmartCardMangModify(repass,remodipass))
			{
				if(SmartCardCertiKModify(repass, remodipass))
				{
					if(SmartCardCertiSModify(repass, remodipass))
					{
						AfxGetApp()->WriteProfileString("Widget","Modify", remodipass);
						AfxGetApp()->WriteProfileString("Widget","Original", repass);
						return TRUE;
					}
					else
					{
						SmartCardCertiKModify(remodipass, repass);
						SmartCardMangModify(remodipass,repass);
						_SFILE::logfile("12025_%s_%s",remodipass, repass);
					}
				}
				else
				{
					SmartCardMangModify(remodipass,repass);
					_SFILE::logfile("12024_%s_%s",remodipass, repass);
				}
			}
			else
			{
				_SFILE::logfile("12023_%s_%s",remodipass, repass);
			}
		}
		mSmartCard->ReleaseCardHandle();
	}
	MessageBox(hwnd,"비밀번호 저장 실패", "login", MB_OK);
	return FALSE;
}
LOGINCHECK CSmartCardInfo::Login(HWND hwnd, CString pass)
{
	LOGINCHECK re=LOGIN_INVALID;
	if(pass.GetLength()!=8)
	{
		MessageBox(hwnd,"비밀번호 8자리를 확인 하세요", "Login", MB_ICONQUESTION);
		return re;
	}
	if(mSmartCard)
	{
		CString  bytetohex = "";
		if(SmartCardLogin!=LOGIN_OK)
		{
			if(mSmartCard->ScardConnect()==SCARD_AQ20A)
			{
				CStaticSmartCard::Changcharbyhex(CStaticSmartCard::Pass_NULL,bytetohex);
				if(SmartCardMangLogin(bytetohex))
				{
					_SFILE::logfile("12028");
					MessageBox(hwnd,"비밀번호를 등록 하세요", "Login", MB_ICONQUESTION);
					re = LOGIN_NOPASS;
				}
				CStaticSmartCard::Changcharbyhex(pass,bytetohex);
				if(SmartCardMangLogin(bytetohex))
				{
					SmartCardLogin=LOGIN_OK;
					passworld=pass;
					AutoLoginCheck();
					re = LOGIN_OK;
				}
				else
					MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
			}
			mSmartCard->ReleaseCardHandle();
		}
		else
			re = LOGIN_VALID;
	}
	return re;
}
BOOL CSmartCardInfo::SCLoginCheck()
{
	if(SmartCardLogin==LOGIN_OK)
		return TRUE;
	return FALSE;
}
BOOL CSmartCardInfo::SecurityChipNumSave()
{
	if(Chipnum==CBIniFile::ini->Ini_Getchipserial())
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CSmartCardInfo::SecurityLogin(HWND hwnd, CString pass)
{
	BOOL b=FALSE;
	if(mSmartCard)
	{
		if(mSmartCard->ScardConnect()==SCARD_AQ20A)
		{
			CString  bytetohex = "";
			CStaticSmartCard::Changcharbyhex(pass,bytetohex);
			if(SmartCardMangLogin(bytetohex))
			{
				b = TRUE;
			}
			else
				MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|자동로그인 체크 한다
//|
//---------------------------------------------------------------
void CSmartCardInfo::AutoLoginCheck()
{
	////////////////////////////// Auto Login Check ///////////////////////////////
	if(CAutoLoginDlg::autolog->bAutoLogin == FALSE)
	{
		if(mSmartCard)
		{
			int i = 0;
			CString rst, id = "", pass = "";
			if(mSmartCard->CommandT0(_SCAPDU::Mang_AutoLoginGet,rst))
			{
				if(rst.Mid(4, 4) != "0000")
				{


					for(i = 4 ; i < rst.GetLength() ;)
					{
						CString str = "";
						char* stop;
						char cha[2];

						str = rst.GetAt(i);
						str += rst.GetAt(i+1);

						if(str == "99")
						{
							i += 2;
							break;
						}

						str = "0x" + str;

						BYTE ch = (unsigned char)strtol(str, &stop, 16);
						sprintf(cha, "%c", ch);

						id += cha;
						i += 2;
					}
					CAutoLoginDlg::autolog->uId = id;
					for(; i < rst.GetLength() ; )
					{
						CString str = "";
						char* stop;
						char cha[2];

						str = rst.GetAt(i);
						str += rst.GetAt(i+1);

						if(str == "99")
							break;

						str = "0x" + str;

						BYTE ch = (unsigned char)strtol(str, &stop, 16);
						sprintf(cha, "%c", ch);

						pass += cha;
						i += 2;
					}
					CAutoLoginDlg::autolog->uPass = pass;
					CAutoLoginDlg::autolog->bAutoLogin = TRUE;  //Auto Login 설정
				}
			}
		}
	}
}
//--------------------------------------------------------------
//|
//|자동로그인 id pass 저장한다
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::AutoLoginSave()
{
	BOOL b=FALSE;
	if(mSmartCard)
	{
		if(mSmartCard->ScardConnect()==SCARD_AQ20A)
		{
			if(passworld!="")
			{
				CString  bytetohex = "";
				CStaticSmartCard::Changcharbyhex(passworld,bytetohex);
				if(SmartCardMangLogin(bytetohex))
				{
					CString edittext, id = "", pass = "", sendstring = "";

					CStaticSmartCard::Changcharbyhex(CAutoLoginDlg::autolog->uId,id);
					CStaticSmartCard::Changcharbyhex(CAutoLoginDlg::autolog->uPass,pass);
					sendstring = _SCAPDU::Mang_AutoLoginSave + id + "99" + pass + "99";

					int j = 114 - sendstring.GetLength();
					j /= 2;

					for(int i = 0; i < j ; i++)
						sendstring += "30";
					CString  recvdata = "";
					if(mSmartCard->CommandT0(sendstring, recvdata))
					{
						CAutoLoginDlg::autolog->bAutoLogin = TRUE;
						b = TRUE;
					}
				}
			}
		}
		mSmartCard->ReleaseCardHandle();
	}
	return b;
}
//--------------------------------------------------------------
//|
//|자동로그인 id pass  해제한다
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::AutoLoginDelete()
{
	BOOL b=FALSE;
	if(mSmartCard)
	{
		if(mSmartCard->ScardConnect()==SCARD_AQ20A)
		{
			if(passworld!="")
			{
				CString  bytetohex = "";
				CStaticSmartCard::Changcharbyhex(passworld,bytetohex);
				if(SmartCardMangLogin(bytetohex))
				{
					CString sendstring = _SCAPDU::Mang_AutoLoginSave+"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
					CString  recvdata = "";
					if(mSmartCard->CommandT0(sendstring, recvdata))
					{
						CAutoLoginDlg::autolog->bAutoLogin = FALSE;
						b=TRUE;
					}
				}
			}
		}
		mSmartCard->ReleaseCardHandle();
	}
	return b;
}
BOOL CSmartCardInfo::SCardPassSettingCheck()
{
	BOOL b=FALSE;
	if(mSmartCard)
	{
		if(mSmartCard->ScardConnect()==SCARD_AQ20A)
		{
			CString  bytetohex = "";
			CStaticSmartCard::Changcharbyhex(CStaticSmartCard::Pass_NULL,bytetohex);
			if(CSmartCardInfo::cardinfo->SmartCardMangLogin(bytetohex))
			{
				b = TRUE;
			}
		}
		mSmartCard->ReleaseCardHandle();
	}
	return b;
}

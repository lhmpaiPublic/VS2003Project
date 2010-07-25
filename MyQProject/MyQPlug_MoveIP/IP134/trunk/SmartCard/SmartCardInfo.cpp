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
//생성자
CSmartCardInfo::CSmartCardInfo(void):
mSmartCard(NULL),
SmartCardLogin(0),
bSCardConnect(FALSE),
cooperdll("")
{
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
	}
	return TRUE;
}
void CSmartCardInfo::stepLoop(BYTE et)
{
}
//초기화함수
EAPPLICATION CSmartCardInfo::initSmartCard()
{
	if(bSCardConnect==FALSE)
	{
		if(mSmartCard)
		{
			if(mSmartCard->SCardOpen())
			{
				if(mSmartCard->Connect())
				{
					if(AQCardLoadInfo())
					{
						int code = atoi((LPSTR)(LPCSTR)cooper);
						//장치가 장착될 때 카드 읽고 난후에 검사해야한다
						//장착된 디바이스가 Widget 코드일경우 Plug 보안설정상태에서는 eNon리턴한다
						if(CBIniFile::ini->Resist_PlugSecurityActive(code))
						{
							return eNon;
						}
						if(code>WIDGETPLUGPATITION)
						{
							cooperdll=cooper+AnyQDllName;
							return eWidget;
						}
						else
						{
							return ePlug;
						}
					}
					else
					{
					_SFILE::logfile("12021");
					}
				}
				else
				{
					_SFILE::logfile("12020");
				}
			}
			else
			{
				_SFILE::logfile("12019");
			}
		}
	}
	_SFILE::logfile("12018");
	return eNon;
}
BOOL CSmartCardInfo::GetFindDll()
{
	CString dll=MYQ_ROOT+cooperdll;
	if(_SFILE::FindFileAndFolder(dll))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CSmartCardInfo::AQCardLoadInfo(BOOL bdiscon)
{
	cooperdll="";
	bSCardConnect=FALSE;
	Chipnum="";
	AppVersion="";
	SCardInfo="";
	kind="";
	cooper="";
	year="";
	if(mSmartCard)
	{
		mSmartCard->AQ20AStatus();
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
				else
				{
					_SFILE::logfile("12034");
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
					if(!bdiscon)
					{
						if(truecooper.Compare(cooper)!=0)
						{
							CBIniFile::ini->WriteProfileString("AECTIVEWINDOW","COOPER","");
							bSCardConnect=FALSE; truecooper="";	SmartCardLogin=0;	return FALSE;
						}
					}
					truecooper=cooper;	bSCardConnect=TRUE;	
					_SFILE::logfile("12022_%s_%s",truecooper,cooper);
					return TRUE;
				}
				else
				{
					_SFILE::logfile("12035");
				}
			}
			else
			{
				_SFILE::logfile("12033");
			}
		}
		else
		{
			_SFILE::logfile("12032");
		}
	}
	CBIniFile::ini->WriteProfileString("AECTIVEWINDOW","COOPER","");
	CStaticGDI::bMemoryType=FALSE;
	SmartCardLogin=0;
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
	MessageBox(hwnd,"비밀번호 저장 실패", "login", MB_OK);
	return FALSE;
}
int CSmartCardInfo::Login(HWND hwnd, CString pass)
{
	if(pass.GetLength()!=8)
	{
		MessageBox(hwnd,"비밀번호 8자리를 확인 하세요", "Login", MB_ICONQUESTION);
		return 0;
	}
	if(mSmartCard)
	{
		CString  bytetohex = "";
		if(SmartCardLogin==0)
		{
			CStaticSmartCard::Changcharbyhex(CStaticSmartCard::Pass_NULL,bytetohex);
			if(SmartCardMangLogin(bytetohex))
			{
				_SFILE::logfile("12028");
				MessageBox(hwnd,"비밀번호를 등록 하세요", "Login", MB_ICONQUESTION);
				return -1;
			}
		}
		CStaticSmartCard::Changcharbyhex(pass,bytetohex);
		if(SmartCardMangLogin(bytetohex))
		{
			SmartCardLogin=1;
			passworld=pass;
			AutoLoginCheck();
			return 1;
		}
	}
	_SFILE::logfile("12029");
	MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
	return 0;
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
	if(mSmartCard)
	{
		CString  bytetohex = "";
		CStaticSmartCard::Changcharbyhex(pass,bytetohex);
		if(SmartCardMangLogin(bytetohex))
		{
			return TRUE;
		}
	}
	_SFILE::logfile("12030");
	MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
	return FALSE;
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
	if(passworld!="")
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
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|자동로그인 id pass  해제한다
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::AutoLoginDelete()
{
	CString sendstring = _SCAPDU::Mang_AutoLoginSave+"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
	CString  recvdata = "";
	if(mSmartCard->CommandT0(sendstring, recvdata))
	{
		CAutoLoginDlg::autolog->bAutoLogin = FALSE;
		return TRUE;
	}
	return FALSE;
}

BOOL CSmartCardInfo::reinitSmartCard(BOOL bLogin)
{
	_SFILE::logfile("12048");
	if(mSmartCard)
	{
		if(mSmartCard->SCardOpen())
		{
			if(mSmartCard->AQ20AOnlyConnect())
			{
				if((bLogin==FALSE) && CSmartCardInfo::passworld.GetLength())
				{
					CString  bytetohex = "";
					CStaticSmartCard::Changcharbyhex(passworld,bytetohex);
					_SFILE::logfile("12049");
					if(SmartCardMangLogin(bytetohex))
					{
						return TRUE;
					}
				}
				else
				{
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
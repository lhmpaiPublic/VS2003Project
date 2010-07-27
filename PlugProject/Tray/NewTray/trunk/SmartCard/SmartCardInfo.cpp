#include "stdAfx.h"
#include "SmartCardControl.h"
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
cooperexe("")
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
					_SFILE::logfile("스마트카드 카드 접속");
					if(AQCardLoadInfo())
					{
						_SFILE::logfile("스마트카드정보 읽기");
						int code = atoi((LPSTR)(LPCSTR)cooper);
						if(code>WIDGETPLUGPATITION)
						{
							_SFILE::logfile("위젯%s 코드사...컨넥션",cooper);
							return eWidget;
						}
						else
						{
							cooperexe=cooper+AnyQExeName;
							_SFILE::logfile("위젯%s 코드사...컨넥션",cooper);
							return ePlug;
						}
					}
				}
			}
		}
	}
	return eNon;
}

BOOL CSmartCardInfo::GetFindExe()
{
	CString exe=MYQ_PLUGROOT+cooperexe;
	if(_SFILE::FindFileAndFolder(exe))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CSmartCardInfo::ActiveExe()
{
	CInfFileReg::pinf->Resist_SettingString("Cooper",cooper);
	CString exe=MYQ_PLUGROOT+cooperexe;
	if(_MFILE::ActiveExe(exe))
	{
		_SFILE::logfile("%s실행",cooperexe);
		return TRUE;
	}
	return FALSE;
}
BOOL CSmartCardInfo::AQCardLoadInfo(BOOL bdiscon)
{
	cooperexe="";
	bSCardConnect=FALSE;
	SmartCardLogin=0;
	passworld="";
	Chipnum="";
	AppVersion="";
	SCardInfo="";
	kind="";
	cooper="";
	year="";
	if(mSmartCard)
	{
		CString te;
		if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Roots,te))
		{
			if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Chipnums,Chipnum))
			{
				Chipnum = Chipnum.Mid(0,16);
			}

			if(mSmartCard->CommandT0(CStaticSmartCard::Mang_AppVersions,AppVersion))
			{
				AppVersion = AppVersion.Left(4);
			}

			if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Info,SCardInfo))
			{
				kind = SCardInfo.Mid(18,4);
				cooper = Chipnum.Mid(2,4);
				year = SCardInfo.Mid(10,8);
				if(cooper.Compare("2006")==0)
					cooper="5001";
				if(!bdiscon)
				{
					if(truecooper.Compare(cooper)!=0)
					{
						bSCardConnect=FALSE; truecooper="";	return FALSE;
					}
				}
				truecooper=cooper;	bSCardConnect=TRUE;	
				_SFILE::logfile("%s(진짜)_%s(가짜).",truecooper,cooper);
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardMangLogin(CString pass)
{
	CString  recvdata = "";
	if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Roots, recvdata))
	{
		if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Confirms + pass,recvdata))
		{
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardCertiKModify(CString pass,CString modipass)
{

	CString  recvdata = "";
	if(mSmartCard->CommandT0(CStaticSmartCard::CertiK_Roots, recvdata))
	{
		if(mSmartCard->CommandT0(CStaticSmartCard::CertiK_Confirms + pass, recvdata))
		{
			if(mSmartCard->CommandT0(CStaticSmartCard::CertiK_Saves + modipass, recvdata))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardCertiSModify(CString pass,CString modipass)
{
	CString  recvdata = "";
	if(mSmartCard->CommandT0(CStaticSmartCard::CertiS_Roots, recvdata))
	{
		if(mSmartCard->CommandT0(CStaticSmartCard::CertiS_Confirms + pass, recvdata))
		{
			if(mSmartCard->CommandT0(CStaticSmartCard::CertiS_Saves + modipass, recvdata))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}
BOOL CSmartCardInfo::SmartCardMangModify(CString pass,CString modipass)
{

	CString  recvdata = "";
	if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Roots, recvdata))
	{
		if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Confirms + pass, recvdata))
		{
			if(mSmartCard->CommandT0(CStaticSmartCard::Mang_Saves + modipass, recvdata))
			{
				return TRUE;
			}
		}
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
					return TRUE;
				}
				else
				{
					SmartCardCertiKModify(remodipass, repass);
					SmartCardMangModify(remodipass,repass);
				}
			}
			else
			{
				SmartCardMangModify(remodipass,repass);
			}
		}
	}
	MessageBox(hwnd,"비밀번호가 잘못되었습니다", "login", MB_OK);
	return FALSE;
}
int CSmartCardInfo::Login(HWND hwnd, CString pass)
{
	if(pass.GetLength()!=8&&specialletters_num(hwnd, pass))
	{
		MessageBox(hwnd,"비밀번호 숫자 8자리를 확인 하세요", "Login", MB_ICONQUESTION);
		return 0;
	}
	if(mSmartCard)
	{
		CString  bytetohex = "";
		CStaticSmartCard::Changcharbyhex(CStaticSmartCard::Pass_NULL,bytetohex);
		if(SmartCardMangLogin(bytetohex))
		{
			MessageBox(hwnd,"비밀번호를 등록 하세요", "Login", MB_ICONQUESTION);
			return -1;
		}
		else 
		{
			CStaticSmartCard::Changcharbyhex(pass,bytetohex);
			if(SmartCardMangLogin(bytetohex))
			{
				SmartCardLogin=1;
				passworld=pass;
				AutoLoginCheck();
				return 1;
			}
		}
	}
	MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
	return 0;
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
	MessageBox(hwnd,"비밀번호가 틀렸습니다", "Login", MB_ICONQUESTION);
	return FALSE;
}
//--------------------------------------------------------------
//|
//|오토로그인 체크 한다
//|
//---------------------------------------------------------------
void CSmartCardInfo::AutoLoginCheck()
{
	////////////////////////////// Auto Login Check ///////////////////////////////
/*	if(CAutoLoginDlg::autolog->bAutoLogin == FALSE)
	{
		if(mSmartCard)
		{
			int i = 0;
			CString rst, id = "", pass = "";
			if(mSmartCard->CommandT0(CStaticSmartCard::Mang_AutoLoginGet,rst))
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
	}*/
}
//--------------------------------------------------------------
//|
//|오토로그인 id pass 저장한다
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::AutoLoginSave()
{
/*	if(passworld!="")
	{
		CString edittext, id = "", pass = "", sendstring = "";

		CStaticSmartCard::Changcharbyhex(CAutoLoginDlg::autolog->uId,id);
		CStaticSmartCard::Changcharbyhex(CAutoLoginDlg::autolog->uPass,pass);
		sendstring = CStaticSmartCard::Mang_AutoLoginSave + id + "99" + pass + "99";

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
	}*/
	return FALSE;
}
//--------------------------------------------------------------
//|
//|오토로그인 id pass  해제한다
//|
//---------------------------------------------------------------
BOOL CSmartCardInfo::AutoLoginDelete()
{
/*	CString sendstring = CStaticSmartCard::Mang_AutoLoginSave+"0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
	CString  recvdata = "";
	if(mSmartCard->CommandT0(sendstring, recvdata))
	{
		CAutoLoginDlg::autolog->bAutoLogin = FALSE;
		return TRUE;
	}*/
	return FALSE;
}
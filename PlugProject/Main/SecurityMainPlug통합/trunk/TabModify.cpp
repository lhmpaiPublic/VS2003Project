// TabModify.cpp : implementation file
//

#include "stdafx.h"
#include "seedx.h"
#include "SVMassanger.h"
#include "staticmyfile.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "UDLLControl.h"
#include "TabModify.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabModify dialog


CTabModify::CTabModify(CWnd* pParent /*=NULL*/)
	: CDialog(CTabModify::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabModify)
	m_editNewPass = _T("");
	m_editPass = _T("");
	m_editRePass = _T("");
	//}}AFX_DATA_INIT
}


void CTabModify::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabModify)
	DDX_Text(pDX, IDC_EDIT_NEWPASS, m_editNewPass);
	DDV_MaxChars(pDX, m_editNewPass, 8);
	DDX_Text(pDX, IDC_EDIT_PASSWORD, m_editPass);
	DDV_MaxChars(pDX, m_editPass, 8);
	DDX_Text(pDX, IDC_EDIT_RETRYPASS, m_editRePass);
	DDV_MaxChars(pDX, m_editRePass, 8);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabModify, CDialog)
	//{{AFX_MSG_MAP(CTabModify)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabModify message handlers


void CTabModify::OnCancel() 
{
	// TODO: Add extra cleanup here
	return;	
//	CDialog::OnCancel();
}
bool CTabModify::specialletters(CString tex)
{
	CString temp;
	char *c = tex.GetBuffer(0);
	for(int i = 0; i < tex.GetLength(); i++ )
	{
		temp.Format("%d", c[i]);
		char ch = atoi(temp);

		if(ch > 57 || ch < 48)
		{
			if(ch < 65 || ch > 90)
			{
				if(ch < 97 || ch > 122)
				{
					MessageBox("특수문자는 사용하실수 없습니다.", "MainPlug", MB_OK);
					//SetDlgItemText(IDC_EDIT_NEWPASS, "");
					return FALSE;
				}
			}
		}
	}
	return true;
}
//입력패스워드가 사용에 유효한지를 검사하는 함수
bool CTabModify::checkSCardPWD(CString oldpass, CString newpass, CString repass)
{
	if(oldpass.GetLength()!=8||newpass.GetLength()!=8)
	{
		MessageBox("패스워드는 8자입니다", "MainPlug", MB_OK); return false;
	}
	if(newpass!=repass)
	{
		MessageBox("새로운비밀번호를 확인하십시요", "MainPlug", MB_OK); return false;
	}
	char a = *((char*)newpass.GetBuffer(0));
	if(a=='0')
	{
		MessageBox("첫글짜는 0으로 시작할수없습니다", "MainPlug", MB_OK); return false;
	}
	if(!specialletters(newpass))
	{
		MessageBox("특수문자는 사용하지 못합니다", "MainPlug", MB_OK);SetDlgItemText(IDC_EDIT_NEWPASS, ""); return false; 
	}
	return true;
}
BOOL CTabModify::ChangeAppletPWD(CString oldpass, CString newpass)
{
	CString certipin = CStaticMyFile::Changcharbyhex(oldpass);
	CString sendstring = CStaticMyFile::Changcharbyhex(newpass);

	if(!CSVMassangerDlg::Card->bOpen(1))
		return FALSE;
	BOOL Pass=FALSE;
	if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450")=="9000")
	{
		if(CSVMassangerDlg::Card->Command("0020008108" + certipin)=="9000")
		{
			if(CSVMassangerDlg::Card->Command("90EA008108" + sendstring) == "9000")
			{
				Pass=TRUE;
			}
		}
	}
	if(!Pass)
	{
		return FALSE;
	}
	Sleep(200);
	Pass=FALSE;
	if(CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("00A4040007D4106509900030")))
	{
		if( CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("0020000108" + certipin)))
		{							
			if(CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("9024010108" + sendstring)))
			{
				Pass=TRUE;
			}
		}
	}
	if(!Pass)
	{
		if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450")=="9000")
		{
			if(CSVMassangerDlg::Card->Command("0020008108" + sendstring)=="9000")
			{
				if(CSVMassangerDlg::Card->Command("90EA008108" + certipin) == "9000")
				{
					CStaticMyFile::logfile("메니지 롤백");
				}
			}
		}
		return FALSE;
	}
	//AQ20A이면...
	if(!CSVMassangerDlg::GL->bAnyQ){return TRUE;}
	Sleep(200);
	Pass=FALSE;
	if(CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("00A4040007D4106509900040")))
	{
		if(CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("0020000108" + certipin)))
		{
			if(CStaticMyFile::Normality(CSVMassangerDlg::Card->Command("9024010108" + sendstring)))
			{
				Pass=TRUE;
			}
		}
	}
	if(!Pass)
	{
		if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450")=="9000")
		{
			if(CSVMassangerDlg::Card->Command("0020008108" + sendstring)=="9000")
			{
				if(CSVMassangerDlg::Card->Command("90EA008108" + certipin) == "9000")
				{
					CStaticMyFile::logfile("메니지 롤백");
				}
			}
		}
		if(CSVMassangerDlg::Card->Command("00A4040007D4106509900030")=="9000")
		{
			if( CSVMassangerDlg::Card->Command("0020000108" + sendstring) == "9000")
			{							
				if(CSVMassangerDlg::Card->Command("9024010108" + certipin) == "9000")
				{
					CStaticMyFile::logfile("공인인증서1 롤백");
				}
			}
		}
		return FALSE;
	}
	return TRUE;
	/*CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
	CSVMassangerDlg::Card->Command("0020008108" + certipin);
	if(CSVMassangerDlg::Card->Command("90EA008108" + sendstring) == "9000")
	{
		Sleep(200);
		CSVMassangerDlg::Card->Command("00A4040007D4106509900030");
		if( CSVMassangerDlg::Card->Command("0020000108" + certipin) == "9000")
		{							
			if(CSVMassangerDlg::Card->Command("9024010108" + sendstring) == "9000")
			{
				CSVMassangerDlg::Card->Command("00A4040007D4106509900040");
				CSVMassangerDlg::Card->Command("0020000108" + certipin);
				CSVMassangerDlg::Card->Command("9024010108" + sendstring);
				MessageBox("등록되었습니다", "MainPlug", MB_OK);
				return TRUE;
			}
			else
				MessageBox("공인인증서 비밀번호가 바뀌지 않았습니다.", "MainPlug", MB_OK);
		}
		else
			MessageBox("공인인증서에 접근할 수 없습니다.", "MainPlug", MB_OK);
	}
	else
		MessageBox("비밀번호가 바뀌지 않았습니다.\n다시시도해주세요.", "MainPlug", MB_OK);
	return FALSE;*/
}
BOOL CTabModify::ChangePin() 
{
	// TODO: Add extra validation here
	CString pass, newpass, repass, sendstring, certipin, temp;

	GetDlgItemText(IDC_EDIT_PASSWORD, pass);
	GetDlgItemText(IDC_EDIT_NEWPASS, newpass);
	GetDlgItemText(IDC_EDIT_RETRYPASS, repass);

	if(checkSCardPWD(pass, newpass, repass))
	{
		if(MessageBox("비밀번호를 변경하시겠습니까?", "Main_Modify", MB_OKCANCEL) == IDOK)
		{
			if(!CSVMassangerDlg::GL->bAnyQ)
			{
				if(!BeforePWSCheck(pass))
				{
					MessageBox("패스워드채크 오류", "Main_Modify", MB_OK);
					return FALSE;
				}
				if(!BeforePWSSave(newpass))
				{
					MessageBox("패스워드_빽업 오류", "Main_Modify", MB_OK);
					return FALSE;
				}
			}
			if(CSVMassangerDlg::bSmartM)
			{
				if(!CSVMassangerDlg::UDll->ChangePW(pass,newpass))
				{
					BeforePWSSave(pass);
					MessageBox("메모리 패스워드 세팅오류", "Main_Modify", MB_OK);
					return FALSE;
				}
			}
			if(ChangeAppletPWD(pass, newpass))
			{
				MessageBox("등록되었습니다", "MainPlug", MB_OK);
				return TRUE;
			}
			else
			{
				if(!CSVMassangerDlg::GL->bAnyQ)
					BeforePWSSave(pass);
				if(CSVMassangerDlg::bSmartM)
					CSVMassangerDlg::UDll->ChangePW(newpass,pass);
				MessageBox("패스워드 세팅 오류", "Main_Modify", MB_OK);
			}
		}		
	}
	return FALSE;
}
void CTabModify::OnOK() 
{
	// TODO: Add extra validation here
}
BOOL CTabModify::BeforePWSSave(CString pw)
{
	CString temp, sendstring;
	char *b = pw.GetBuffer(0);
	for(int i = 0; i < pw.GetLength(); i++ )
	{
		temp.Format("%X", b[i]);
		sendstring += temp;
	}
	if(AccessFlag(sendstring))
		return TRUE;
	else
		return FALSE;
}
BOOL CTabModify::BeforePWSCheck(CString pw)
{
	CString temp, sendstring;
	char *b = pw.GetBuffer(0);
	for(int i = 0; i < pw.GetLength(); i++ )
	{
		temp.Format("%X", b[i]);
		sendstring += temp;
	}
	CString te=PWSCheck();
	if(te==sendstring)
		return TRUE;
	else
		return FALSE;
}
BOOL CTabModify::AccessFlag(CString sendpin)
{	
	CString data, data1, Recv, str, cardran;
	CTime time;
	CString year, month, day, date;

	time = CTime::GetCurrentTime();       // 현재 날짜 얻기

	year.Format("%04d", time.GetYear());
	month.Format("%02d", time.GetMonth());
	day.Format("%02d", time.GetDay()); // 현재 일을 문자열에 저장

	date = year + month + day;
	if(!CSVMassangerDlg::Card->bOpen(1))
		return FALSE;
	BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];

	CString te;
	if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450") == "9000")
	{
		BYTE pbcardrand[32];
		BYTE pbData[32];

		data = CSVMassangerDlg::Card->Command("0084000010");
		CStaticMyFile::logfile("핀인증 데이타:%s",data);
		data = data.Left(32);
		cardran = data;

		for( int j = 0 ; j < data.GetLength() / 2 ; j++ )
		{
			pbData[j] = (((BYTE)data.GetAt(j*2)) & 0x0F) << 4;

			if( (BYTE)data.GetAt(j*2) > 0x39 )
			{
				pbData[j] += 0x90;
			}

			pbData[j] |= ((BYTE)data.GetAt(j*2+1)) & 0x0F;

			if( (BYTE)data.GetAt(j*2+1) > 0x39 )
			{
				pbData[j] += 0x09;
			}
		}

		//////////////// 1차 암호 ///////////////////
		SeedEncRoundKey (pdwRoundKey, pbUserKey); //Encryption Key
		SeedEncrypt (pbData, pdwRoundKey);// Encryption

		//////////////// 2차 암호 ///////////////////
		BYTE pbSession[] = {0x6A,0x04,0xAF,0x01,0x24,0xEE,0x35,0x60,0x52,0x92,0x8C,0xBD,0x05,0x2D,0xDC,0xC2};
		BYTE pbSessionrand[] = {0x6A,0x04,0xAF,0x01,0x24,0xEE,0x35,0x60,0x52,0x92,0x8C,0xBD,0x05,0x2D,0xDC,0xC2};

		SeedEncRoundKey (pdwRoundKey, pbData); //Encryption Key
		SeedEncrypt (pbSession, pdwRoundKey);// Encryption

		for( j = 0 ; j < cardran.GetLength() / 2 ; j++ )
		{
			pbcardrand[j] = (((BYTE)cardran.GetAt(j*2)) & 0x0F) << 4;

			if( (BYTE)cardran.GetAt(j*2) > 0x39 )
			{
				pbcardrand[j] += 0x90;
			}

			pbcardrand[j] |= ((BYTE)cardran.GetAt(j*2+1)) & 0x0F;

			if( (BYTE)cardran.GetAt(j*2+1) > 0x39 )
			{
				pbcardrand[j] += 0x09;
			}
		}

		//////////////// 3차 암호 ///////////////////
		SeedEncRoundKey (pdwRoundKey, pbSession); //Encryption Key
		SeedEncrypt (pbcardrand, pdwRoundKey);// Encryption

		data = "";
		data1 = "";

		//////////////// Host RanDom Num ////////////////////////////
		for(int i = 0 ; i < 16 ; i++ )
		{
			str.Format("%02X", pbSessionrand[i]);
			data += str;
		}

		//////////////// cryto //////////////////////////////////////
		for( i = 0 ; i < 4 ; i++ )
		{
			str.Format("%02X", pbcardrand[i]);
			data1 += str;
		}

		//////////////////// Auth ///////////////////////////////////
		if(CSVMassangerDlg::Card->Command("908A008214" + data + data1) == "9000")
		{
			BYTE pbAuth[32];
			data = CSVMassangerDlg::Card->Command("0084000010");
			SeedEncRoundKey (pdwRoundKey, pbSession); //Encryption Key
			SeedEncrypt (pbUserKey, pdwRoundKey);// Encryption	

			for( j = 0 ; j < data.GetLength() / 2 ; j++ )
			{
				pbAuth[j] = (((BYTE)data.GetAt(j*2)) & 0x0F) << 4;

				if( (BYTE)data.GetAt(j*2) > 0x39 )
				{
					pbAuth[j] += 0x90;
				}

				pbAuth[j] |= ((BYTE)data.GetAt(j*2+1)) & 0x0F;

				if( (BYTE)data.GetAt(j*2+1) > 0x39 )
				{
					pbAuth[j] += 0x09;
				}
			}

			SeedEncRoundKey (pdwRoundKey, pbUserKey); //Encryption Key
			SeedEncrypt (pbAuth, pdwRoundKey);// Encryption

			data1 = "";
			for( i = 0 ; i < 4 ; i++ )
			{
				str.Format("%02X", pbAuth[i]);
				data1 += str;
			}
			CStaticMyFile::logfile("3차Seed암호화 핀인증 데이타:%s",data1);
			CString pindata = CSVMassangerDlg::Card->Command("0082008104" +  data1);	
			CStaticMyFile::logfile("3차Seed암호화 핀인증 데이타응답값:%s",pindata);

			date = CSVMassangerDlg::Card->Command("00B2012434");
			CStaticMyFile::logfile("받은날짜데이타:%s",date);
			CStaticMyFile::logfile("받은날짜축출:%s",date.Mid(4,8));
			/////////////////////// 개인화 날짜 ///////////////////////
			CString re = CSVMassangerDlg::Card->Command("00DC0124347032" + date.Mid(4,8) + "0000000000000000000000000000000000000000000000000000000000000000000000000000" + sendpin);
			CStaticMyFile::logfile("저장응답:%s",re);
			if(re == "9000")
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}
CString CTabModify::PWSCheck()
{
	CString data, data1, Recv, str, cardran, date;
	if(!CSVMassangerDlg::Card->bOpen(1))
		return"";

	BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];


	if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450") == "9000")
	{
		BYTE pbcardrand[32];
		BYTE pbData[32];

		data = CSVMassangerDlg::Card->Command("0084000010");
		CStaticMyFile::logfile("핀인증 데이타:%s",data);
		data = data.Left(32);

		cardran = data;

		for( int j = 0 ; j < data.GetLength() / 2 ; j++ )
		{
			pbData[j] = (((BYTE)data.GetAt(j*2)) & 0x0F) << 4;

			if( (BYTE)data.GetAt(j*2) > 0x39 )
			{
				pbData[j] += 0x90;
			}

			pbData[j] |= ((BYTE)data.GetAt(j*2+1)) & 0x0F;

			if( (BYTE)data.GetAt(j*2+1) > 0x39 )
			{
				pbData[j] += 0x09;
			}
		}

		//////////////// 1차 암호 ///////////////////
		SeedEncRoundKey (pdwRoundKey, pbUserKey); //Encryption Key
		SeedEncrypt (pbData, pdwRoundKey);// Encryption

		//////////////// 2차 암호 ///////////////////
		BYTE pbSession[] = {0x6A,0x04,0xAF,0x01,0x24,0xEE,0x35,0x60,0x52,0x92,0x8C,0xBD,0x05,0x2D,0xDC,0xC2};
		BYTE pbSessionrand[] = {0x6A,0x04,0xAF,0x01,0x24,0xEE,0x35,0x60,0x52,0x92,0x8C,0xBD,0x05,0x2D,0xDC,0xC2};

		SeedEncRoundKey (pdwRoundKey, pbData); //Encryption Key
		SeedEncrypt (pbSession, pdwRoundKey);// Encryption

		for( j = 0 ; j < cardran.GetLength() / 2 ; j++ )
		{
			pbcardrand[j] = (((BYTE)cardran.GetAt(j*2)) & 0x0F) << 4;

			if( (BYTE)cardran.GetAt(j*2) > 0x39 )
			{
				pbcardrand[j] += 0x90;
			}

			pbcardrand[j] |= ((BYTE)cardran.GetAt(j*2+1)) & 0x0F;

			if( (BYTE)cardran.GetAt(j*2+1) > 0x39 )
			{
				pbcardrand[j] += 0x09;
			}
		}

		//////////////// 3차 암호 ///////////////////
		SeedEncRoundKey (pdwRoundKey, pbSession); //Encryption Key
		SeedEncrypt (pbcardrand, pdwRoundKey);// Encryption

		data = "";
		data1 = "";

		//////////////// Host RanDom Num ////////////////////////////
		for(int i = 0 ; i < 16 ; i++ )
		{
			str.Format("%02X", pbSessionrand[i]);
			data += str;
		}

		//////////////// cryto //////////////////////////////////////
		for( i = 0 ; i < 4 ; i++ )
		{
			str.Format("%02X", pbcardrand[i]);
			data1 += str;
		}

		//////////////////// Auth ///////////////////////////////////
		if(CSVMassangerDlg::Card->Command("908A008214" + data + data1) == "9000")
		{
			BYTE pbAuth[32];
			data = CSVMassangerDlg::Card->Command("0084000010");

			SeedEncRoundKey (pdwRoundKey, pbSession); //Encryption Key
			SeedEncrypt (pbUserKey, pdwRoundKey);// Encryption	

			for( j = 0 ; j < data.GetLength() / 2 ; j++ )
			{
				pbAuth[j] = (((BYTE)data.GetAt(j*2)) & 0x0F) << 4;

				if( (BYTE)data.GetAt(j*2) > 0x39 )
				{
					pbAuth[j] += 0x90;
				}

				pbAuth[j] |= ((BYTE)data.GetAt(j*2+1)) & 0x0F;

				if( (BYTE)data.GetAt(j*2+1) > 0x39 )
				{
					pbAuth[j] += 0x09;
				}
			}

			SeedEncRoundKey (pdwRoundKey, pbUserKey); //Encryption Key
			SeedEncrypt (pbAuth, pdwRoundKey);// Encryption

			data1 = "";
			for( i = 0 ; i < 4 ; i++ )
			{
				str.Format("%02X", pbAuth[i]);
				data1 += str;
			}
			CStaticMyFile::logfile("3차Seed암호화 핀인증 데이타:%s",data1);
			CString pindata = CSVMassangerDlg::Card->Command("0082008104" +  data1);
			CStaticMyFile::logfile("3차Seed암호화 핀인증 데이타응답값:%s",pindata);
			date = CSVMassangerDlg::Card->Command("00B2012434");
			CStaticMyFile::logfile("받은 데이타:%s",data);
			m_date = date.Mid(4,8);
			CStaticMyFile::logfile("m_date:%s",m_date);
			return date.Mid(88,16);
		}
		return "";
	}	
	return "";
}

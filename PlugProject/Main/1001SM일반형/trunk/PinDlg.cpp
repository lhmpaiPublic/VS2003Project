// PinDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "seedx.h"
#include "staticmyfile.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "PinDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPinDlg dialog


CPinDlg::CPinDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPinDlg::IDD, pParent),
	m_ResistDlg(pParent),
	GL(NULL)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPinDlg)
	m_editPin = _T("");
	//}}AFX_DATA_INIT
}


void CPinDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPinDlg)
	DDX_Control(pDX, IDC_EDIT_PIN, m_PinControl);//
	DDX_Control(pDX, IDC_BUTTON_MODIFY, m_ButtonModify);
	DDX_Control(pDX, IDOK, m_ButtonPin);
	DDX_Text(pDX, IDC_EDIT_PIN, m_editPin);
	DDV_MaxChars(pDX, m_editPin, 8);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPinDlg, CDialog)
	//{{AFX_MSG_MAP(CPinDlg)
	ON_BN_CLICKED(IDC_BUTTON_MODIFY, OnButtonModify)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPinDlg message handlers

BOOL CPinDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here	
	if(!GL)
		GL=SVdlg->GL;
	m_exitflag = FALSE;
	m_ButtonModify.LoadBitmap(IDB_BUTTON_MODIFY);
	m_ButtonPin.LoadBitmap(IDB_BUTTON_OK);

	m_ButtonModify.SetWindowPos(NULL, 28, 105, 88, 25, NULL);
	m_ButtonPin.SetWindowPos(NULL, 131, 105, 88, 25, NULL);

	GetDlgItem(IDC_EDIT_PIN)->SetFocus();
	m_PinControl.SetFocus();

	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int hcx=cx/2;
	int cy=rc.bottom-rc.top;
	int hcy=cy/2;
	RECT Prc;
	SVdlg->GetWindowRect(&Prc);
	int hpcx=(GL->nDesktopWidth/2)-hcx;
	int hpcy=(GL->nDesktopHeight/2)-hcy;
	SetWindowPos(NULL,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	//SetWindowPos(NULL,GL->nDesktopWidth/2-125,GL->nDesktopHeight/2-75,255,155,SWP_NOZORDER|SWP_NOREPOSITION);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPinDlg::OnOK() 
{
	// TODO: Add extra validation here	
	SVdlg->KillTimer(3);
	CString edittext = "";
	GetDlgItemText(IDC_EDIT_PIN, edittext);
	if(PinCheck1("3030303030303030"))
	{
		MessageBox("등록 후 사용해주세요", "MainPlug", MB_OK);
		SetDlgItemText(IDC_EDIT_PIN, "");
		OnButtonModify();
	}
	else
	{
		PinLogin(edittext);
	}
}
BOOL CPinDlg::BeforePWSCheck(CString pw)
{
	CString temp, sendstring;
	char *b = pw.GetBuffer(0);
	for(int i = 0; i < pw.GetLength(); i++ )
	{
		temp.Format("%X", b[i]);
		sendstring += temp;
	}
	CString pc=PWSCheck();
	if(pc==sendstring||pc=="0000000000000000")
	{
		return TRUE;
	}
	else
		return FALSE;
}
CString CPinDlg::PWSCheck()
{
	CString data, data1, Recv, str, cardran, date;
	if(!GL->Card->bOpen(1))
		return "";

	BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	if(GL->Card->Command("00A4040007D4106511935450") == "9000")
	{
		BYTE pbcardrand[32];
		BYTE pbData[32];

		data = GL->Card->Command("0084000010");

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
		if(GL->Card->Command("908A008214" + data + data1) == "9000")
		{
			BYTE pbAuth[32];
			data = GL->Card->Command("0084000010");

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

			GL->Card->Command("0082008104" +  data1);

			date = GL->Card->Command("00B2012434");
			return date.Mid(88,16);
		}
		return "";
	}	
	return "";
}
BOOL CPinDlg::PinLogin(CString pass)
{
	Myglobal->init();
	CString  sendstring = "";
	if(UnlockMemory(pass))
	{
		sendstring=CStaticMyFile::Changcharbyhex(pass);
		m_exitflag = PinCheck1(sendstring);
		if(m_exitflag)
		{
			m_ResistDlg.DestroyWindow();		ShowWindow(SW_HIDE);
			SVdlg->PostMessage(WM_SYSCOMMAND, SC_MAXIMIZE);
			SVdlg->PostMessage(WM_SYSCOMMAND, 0xF021);
			CDialog::OnOK();
			return TRUE;
		}
		else
		{
			MessageBox("비밀번호를 잘못 입력 하였습니다", "Pin", MB_ICONQUESTION);
			SetDlgItemText(IDC_EDIT_PIN, "");			}
	}
	else
	{
		MessageBox("비밀번호를 잘못 입력 하였습니다", "Memory", MB_ICONQUESTION);
		SetDlgItemText(IDC_EDIT_PIN, "");
	}
	return FALSE;
}
//암호화
void CPinDlg::PinCrypt(CString pin)
{

	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];
	memset(pbData,0,sizeof(BYTE)*32);
	for( int i = 0 ; i <= 31 ; i++)
		pdwRoundKey[i] = 0x30;

	for( int j = 0 ; j < pin.GetLength() / 2; j++ )
	{
		pbData[j] = (((BYTE)pin.GetAt(j*2)) & 0x0F) << 4;

		if( (BYTE)pin.GetAt(j*2) > 0x39 )
			pbData[j] += 0x90;

		pbData[j] |= ((BYTE)pin.GetAt(j*2+1)) & 0x0F;

		if( (BYTE)pin.GetAt(j*2+1) > 0x39 )
			pbData[j] += 0x09;
	}

	SeedEncRoundKey (pdwRoundKey, pbUserKey);
	SeedEncrypt (pbData, pdwRoundKey);// Encryption
	CString text=CStaticMyFile::Chang1Byteby2Hex(pbData);
	AfxGetApp()->WriteProfileString("Setting","TempPin", text);
}
//복호화
CString CPinDlg::CheckPassword(CString pin)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];

	memset(pbData,0,sizeof(BYTE)*32);
	for( int i = 0 ; i <= 31 ; i++)
		pdwRoundKey[i] = 0x30;

	for( int j = 0 ; j < pin.GetLength() / 2; j++ )
	{
		pbData[j] = (((BYTE)pin.GetAt(j*2)) & 0x0F) << 4;

		if( (BYTE)pin.GetAt(j*2) > 0x39 )
			pbData[j] += 0x90;

		pbData[j] |= ((BYTE)pin.GetAt(j*2+1)) & 0x0F;

		if( (BYTE)pin.GetAt(j*2+1) > 0x39 )
			pbData[j] += 0x09;
	}

	SeedEncRoundKey (pdwRoundKey, pbUserKey);
	SeedDecrypt (pbData,pdwRoundKey); //Decryption	
	char text[256];
	sprintf(text,"%s", pbData);
	return text;
}
static CString seconpin;
BOOL CPinDlg::PinCheck1(CString Pin)
{
	CString sendstring = "";
	CString rt = "", change = "";

	if(Pin == "")
		return FALSE;
	else
	{
		if(!GL->Card->bOpen(1))
			return FALSE;
		GL->Card->Command("00A4040007D4106511935450");
		sendstring = "0020008108" + Pin;
		rt = GL->Card->Command(sendstring);
		if(rt == "9000")
		{
			PinCrypt(Pin); GL->externpin=Pin;
			return TRUE;
		}
		else
			return FALSE;
	}
}

void CPinDlg::OnButtonModify() 
{
	// TODO: Add your control notification handler code here
	SetDlgItemText(IDC_EDIT_PIN, "");
	m_ResistDlg.DoModal();
}
BOOL CPinDlg::UnlockMemory(CString MemPass)
{
	return Myglobal->MemoryLogIn(MemPass);
}
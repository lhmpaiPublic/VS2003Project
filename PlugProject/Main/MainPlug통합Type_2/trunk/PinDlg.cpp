// PinDlg.cpp : implementation file
//

#include "stdafx.h"
#include "seedx.h"
#include "staticmyfile.h"
#include "PCSCControl.h"	// Added by ClassView
#include "UDLLControl.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include ".\pindlg.h"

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
	alpha(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPinDlg)
	m_editPin = _T("");
	//}}AFX_DATA_INIT
}
CPinDlg::~CPinDlg()
{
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
	ON_WM_ACTIVATEAPP()
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPinDlg message handlers

BOOL CPinDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here	
	m_exitflag = FALSE;

	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_PIN),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_PIN))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP),&bmp);
//	CloseHandle(hBmp);

	m_ButtonModify.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_MODIFY);
	m_ButtonPin.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);

	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_PINDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonModify.SetWindowPos(NULL, data[1], data[2], data[3], data[4], NULL);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_PINDLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonPin.SetWindowPos(NULL, data[1], data[2], data[3], data[4], NULL);
	if(data.size())
		data.clear();

	GetDlgItem(IDC_EDIT_PIN)->SetFocus();
	m_PinControl.SetFocus();

	RECT rc;
	GetWindowRect(&rc);
	int cx=bmp.bmWidth;
	int hcx=cx/2;
	int cy=bmp.bmHeight;
	int hcy=cy/2;
	int hpcx=(CSVMassangerDlg::GL->nDesktopWidth/2)-hcx;
	int hpcy=(CSVMassangerDlg::GL->nDesktopHeight/2)-hcy;
	SetWindowPos(&CWnd::wndTop,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,alpha, LWA_COLORKEY|LWA_ALPHA);
	SetTimer(0,10,NULL);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPinDlg::OnOK() 
{
	// TODO: Add extra validation here	
	if(CSVMassangerDlg::bSmartM)
	{
		CSVMassangerDlg::UDll->init();
	}
	CString edittext = "", sendstring = "", change;
	GetDlgItemText(IDC_EDIT_PIN, edittext);

	bool bLogin=false;
	if(!CSVMassangerDlg::GL->bAnyQ)
	{
		if(BeforePWSCheck(edittext))
		{
			bLogin=true;
		}
		else
		{
			MessageBox("비밀번호를 체크해주세요", "PinDlg", MB_OK); return;
		}

	}
	if(PinCheck1("3030303030303030"))
	{
		MessageBox("등록 후 사용해주세요", "Smart Memory", MB_OK);
		SetDlgItemText(IDC_EDIT_PIN, "");
		OnButtonModify();
	}
	else
	{
		if(CSVMassangerDlg::GL->bAnyQ||bLogin)
		{
			PinLogin(edittext);
		}
	}
	SVdlg->KillTimer(3);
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
	if(!CSVMassangerDlg::Card->bOpen(1))
		return "";

	BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	if(CSVMassangerDlg::Card->Command("00A4040007D4106511935450") == "9000")
	{
		BYTE pbcardrand[32];
		BYTE pbData[32];

		data = CSVMassangerDlg::Card->Command("0084000010");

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

			CSVMassangerDlg::Card->Command("0082008104" +  data1);

			date = CSVMassangerDlg::Card->Command("00B2012434");
			return date.Mid(88,16);
		}
		return "";
	}	
	return "";
}
BOOL CPinDlg::PinLogin(CString pass)
{
	if(CSVMassangerDlg::bSmartM)
	{
		if(!CSVMassangerDlg::UDll->MemoryLogIn(pass))
		{
			MessageBox("메모리 패스워드 로그인 실패","Pin",MB_ICONQUESTION); return FALSE;
		}
	}
	CString  sendstring = "", change;
	sendstring=CStaticMyFile::Changcharbyhex(pass);
	m_exitflag = PinCheck1(sendstring);
	if(m_exitflag)
	{
		CSVMassangerDlg::GL->externpin=sendstring;
		m_ResistDlg.DestroyWindow();		ShowWindow(SW_HIDE);
		GetParent()->PostMessage(WM_SYSCOMMAND, SC_MAXIMIZE);
		GetParent()->PostMessage(WM_SYSCOMMAND, 0xF021);
		CDialog::OnOK();
		return TRUE;
	}
	else
	{
		MessageBox("비밀번호를 잘못 입력 하였습니다", "Pin", MB_ICONQUESTION);
		SetDlgItemText(IDC_EDIT_PIN, "");			}

	return FALSE;
}
void CPinDlg::PinCrypt(CString pin)
{

	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];
	memset(pbData,0,sizeof(BYTE)*32);
//	for( int i = 0 ; i <= 31 ; i++)
//		pdwRoundKey[i] = 0x30;
	memset(pdwRoundKey, 0x30,sizeof(BYTE)*32);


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

static CString seconpin;
BOOL CPinDlg::PinCheck1(CString Pin)
{
	CString sendstring = "";
	CString rt = "", change = "";

	if(Pin == "")
		return FALSE;
	else
	{
		if(!CSVMassangerDlg::Card->bOpen(1))
			return FALSE;
		CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
		sendstring = "0020008108" + Pin;
		rt = CSVMassangerDlg::Card->Command(sendstring);
		if(rt == "9000")
		{
			PinCrypt(Pin);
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
void CPinDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CPinDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case 0:
		{
			alpha+=5;
			if(alpha>255)
			{
				alpha=255;				KillTimer(0);
			}
			CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,alpha, LWA_COLORKEY|LWA_ALPHA);
		}
	}
	CDialog::OnTimer(nIDEvent);
}

HBRUSH CPinDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	if(nCtlColor==CTLCOLOR_BTN)
	{
		pDC->SetBkMode(TRANSPARENT); 
		return (HBRUSH)GetStockObject(NULL_BRUSH); 
	}
	return hbr;
}

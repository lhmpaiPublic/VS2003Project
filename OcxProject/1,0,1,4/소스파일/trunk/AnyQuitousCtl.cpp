// AnyQuitousCtl.cpp : Implementation of the CAnyQuitousCtrl ActiveX Control class.

#include "stdafx.h"
#include "AnyQuitous.h"
#include "AnyQuitousCtl.h"
#include "AnyQuitousPpg.h"
#include "Logging.h"
#include "DriverInstall.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CAnyQuitousCtrl, COleControl)


/////////////////////////////////////////////////////////////////////////////
// Message map

BEGIN_MESSAGE_MAP(CAnyQuitousCtrl, COleControl)
	//{{AFX_MSG_MAP(CAnyQuitousCtrl)
	// NOTE - ClassWizard will add and remove message map entries
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG_MAP
	ON_OLEVERB(AFX_IDS_VERB_PROPERTIES, OnProperties)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Dispatch map

BEGIN_DISPATCH_MAP(CAnyQuitousCtrl, COleControl)
	//{{AFX_DISPATCH_MAP(CAnyQuitousCtrl)
	DISP_FUNCTION(CAnyQuitousCtrl, "ChargeInit", ChargeInit, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CAnyQuitousCtrl, "ChargeOne", ChargeOne, VT_BSTR, VTS_BSTR VTS_BSTR VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CAnyQuitousCtrl, "ChargeTwo", ChargeTwo, VT_BSTR, VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CAnyQuitousCtrl, "ChargeComplete", ChargeComplete, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CAnyQuitousCtrl, "ReleaseLock", ReleaseLock, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CAnyQuitousCtrl, "PurchaseInit", PurchaseInit, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CAnyQuitousCtrl, "PurchaseOne", PurchaseOne, VT_BSTR, VTS_BSTR VTS_BSTR VTS_BSTR VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CAnyQuitousCtrl, "PurchaseComplete", PurchaseComplete, VT_BSTR, VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CAnyQuitousCtrl, "RecoveryInit", RecoveryInit, VT_BSTR, VTS_NONE)
	DISP_FUNCTION(CAnyQuitousCtrl, "RecoveryCompletion", RecoveryCompletion, VT_BSTR, VTS_BSTR VTS_BSTR VTS_BSTR VTS_BSTR)
	DISP_FUNCTION(CAnyQuitousCtrl, "ReadBalance", ReadBalance, VT_BSTR, VTS_NONE)
	//}}AFX_DISPATCH_MAP
	DISP_FUNCTION_ID(CAnyQuitousCtrl, "AboutBox", DISPID_ABOUTBOX, AboutBox, VT_EMPTY, VTS_NONE)
END_DISPATCH_MAP()


/////////////////////////////////////////////////////////////////////////////
// Event map

BEGIN_EVENT_MAP(CAnyQuitousCtrl, COleControl)
	//{{AFX_EVENT_MAP(CAnyQuitousCtrl)
	// NOTE - ClassWizard will add and remove event map entries
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_EVENT_MAP
END_EVENT_MAP()


/////////////////////////////////////////////////////////////////////////////
// Property pages

// TODO: Add more property pages as needed.  Remember to increase the count!
BEGIN_PROPPAGEIDS(CAnyQuitousCtrl, 1)
	PROPPAGEID(CAnyQuitousPropPage::guid)
END_PROPPAGEIDS(CAnyQuitousCtrl)


/////////////////////////////////////////////////////////////////////////////
// Initialize class factory and guid

IMPLEMENT_OLECREATE_EX(CAnyQuitousCtrl, "ANYQUITOUS.AnyQuitousCtrl.1",
	0x4ebce562, 0x938b, 0x43f8, 0xb0, 0x12, 0x6, 0x20, 0, 0xcd, 0x53, 0x5a)


/////////////////////////////////////////////////////////////////////////////
// Type library ID and version

IMPLEMENT_OLETYPELIB(CAnyQuitousCtrl, _tlid, _wVerMajor, _wVerMinor)


/////////////////////////////////////////////////////////////////////////////
// Interface IDs

const IID BASED_CODE IID_DAnyQuitous =
		{ 0x62fb4649, 0xb6a7, 0x49e5, { 0xb7, 0x7a, 0x73, 0xaa, 0x98, 0xc0, 0xff, 0x2f } };
const IID BASED_CODE IID_DAnyQuitousEvents =
		{ 0x22acbb91, 0x449f, 0x4832, { 0xa6, 0x75, 0x9f, 0xb8, 0x4f, 0x80, 0x31, 0xa4 } };


/////////////////////////////////////////////////////////////////////////////
// Control type information

static const DWORD BASED_CODE _dwAnyQuitousOleMisc =
	OLEMISC_ACTIVATEWHENVISIBLE |
	OLEMISC_SETCLIENTSITEFIRST |
	OLEMISC_INSIDEOUT |
	OLEMISC_CANTLINKINSIDE |
	OLEMISC_RECOMPOSEONRESIZE;

IMPLEMENT_OLECTLTYPE(CAnyQuitousCtrl, IDS_ANYQUITOUS, _dwAnyQuitousOleMisc)


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::CAnyQuitousCtrlFactory::UpdateRegistry -
// Adds or removes system registry entries for CAnyQuitousCtrl

BOOL CAnyQuitousCtrl::CAnyQuitousCtrlFactory::UpdateRegistry(BOOL bRegister)
{
	// TODO: Verify that your control follows apartment-model threading rules.
	// Refer to MFC TechNote 64 for more information.
	// If your control does not conform to the apartment-model rules, then
	// you must modify the code below, changing the 6th parameter from
	// afxRegApartmentThreading to 0.

	if (bRegister)
		return AfxOleRegisterControlClass(
			AfxGetInstanceHandle(),
			m_clsid,
			m_lpszProgID,
			IDS_ANYQUITOUS,
			IDB_ANYQUITOUS,
			afxRegApartmentThreading,
			_dwAnyQuitousOleMisc,
			_tlid,
			_wVerMajor,
			_wVerMinor);
	else
		return AfxOleUnregisterClass(m_clsid, m_lpszProgID);
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::CAnyQuitousCtrl - Constructor

CAnyQuitousCtrl::CAnyQuitousCtrl()
{
	InitializeIIDs(&IID_DAnyQuitous, &IID_DAnyQuitousEvents);

	// TODO: Initialize your control's instance data here.
	CardHandle = 0;
//	AfxMessageBox("pre log");
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Start();	// 로그 저장 시작 
#endif			
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::~CAnyQuitousCtrl - Destructor

CAnyQuitousCtrl::~CAnyQuitousCtrl()
{
	// TODO: Cleanup your control's instance data here.
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::OnDraw - Drawing function
/*
	ActiveX Control 이 정상적으로 로드 되면 타원을 화면에 보여줍니다. 

*/
void CAnyQuitousCtrl::OnDraw(
			CDC* pdc, const CRect& rcBounds, const CRect& rcInvalid)
{
	// TODO: Replace the following code with your own drawing code.
	pdc->FillRect(rcBounds, CBrush::FromHandle((HBRUSH)GetStockObject(WHITE_BRUSH)));
	pdc->Ellipse(rcBounds);
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::DoPropExchange - Persistence support

void CAnyQuitousCtrl::DoPropExchange(CPropExchange* pPX)
{
	ExchangeVersion(pPX, MAKELONG(_wVerMinor, _wVerMajor));
	COleControl::DoPropExchange(pPX);

	// TODO: Call PX_ functions for each persistent custom property.

}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::OnResetState - Reset control to default state

void CAnyQuitousCtrl::OnResetState()
{
	COleControl::OnResetState();  // Resets defaults found in DoPropExchange

	// TODO: Reset any other control state here.
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl::AboutBox - Display an "About" box to the user

void CAnyQuitousCtrl::AboutBox()
{
	CDialog dlgAbout(IDD_ABOUTBOX_ANYQUITOUS);
	dlgAbout.DoModal();
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousCtrl message handlers
/*
	컴퓨터와 USB IC 카드를 연결합니다.

*/
int	CAnyQuitousCtrl::PCSC_ProcConnect()
{
	long	Ret;
	long	i;
	unsigned int	StringLen = 0;

	if(CardConnect == TRUE) 
	{
		Ret = SCardDisconnect(CardHandle, SCARD_EJECT_CARD);
	}
	CardConnect = FALSE;

	Ret = PCSC_ProcEstablishContext();
	if (Ret == 0)	//device not Ready...
	{
		return	Ret;
	}

	i = 0;
	do
	{
		ProtocolType = SCARD_PROTOCOL_T0 | SCARD_PROTOCOL_T1;
		Ret = SCardConnect(ContextHandle, ReaderName[i], SCARD_SHARE_SHARED, ProtocolType, &CardHandle, &ActiveProtocol);
		if (Ret == SCARD_S_SUCCESS)
		{
			CString str;
			str.Format("%s", ReaderName[i]);
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
			Logging_Printf(TRUE, str.operator const char*());
#endif
//			if( !memcmp(ReaderName[i], "USB Smart Card Reader (AnyQuitous Co.,Ltd.) 0", 47)) //  blocked by c.s.w in 2009/3/24
			if( !memcmp(ReaderName[i], "USB Smart Card Reader (AnyQuitous Co.,Ltd.)", 43)) //  edit by c.s.w in 2009/3/24
			{
				ProtocolType = ActiveProtocol;
				CardConnect = TRUE;

				return TRUE;
			}
			else
				SCardDisconnect(CardHandle, SCARD_EJECT_CARD);
		}
		i++;
	} while(i < ReaderCount);

	return Ret;
}

BOOL CAnyQuitousCtrl::PCSC_ProcEstablishContext()
{
	// TODO: Add your dispatch handler code here
	int		Ret;
	unsigned int		StringLen = 0;

	Ret = SCardEstablishContext(SCARD_SCOPE_USER, NULL, NULL, &ContextHandle);
	if (Ret != SCARD_S_SUCCESS) 
	{
		return FALSE;
	}

	ReaderCount = 0;
	ResponseLength = MAX_RESPONSE;
	
	Ret = SCardListReaders(ContextHandle, 0, (char *) pResponseBuffer, &ResponseLength);
	if (Ret != SCARD_S_SUCCESS) 
	{
		return FALSE;
	}

	memset(&ReaderName, 0, sizeof(ReaderName));

	while ( ResponseLength > StringLen+1) 
	{
		strcpy(ReaderName[ReaderCount], (LPCTSTR) pResponseBuffer+StringLen);
		StringLen += strlen(ReaderName[ReaderCount]) + 1;
		ReaderCount++;

		if (ReaderCount >= NUMBER_OF_READERS-1)
			break;
	}

	return TRUE;
}

int CAnyQuitousCtrl::PCSC_ICPowerOn(char* dataATR, char* dataRTN)
{
	BYTE	revBuffer[256];
	TCHAR   szReader[200];
	DWORD   cch = 200;
	DWORD   dwState, dwProtocol;
	DWORD	revLen;
	int		i;
	int     nRet;

	// IC PowerON
	Sleep(150);
	nRet = PCSC_ProcConnect();
	for(i = 0; i < 5; i++)
	{
		nRet = SCardStatus(CardHandle, szReader, &cch, &dwState, &dwProtocol, (LPBYTE)revBuffer, &revLen); 
		if (nRet != SCARD_S_SUCCESS)
		{
			Sleep(30);
			nRet = PCSC_ProcConnect();
		}
		else
		{
			Sleep(100);
			return TRUE;

		}
	}
	return FALSE;

}
/*

  USB IC 카드에 APDU 명령을 보내는 함수입니다. 
  CARDPACKET 구조체의  byInData 필드에 입력 데이타를 넣습니다.

  USB IC 카드에서 올라온 데이타를 CARDPACKET 구조체에 byOutData 와  SW1, SW2, SW 필드등에 
  채워 넣는 기능을 수행합니다.


*/
int CAnyQuitousCtrl::PCSC_Transmit(CARDPACKET *CPk) 
{
	// TODO: Add your dispatch handler code here
	int		Ret;

	int		InLen;
	BYTE	InBuf[MAX_INPUT];
	BYTE	OutBuf[MAX_OUTPUT];

	BYTE	tmp[1024] = {0x00, };
	int		length;

	length = 0;
	memcpy(tmp + length, "APDU = ", 7);
	length += 7;
	Util_Decompress(&CPk->Class, tmp + length, 1);
	length += 2;
	Util_Decompress(&CPk->Command, tmp + length, 1);
	length += 2;
	Util_Decompress(&CPk->P1, tmp + length, 1);
	length += 2;
	Util_Decompress(&CPk->P2, tmp + length, 1);
	length += 2;
	Util_Decompress((BYTE *) &CPk->Lc, tmp + length, 1);
	length += 2;
	Util_Decompress((BYTE *) &CPk->byInData, tmp + length, CPk->Lc);
	length += CPk->Lc * 2;
	Util_Decompress((BYTE *) &CPk->Le, tmp + length, 1);
	length += 2;

	InLen = 0;
	IO_Request.dwProtocol  = ProtocolType;
	IO_Request.cbPciLength = (DWORD) sizeof(SCARD_IO_REQUEST);
	ResponseLength         = MAX_RESPONSE;

	memset(InBuf, 0, sizeof(InBuf));

	InBuf[InLen++] = CPk->Class;		//Class
	InBuf[InLen++] = CPk->Command;		//Cmd
	InBuf[InLen++] = CPk->P1;			//P1
	InBuf[InLen++] = CPk->P2;			//P2

	if (CPk->Lc != 0)
	{
		InBuf[InLen++] = CPk->Lc;
		memcpy(&InBuf[InLen], CPk->byInData, CPk->Lc);
		InLen += CPk->Lc;
	}

	if (CPk->Le != 0)
		InBuf[InLen++] = CPk->Le;

	if (CPk->Lc == 0 && CPk->Le == 0)		//P3
		InBuf[InLen++] = 0x00;

	Ret = SCardTransmit(CardHandle, &IO_Request, InBuf, InLen, 0, OutBuf, &ResponseLength);
	if (Ret == SCARD_S_SUCCESS)
	{
		if (ResponseLength > 2)
		{
			CPk->Le = (BYTE) ResponseLength-2;
			memcpy(CPk->byOutData, OutBuf, ResponseLength-2);
			CPk->SW1 = OutBuf[ResponseLength-2];
			CPk->SW2 = OutBuf[ResponseLength-1];
		}
		else
		{
			CPk->Le = 0;
			CPk->SW1 = OutBuf[ResponseLength-2];
			CPk->SW2 = OutBuf[ResponseLength-1];
		}
		CPk->mResult = CPk->SW1;
		CPk->mResult <<= 8;
		CPk->mResult |= CPk->SW2;
		CPk->SW = CPk->SW1;
		CPk->SW <<= 8;
		CPk->SW |= CPk->SW2;
		sprintf(CPk->strResult, "%02X", CPk->mResult);
	}

	memcpy(tmp + length, "     SW = ", 10);
	length += 10;
	if (CPk->Le != 0)
	{
		Util_Decompress(CPk->byOutData, tmp + length, CPk->Le);
		length += (CPk->Le * 2);
	}
	Util_Decompress(&CPk->SW1, tmp + length, 1);
	length += 2;
	Util_Decompress(&CPk->SW2, tmp + length, 1);

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"%s", tmp);
#endif

	if (Ret != SCARD_S_SUCCESS || (&CPk->SW1 == 0x00 && &CPk->SW2 == 0x00))
	{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
		Logging_Printf(TRUE,"Return = -1");				// 20070830
#endif
		return 0;	
	}

	return 1;
}
/*
	1 바이트를 2바이트로 풀어주는 함수 입니다. 예를 들어 0x28 --> 0x32  0x38 (28)
	                                                     0xcd --> 0x43  0x44 (CD)

	IC 카드에서는 ASCII 코드값을 상기 예처럼 정보를 압축하여 저장되어 있습니다.
	따라서 IC 카드에서 정보를 읽어 올 때는 압축된 정보를 해제하여 주어야 합니다.

    일자 정보 푸는 예)  
	Util_Decompress( '/x20/x09/x01/x06', 버퍼, 4)

    버퍼 값은 : 20090106 
	
*/

void CAnyQuitousCtrl::Util_Decompress(BYTE *bySource, BYTE *byDestination, int byCount)
{
    int i,j;
    BYTE d,f;

    j=0;
    for(i=0;i<(int)byCount;i++)
    {
        d = (bySource[i] & 0xF0);   /* Get High nibble */
        f = d >> 4;
        if(f < 0x0a)
        {
            byDestination[j] = (BYTE) (f + 0x30);
            j++;
        }
        else
        {
            byDestination[j] = (BYTE) (f + 55);
            j++;
        }
        d = (bySource[i] & 0x0F);           /* Get Low nibble */
        if(d < 0x0a)
        {
            byDestination[j] = (BYTE) (d + 0x30);
            j++;
        }
        else
        {
            byDestination[j] = (BYTE) (d + 0x37);
            j++;
        }
    }
}
/*
	2 바이트를 1바이트로 압축하는 함수 입니다. 예를 들어  0x32  0x38 (28) --> 0x28 
	                                                      0x43  0x44 (CD) --> 0xCD

	IC 카드에서는 ASCII 코드값을 상기 예처럼 정보를 압축하여 저장하여야 합니다.

    일자 정보 압축 예)  
	Util_Compress( "20090106", 버퍼, 8)

    버퍼 값은 : /x20/x09/x01/x06 
	
*/
void CAnyQuitousCtrl::Util_Compress(BYTE *bySource, BYTE *byDestination, int byCount)
{
    BYTE d,f;
    int i,j;

    j=0;
    for(i=0;i<(int)byCount;i=i+2)
    {
        d = bySource[i];

        if( d < 0x40)           /* Numeric */
        {
            f = d & 0x0F;
            d = f << 4;
            byDestination[j] = d;
        }
        else                    /* ASCII */
        {
            f = d & 0x0F;
            d = f << 4;
            f = d + 0x90;
            byDestination[j] = f;
        }

        d = bySource[i+1];
        if(d < 0x40)            /* Numeric */
        {
            f = d & 0x0f;
            byDestination[j] = f + byDestination[j];
        }
        else
        {
            f = d & 0x0f;
            d = f + 0x09;
            byDestination[j] =  d + byDestination[j];
        }
        j++;
    }
}
/*

  16진수 값을 10진수로 설정된 파라메터에 맞추어 변환시켜 줍니다.
  IC 카드에서는 금액등 일부 정보를 10진수가 아닌 16진수로 저장되어 있습니다.

  이것을 소비자등이 보기 원활하도록 10진수로 바꾸어 주어야 합니다. 

  BYTE *byHex    16진수 입력값 
  BYTE *byDec    10진수 출력값 
  int  hexSize   16진수 크기  
  int  decSize   10진수 크기


  예) /x13/x88  -->     Util_HexToDecEndian('/x13/x88', 버퍼, 2, 9);
      버퍼 값  :  000005000
	
*/
void CAnyQuitousCtrl::Util_HexToDecEndian(BYTE * byHex, BYTE * byDec, int hexSize, int decSize)
{
	ULONG	long_tmp = 0;
	ULONG	long_ret = 0;
	USHORT	short_tmp = 0;
	USHORT	short_ret = 0;
	BYTE	tmpData[20];

	if (hexSize == 4)
	{
		long_tmp = byHex[0];
		long_ret = long_tmp << 24;
		long_tmp = byHex[1];
		long_ret += long_tmp << 16;
		long_tmp = byHex[2];
		long_ret += long_tmp << 8;
		long_tmp = byHex[3];
		long_ret += long_tmp;

		if (decSize == 10)
		{
			sprintf((char *)tmpData, "%010lu", long_ret);
			memcpy(byDec, tmpData, 10);
		}
		else if(decSize == 9)
		{
			sprintf((char *)tmpData, "%09lu", long_ret);
			memcpy(byDec, tmpData, 9);
		}
		else
		{
			sprintf((char *)tmpData, "%08lu", long_ret);
			memcpy(byDec, tmpData, 8);
		}
	}
	else if (hexSize == 2)
	{
		short_tmp = byHex[0];
		short_ret += short_tmp << 8;
		short_tmp = byHex[1];
		short_ret += short_tmp;

		if (decSize == 5)
		{
			sprintf((char *)tmpData, "%05u", short_ret);
			memcpy(byDec, tmpData, 5);
		}
		else if(decSize == 9)
		{
			sprintf((char *)tmpData, "%09u", short_ret);
			memcpy(byDec, tmpData, 9);			
		}
		else
		{
			sprintf((char *)tmpData, "%02u", short_ret);
			memcpy(byDec, tmpData, 2);			
		}
	}
	else
	{
		short_tmp = byHex[0];
		short_ret += short_tmp;

		if (decSize == 3)
		{
			sprintf((char *)tmpData, "%03d", short_ret);
			memcpy(byDec, tmpData, 3);
		}
		else if(decSize == 2)
		{
			sprintf((char *)tmpData, "%02d", short_ret);
			memcpy(byDec, tmpData, 2);
		}
		else
		{
		}
	}
}
/*

  10진수 값을 16진수로 설정된 파라메터에 맞추어 변환시켜 줍니다.
  IC 카드에서는 금액등 일부 정보를 10진수가 아닌 16진수로 저장되어 있습니다.

  따라서 IC 카드에 정보를 저장하기 위해서는 10진수 값을 16진수로 변환시켜 주어야 합니다.

  BYTE *byDec    10진수 입력값 
  BYTE *byHex    16진수 출력값 
  int  decSize   16진수 크기  
  int  hexSize   10진수 크기
  int Type		 endian 설정 옵션 	

  예) /x13/x88  -->     Util_HexToDecEndian('000005000', 버퍼, 10, 4, 0);
      버퍼 값  :  0x00001388
	
*/
ULONG CAnyQuitousCtrl::Util_DecToHex(BYTE *byDec, BYTE *byHex, int decSize, int hexSize, int Type)
{
	ULONG long_buf;

	switch(decSize)
	{
		case 2 :
			long_buf = (byDec[0] - 0x30) * 10;
			long_buf += (byDec[1] - 0x30);
			byHex[0] = (BYTE)long_buf;
			break;
		case 3 :
			long_buf = (byDec[0] - 0x30) * 100;
			long_buf += (byDec[1] - 0x30) * 10;
			long_buf += (byDec[2] - 0x30);
			
			if (hexSize == 1)
				byHex[0] = (BYTE)long_buf;
			break;
		case 8 :
			long_buf  = (byDec[0] - 0x30) * 10000000;
			long_buf += (byDec[1] - 0x30) * 1000000;
			long_buf += (byDec[2] - 0x30) * 100000;
			long_buf += (byDec[3] - 0x30) * 10000;
			long_buf += (byDec[4] - 0x30) * 1000;
			long_buf += (byDec[5] - 0x30) * 100;
			long_buf += (byDec[6] - 0x30) * 10;
			long_buf += (byDec[7] - 0x30);
			switch(Type)
			{
				case 0 :
					byHex[0] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[1] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[2] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[3] = (BYTE)(long_buf & 0x000000FF);
					break;
				case 1 :
					byHex[3] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[2] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[1] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[0] = (BYTE)(long_buf & 0x000000FF);
					break;
			}
			break;
		case 9 :
			long_buf  = (byDec[0] - 0x30) * 100000000;
			long_buf  = (byDec[1] - 0x30) * 10000000;
			long_buf += (byDec[2] - 0x30) * 1000000;
			long_buf += (byDec[3] - 0x30) * 100000;
			long_buf += (byDec[4] - 0x30) * 10000;
			long_buf += (byDec[5] - 0x30) * 1000;
			long_buf += (byDec[6] - 0x30) * 100;
			long_buf += (byDec[7] - 0x30) * 10;
			long_buf += (byDec[8] - 0x30);
			switch(Type)
			{
				case 0 :
					byHex[0] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[1] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[2] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[3] = (BYTE)(long_buf & 0x000000FF);
					break;
				case 1 :
					byHex[3] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[2] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[1] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[0] = (BYTE)(long_buf & 0x000000FF);
					break;
			}
			break;
		case 10 :
			long_buf  = (byDec[0] - 0x30) * 1000000000;
			long_buf += (byDec[1] - 0x30) * 100000000;
			long_buf += (byDec[2] - 0x30) * 10000000;
			long_buf += (byDec[3] - 0x30) * 1000000;
			long_buf += (byDec[4] - 0x30) * 100000;
			long_buf += (byDec[5] - 0x30) * 10000;
			long_buf += (byDec[6] - 0x30) * 1000;
			long_buf += (byDec[7] - 0x30) * 100;
			long_buf += (byDec[8] - 0x30) * 10;
			long_buf += (byDec[9] - 0x30);
			switch(Type)
			{
				case 0 :
					byHex[0] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[1] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[2] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[3] = (BYTE)(long_buf & 0x000000FF);
					break;
				case 1 :
					byHex[3] = (BYTE)((long_buf & 0xFF000000) >> 24);
					byHex[2] = (BYTE)((long_buf & 0x00FF0000) >> 16);
					byHex[1] = (BYTE)((long_buf & 0x0000FF00) >> 8);
					byHex[0] = (BYTE)(long_buf & 0x000000FF);
					break;
			}
			break;
	}

	return long_buf;
}

/*
	충전은 ChargeInit() --> ChargeOne() --> ChargeTwo() 
	처럼 3단계로 나누어 집니다. 
	본 함 수에서는 
	
	IC 카드 PowerOn --> Select File --> Read IEP Info --> Get Challenge --> Read Record

    등의 순서로 APDU 명령을 전송한다.

*/
BSTR CAnyQuitousCtrl::ChargeInit() 
{
	CString strResult;
	if(DriverFind()==FALSE)
	{
		strResult = GetErrorString(0x0001, 0);
		return strResult.AllocSysString();
	}
	int nRet;
	char	buf_ATR[MAX_RESPONSE] = {0x00, };
	char	buf_RTN[32] = {0x00, };
	
	BYTE	compCode[7];		// 발급사 코드 (6)
//	char	ver[3];				// 버전 정보 (2)
	BYTE	VerCardNo[11];		// 카드 번호 (10)
	BYTE	RandomNumber[33];	// random Number [32]
	BYTE	BALmax[10];			// 충전 최대 한도 (10)
	BYTE	BALiep[10];			// 현재 잔액 (10)

	BYTE preTranType[3];		//   이전 거래 유형 (2)
	BYTE preTranCount[10];		//   이전 거래 Count (9)
	BYTE preTranPostMoney[10];	//   이전 거래후 잔액 (9)
	BYTE preTranMoney[10];		//	 이전 거래 금액	   (9)


	// TODO: Add your dispatch handler code here
	// IC PowerOn
//	AfxMessageBox("pre log");

	nRet = PCSC_ICPowerOn(buf_ATR, buf_RTN);
	if (nRet != 1)
	{
//		strResult = "IC 카드를 컴퓨터에 삽입해 주세요.";
		strResult = GetErrorString(0x0001, 0);
		return strResult.AllocSysString();
	}


	// Applet 파일을 선택한다.
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xA4;
	CPacket.P1		= 0x04;
	CPacket.P2		= 0x00;
//	CPacket.Lc		= 0x05;
	CPacket.Lc		= 0x07;
		
	CPacket.Case	= '3';

	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x20", CPacket.Lc);
//	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10", CPacket.Lc);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else
		{
//			테스트 카드를 선택한다.
			
			memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

			nRet = PCSC_Transmit(&CPacket);
	
			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
					Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");	
#endif
				}
				else
				{	
					strResult = GetErrorString(CPacket.SW, 0);
					return strResult.AllocSysString();
				}	
			}
			else
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}
		}
	}
	else
	{

			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();

	}

	// Read IEP Info
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5E;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x25;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
////////////////////////// Real 및 Test  카드등을 위하여 설정한다. ++ 2008/12/2 /////////////////////
		else if(CPacket.SW == 0x6982)
		{

			memset(&CPacket, 0x00, sizeof(CARDPACKET));

			CPacket.Class	= 0x00;
			CPacket.Command	= 0xA4;
			CPacket.P1		= 0x04;
			CPacket.P2		= 0x00;
		//	CPacket.Lc		= 0x05;
			CPacket.Lc		= 0x07;
				
			CPacket.Case	= '3';
				
			memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

			nRet = PCSC_Transmit(&CPacket);
	
			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
					Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");	
#endif
				}
				else
				{	
					strResult = GetErrorString(CPacket.SW, 0);
					return strResult.AllocSysString();
				}	
			}
			else
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}

			memset(&CPacket, 0x00, sizeof(CARDPACKET));

			CPacket.Class	= 0x90;
			CPacket.Command	= 0x5E;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= 0x25;
				
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);


			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
					;
				}
				else
				{	
					strResult = GetErrorString(CPacket.SW, 0);
					return strResult.AllocSysString();
				}	
			}
			else
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}
		}
//////////////////////////////////////////////////////////////////////////////////////////////////
		else
		{

			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{

		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	memset(compCode, 0x00, sizeof(compCode));
//	memset(ver, 0x00, sizeof(ver));
	memset(VerCardNo, 0x00, sizeof(VerCardNo));
	memset(BALmax, 0x00, sizeof(BALmax));			// 총 충전 한도 
	memset(BALiep, 0x00, sizeof(BALiep));			// 잔액 


	Util_Decompress(CPacket.byOutData, compCode, 3);		// 발급사 코드 정보를 추출한다.
	Util_Decompress(CPacket.byOutData+3, VerCardNo, 5);		// 카드 번호를 추출한다.
	memset(CardType, 0x00, sizeof(CardType));
	Util_Decompress(CPacket.byOutData+12, CardType, 2);		// 카드 유형 정보를 추출한다, 
	Util_HexToDecEndian(CPacket.byOutData+22, BALmax, 4,9);	// 총 충전 한도 를 추출한다.
	Util_HexToDecEndian(CPacket.byOutData+26, BALiep, 4,9);	// 잔액 정보를 추출한다.



	// Get Challenge  ( 카드 난수를 추출한다 )
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0x84;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x10;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	memset(RandomNumber, 0x00, sizeof(RandomNumber));
	Util_Decompress(CPacket.byOutData, RandomNumber, CPacket.Le);		// 카드 난수 정보를 추출함.

//	이전 거래 기록 정보를 여기에서 추출한다.
	memset(preTranType, 0x00, sizeof(preTranType));
	memset(preTranCount, 0x00, sizeof(preTranCount));
	memset(preTranPostMoney, 0x00, sizeof(preTranPostMoney));
	memset(preTranMoney, 0x00, sizeof(preTranMoney));

	// Read Record ( 마지막 저장 레코드를 읽어온다.) 
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xB2;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x34;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x0F;	
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90 || CPacket.SW == 0x6A83) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)							// APDU 길이 정보가 틀려서 길이정보를 새로 받는다.
		{
			CPacket.Le = CPacket.SW2;							// APDU 길이 정보를 수정해서 APDU명령을 새로 전송한다.
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{
//			strResult = "카드 충전 업무를 진행할 수 없습니다.";
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
//		strResult = "카드 충전 업무를 진행할 수 없습니다.";
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	if(CPacket.SW == 0x6A83)											// 이전 거래 정보가 존재하지 않는 다는 것을 의미함.
	{
		memset(preTranType, 0x30, sizeof(preTranType)-1);
		memset(preTranCount, 0x30, sizeof(preTranCount)-1);
		memset(preTranPostMoney, 0x30, sizeof(preTranPostMoney)-1);
		memset(preTranMoney, 0x30, sizeof(preTranMoney)-1);
	}
	else
	{
		Util_Decompress(CPacket.byOutData+2, preTranType, 1);				// 이전 거래 유형 정보를 추출한다.
		Util_HexToDecEndian(CPacket.byOutData+3, preTranCount, 2, 9);		// 이전 거래 Count 정보를 추출한다.
		Util_HexToDecEndian(CPacket.byOutData+5, preTranPostMoney, 4, 9);	// 이전 거래후 잔액 정보를 추출한다.
		Util_HexToDecEndian(CPacket.byOutData+9, preTranMoney, 4, 9);	    // 이전 거래 금액 정보를 추출한다.
	}



	for(int i=0;i<9; i++)							//   "00005000" 등의 정보를 "    5000" 로 변환한다.
	{
		if(BALmax[i] == 0x30) BALmax[i] = 0x20;
		else i = 9;
	}
	for(i=0;i<9; i++)								//   "00005000" 등의 정보를 "    5000" 로 변환한다.
	{
		if(BALiep[i] == 0x30) BALiep[i] = 0x20;
		else i = 9;
	}


	strResult.Format("%s,%s,%s,%s,%s,%s,%s,%s,%s", compCode			//  발급사코드 (6)
												, VerCardNo			//  카드 번호  (10)
												, RandomNumber		//  Session 생성용 카드 생성난수 (32)
												, preTranType		//	이전 거래 유형  (2)
												, preTranCount		//	이전 거래 Count (9)
												, preTranPostMoney	//	이전 거래후 잔액 (9)
												, preTranMoney		//  이전 거래 금액 (9)
												, BALmax			//  충전 최대한도 (9)
												, BALiep);			//  현재 잔액 (9)

	BYTE temp[256];
	memset(temp, 0x00, sizeof(temp));
	memcpy(temp, strResult.operator const char*(), strResult.GetLength());

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 충전 초기화 - 출력 ]");					//  출력값을 로그로 남긴다.
	Logging_Printh(TRUE, temp, strResult.GetLength());				//  
#endif	

	return strResult.AllocSysString();
}
/*

	본 함수가 수행되기 전에 반드시 ChargeInit() 함수가 항상 선행되어야 합니다.

     Get Data --> Create Session --> Read Record --> EP Lock --> Initialize IEP
	
    등의 순서로 APDU 명령을 전송한다. 

*/
BSTR CAnyQuitousCtrl::ChargeOne(LPCTSTR randomNum, LPCTSTR strSvr, LPCTSTR money, LPCTSTR PIN) // 서버 세션 난수, 서버 인증자, 충전 금액, PIN 번호 
{
	BYTE randNum[33];			// 서버 세션 난수 
	BYTE svrS[9];				// 서버 인증자 
	BYTE strMoney[11];			// 충전 금액 
	BYTE strPIN[9];				// PIN 번호
	int		nRet=0;
	CString strResult;

	BYTE tranCount[10];			//	 거래카운터
	BYTE tranMoney[10];			//   거래 금액 
	BYTE tranpreMoney[10];		//	 거래전 잔액
	BYTE RID[11];				//   RID  발급지역코드 (3) + 발급사코드 (6) + 옵션 (1) 
	
	BYTE PAN[21];				//	 계좌번호 
	BYTE AlgID[3];				//   알고리즘 번호 
	BYTE KeyVer[3];				//	 보충 Key 버전 
	BYTE CardRandom[17];		//   마이비카드 생성난수(16)
	BYTE S1[9];					//	 서명 
	BYTE preTranType[3];		//   이전 거래 유형 
	BYTE preTranCount[10];		//   이전 거래 Count
	BYTE preTranPostMoney[10];	//   이전 거래후 잔액 
	BYTE preTranMoney[10];		//	 이전 거래 금액 
	BYTE preTranS[9];			//   이전 거래 인증자 
	BYTE isLock[2];				//   Lock On/Off (?)


	memset(tranCount, 0x00, sizeof(tranCount));
	memset(tranMoney, 0x00, sizeof(tranMoney));
	memset(tranpreMoney, 0x00, sizeof(tranpreMoney));
	memset(RID, 0x00, sizeof(RID));
	memset(PAN, 0x00, sizeof(PAN));
	memset(AlgID, 0x00, sizeof(AlgID));
	memset(KeyVer, 0x00, sizeof(KeyVer));
	memset(CardRandom, 0x00, sizeof(CardRandom));
	memset(S1, 0x00, sizeof(S1));
	memset(preTranType, 0x00, sizeof(preTranType));
	memset(preTranCount, 0x00, sizeof(preTranCount));
	memset(preTranPostMoney, 0x00, sizeof(preTranPostMoney));
	memset(preTranMoney, 0x00, sizeof(preTranMoney));
	memset(preTranS, 0x00, sizeof(preTranS));
	memset(isLock, 0x00, sizeof(isLock));



#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE," [ 1차 충전 - 입력 ]");
#endif
/*	Logging_Printf(TRUE,"***** PSAM 발급 기관 ID *****");
	Logging_Printh(TRUE, PPpsam, 6);

	Logging_Printf(TRUE,"********** PSAM ID **********");
	Logging_Printh(TRUE, PSAMID, 8);

	Logging_Printf(TRUE,"****** PSAM 거래카운터 ******");
	Logging_Printh(TRUE, NTpsam, 9);

	Logging_Printf(TRUE,"******* 거 래  금 액  *******");
	Logging_Printh(TRUE, M, 10);

	Logging_Printf(TRUE,"******* PSAM 생성 사인*******");
	Logging_Printh(TRUE, S2, 8);

*/
	// Get Data
	// RID 값을 산출한다. ++c.s.w in 2008/12/18
	//
	memset(RID, 0x00, sizeof(RID));
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xCA;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x24;
	CPacket.Le		= 0x05;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)
		{
			CPacket.Le = CPacket.SW2;
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{
//			strResult = GetErrorString(CPacket.SW, 1);	// 구매 --> 충전으로 전환 blocked by c.s.w in 2009/1/21
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
//		strResult = GetErrorString(CPacket.SW, 1);		// 구매 --> 충전으로 전환 blocked by c.s.w in 2009/1/21
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	Util_Decompress(CPacket.byOutData, RID, 5);					// RID 값을 산출한다.

	// TODO: Add your dispatch handler code here
	// Create Session
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x8A;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x86;
	CPacket.Lc		= 0x14;
	CPacket.Le		= 0x00;
		
	CPacket.Case	= '3';

	memset(randNum, 0x00, sizeof(randNum));
	memset(svrS, 0x00, sizeof(svrS));

	memcpy(randNum, randomNum, sizeof(randNum) -1 );
	memcpy(svrS, strSvr, sizeof(svrS) -1 );

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"******* PSAM 생성 난수*******");
	Logging_Printh(TRUE, randNum, sizeof(randNum) -1);

	Logging_Printf(TRUE,"******* PSAM 생성 사인*******");
	Logging_Printh(TRUE, svrS, sizeof(svrS) -1);
#endif

	Util_Compress(randNum, CPacket.byInData, 32);
	Util_Compress(svrS, CPacket.byInData+16, 8);

	nRet = PCSC_Transmit(&CPacket);					// APDU : 908A008614 + random num(16) +  sign (4)
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}


	// Read Record 
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x04;
	CPacket.Command	= 0xB2;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x34;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x13;	
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90 || CPacket.SW == 0x6A83) 
		{
			;
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}



	Util_Decompress(CPacket.byOutData+2, preTranType, 1);				//   이전 거래 유형
	Util_HexToDecEndian(CPacket.byOutData+3, preTranCount, 2, 9);		//   이전 거래 Count
	Util_HexToDecEndian(CPacket.byOutData+5, preTranPostMoney, 4, 9);	//   이전 거래후 잔액 
	Util_HexToDecEndian(CPacket.byOutData+9, preTranMoney, 4, 9);		//   이전 거래 금액 
	Util_Decompress(CPacket.byOutData+15, preTranS, 4);					//	 이전 거래 인증자

	// EP Lock 
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x58;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x00;
		
	CPacket.Case	= '1';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			isLock[0] = '1';
		}
		else
		{

			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();

		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();

	}


	// Initialize IEP Info

	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x50;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x0C;
		
	CPacket.Case	= '3';
	
	memset(strMoney , 0x30, sizeof(strMoney));
	strMoney[10] = 0x00;
	memset(strPIN, 0x00, sizeof(strPIN));

	memcpy(strMoney+(10-strlen(money)), money, strlen(money)); //sizeof(strMoney) -1 );
	memcpy(strPIN, PIN , sizeof(strPIN)-1);
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"******* 충 전  금 액  *******");
	Logging_Printh(TRUE, strMoney, 10);							// 입력된 충전 금액 정보를 log로 저장한다.

	Logging_Printf(TRUE,"******** PIN NUMBER  ********");
	Logging_Printh(TRUE, strPIN, sizeof(strPIN) -1);			// 입력된 PIN 정보를 log로 저장한다.
#endif
	Util_DecToHex(strMoney, CPacket.byInData, 10, 4, 0);
	memcpy(CPacket.byInData+4, strPIN, 8);

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90)
		{
			;
		}
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();

	}

	

/*
	BYTE tranCount[10];			//	 거래카운터
	BYTE tranMoney[10];			//   거래 금액 
	BYTE tranpreMoney[10];		//	 거래전 잔액
	BYTE RID[11];				//   RID ???? 발급지역코드 (3) + 발급사코드 (6) + 옵션 (1) 
	
	BYTE PAN[21];				//	 계좌번호 
	BYTE AlgID[3];				//   알고리즘 번호 
	BYTE KeyVer[3];				//	 보충 Key 버전 
	BYTE S1[9];					//	 서명 
	BYTE preTranType[3];		//   이전 거래 유형 
	BYTE preTranCount[10];		//   이전 거래 Count
	BYTE preTranPostMoney[10];	//   이전 거래후 잔액 
	BYTE preTranMoney[10];		//	 이전 거래 금액 
	BYTE preTranS[9];			//   이전 거래 인증자 
	BYTE isLock[2];				//   Lock On/Off (?)

*/

	Util_HexToDecEndian(CPacket.byOutData+2, tranCount, 2, 9);				// 거래 카운터 
	memcpy(tranMoney, strMoney+1, 9);										// 거래 금액 
	Util_HexToDecEndian(CPacket.byOutData+20, tranpreMoney, 4,9);			// 거래전 잔액 
	Util_Decompress(CPacket.byOutData+24, PAN, 10);							// PAN
	Util_Decompress(CPacket.byOutData, AlgID, 1);							// 알고리즘 ID
	Util_Decompress(CPacket.byOutData+1, KeyVer, 1);						// 키버전 
	Util_Decompress(CPacket.byOutData+4, CardRandom, 8);					// 마이비 카드 생성 난수 
	Util_Decompress(CPacket.byOutData+34, S1, 4);							// S1
	strResult.Format("%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s", tranCount	// 거래 카운터(9)  
												   , tranMoney //tranMoney			// 거래 금액(9)	
												   , tranpreMoney					// 거래전 잔액(9)	
												   , RID							// RID (10)
												   , CardType						// 카드종류(4)
												   , PAN							// PAN(20)
												   , AlgID							// 알고리즘 ID (2)
												   , KeyVer							// 보충 Key버전 (2)
												   , CardRandom						// 마이비카드 생성난수 (16)
												   , S1								// S1 (8)
												   , preTranType					// 이전거래유형 (2)
												   , preTranCount					// 이전거래카운터(9)
												   , preTranPostMoney				// 이전거래후 잔액 (9)
												   , preTranMoney					// 이전 거래금액 (9)
												   , preTranS						// 이전 거래기록인증자(8)
												   , isLock);						// Lock On/Off(1)

	int nLength = strResult.GetLength();

	char temp[200];
	memset(temp, 0x00, sizeof(temp));
	memcpy(temp, strResult.operator const char*(), nLength);

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE," [ 1차 충전 - 출력 ]");
	Logging_Printh(TRUE, temp, nLength);
#endif

	return strResult.AllocSysString();
}
/*

	본 함수가 수행되기 전에 반드시 ChargeOne() 함수가 항상 선행되어야 합니다.

     Load IEP --> EP UnLock 
	
    등의 순서로 APDU 명령을 전송한다.

*/
BSTR CAnyQuitousCtrl::ChargeTwo(LPCTSTR strR, LPCTSTR strS2) // PSAM 생성난수 (16), PSAM 생성 사인(8)
{
	BYTE strRand[17];
	BYTE strtempS[9];
	CString strResult;
	int	 nRet;


#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE," [ 2차 충전 - 입력 ]");
#endif

	// TODO: Add your dispatch handler code here
	// Load IEP Command 
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x52;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x0C;
		
	CPacket.Case	= '3';
	
	memset(strRand, 0x00, sizeof(strRand));
	memset(strtempS, 0x00, sizeof(strtempS));

	memcpy(strRand, strR, sizeof(strRand)-1);
	memcpy(strtempS, strS2, sizeof(strtempS)-1);

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"******* PSAM 생성 난수*******");
	Logging_Printh(TRUE, strRand, sizeof(strRand) -1);

	Logging_Printf(TRUE,"******* PSAM 생성 사인*******");
	Logging_Printh(TRUE, strtempS, sizeof(strtempS) -1);
#endif

	Util_Compress(strRand, CPacket.byInData, sizeof(strRand)-1);
	Util_Compress(strtempS, CPacket.byInData+8, sizeof(strtempS)-1);


	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90)
		{
			;
		}
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	// EP UnLock
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5A;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x00;
		
	CPacket.Case	= '1';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90)
		{
			;
		}
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
				strResult = GetErrorString(CPacket.SW, 0);
				return strResult.AllocSysString();
			}
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 0);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 0);
		return strResult.AllocSysString();
	}

	strResult = "충전 완료 하였습니다.";

	return strResult.AllocSysString();
}
/*

	본 함수는 사용되지 않습니다.

*/
BSTR CAnyQuitousCtrl::ChargeComplete() 
{
	CString strResult;
	// TODO: Add your dispatch handler code here

	return strResult.AllocSysString();
}
/*

	IC 카드가 EP Lock이 되면 불특정 시점에서
	UnLock을 해준다. 

*/
BSTR CAnyQuitousCtrl::ReleaseLock() 
{
	int nRet;
	CString strResult;



	// TODO: Add your dispatch handler code here
	// EP UnLock
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5A;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x00;
	CPacket.Le		= 0x00;
		
	CPacket.Case	= '1';

	nRet = PCSC_Transmit(&CPacket);
	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90)     // 정상처리 된 후 반환됩니다.
		{
			strResult = "카드 Locking을 해제 하였습니다.";
			return strResult.AllocSysString();
		}
		else
		{
			strResult = GetErrorString(0x0002, 0);						// 비정상 처리 된 후 오류 정보를 반환합니다.
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(0x0002, 0);
		return strResult.AllocSysString();
	}
	return strResult.AllocSysString();
}
/*
	구매는 PurchaseInit() --> PurchaseOne() --> PurchaseComplete() 
	처럼 3단계로 나누어 집니다. 
	본 함 수에서는 
	
	IC 카드 PowerOn --> Select File --> Get Data --> Initialize IEP

    등의 순서로 APDU 명령을 전송한다.

*/

BSTR CAnyQuitousCtrl::PurchaseInit() 
{
	CString strResult;
	if(DriverFind()==FALSE)
	{
		strResult = GetErrorString(0x0001, 0);
		return strResult.AllocSysString();
	}
	// TODO: Add your dispatch handler code here

	int nRet;
	char	buf_ATR[MAX_RESPONSE] = {0x00, };
	char	buf_RTN[32] = {0x00, };
	
	BYTE	compCode[7];		// 발급사 코드 (6)
//	BYTE	ver[4];				// 버전 정보 (3)
	BYTE	VerCardNo[11];		// 카드 번호 (8)
	BYTE	NTcounter[10];		// 거래카운트(9)
	BYTE	BAL[10];			// 거래전금액(9)
	BYTE	AlgID[3];			// 알고리즘버전(3)
	BYTE	KeyVer[3];			// 키버전(3)
	BYTE	RandomNumber[17];	// 카드생성난수 (16)
	BYTE	S1[9];				// S1 (8)
	BYTE	RID[11];			//   RID 발급지역코드 (3) + 발급사코드 (6) + 옵션 (1) 


#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 구매 초기화 - 시작 ]");
#endif
	// TODO: Add your dispatch handler code here
	// IC PowerOn
	nRet = PCSC_ICPowerOn(buf_ATR, buf_RTN);
	if (nRet != 1)
	{
//		strResult = "IC 카드를 컴퓨터에 삽입해 주세요.";
		strResult = GetErrorString(0x0001, 1);
		return strResult.AllocSysString();
	}


	//Real Applet 파일을 선택한다.
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xA4;
	CPacket.P1		= 0x04;
	CPacket.P2		= 0x00;
//	CPacket.Lc		= 0x05;
	CPacket.Lc		= 0x07;
		
	CPacket.Case	= '3';

	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x20", CPacket.Lc);
//	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10", CPacket.Lc);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	

		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			// Read IEP  정보를 읽어 보고 정보 추출이 되면 real 카드임.
			memset(&CPacket, 0x00, sizeof(CARDPACKET));

			CPacket.Class	= 0x90;
			CPacket.Command	= 0x5E;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= 0x25;
				
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);


			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
					;
				}
				else if(CPacket.SW == 0x6982)
				{
//					테스트 Applet 파일을 선택한다.
					memset(&CPacket, 0x00, sizeof(CARDPACKET));

					CPacket.Class	= 0x00;
					CPacket.Command	= 0xA4;
					CPacket.P1		= 0x04;
					CPacket.P2		= 0x00;
				//	CPacket.Lc		= 0x05;
					CPacket.Lc		= 0x07;
						
					CPacket.Case	= '3';

					memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

					nRet = PCSC_Transmit(&CPacket);
			
					if(nRet == DLL_SUCCESS)
					{
						if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
						{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
							Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");
#endif
						}
						else
						{	
//							strResult = GetErrorString(CPacket.SW, 0);		// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
							strResult = GetErrorString(CPacket.SW, 1);

							return strResult.AllocSysString();
						}	
					}
					else
					{
//						strResult = GetErrorString(CPacket.SW, 0);			// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
						strResult = GetErrorString(CPacket.SW, 1);

						return strResult.AllocSysString();
					}
				}
				else
				{	
//					strResult = GetErrorString(CPacket.SW, 0);				// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
					strResult = GetErrorString(CPacket.SW, 1);

					return strResult.AllocSysString();
				}	
			}
			else
			{
//				strResult = GetErrorString(CPacket.SW, 0);					// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
				strResult = GetErrorString(CPacket.SW, 1);

				return strResult.AllocSysString();
			}
		}
		else
		{
//			strResult = "이카드는 충전을 할 수 없습니다.";
//			테스트 카드를 선택한다.
				
			memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

			nRet = PCSC_Transmit(&CPacket);
	
			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
					Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");	
#endif
				}
				else
				{	
//					strResult = GetErrorString(CPacket.SW, 0);				// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
					strResult = GetErrorString(CPacket.SW, 1);

					return strResult.AllocSysString();
				}	
			}
			else
			{
//				strResult = GetErrorString(CPacket.SW, 0);				// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
				strResult = GetErrorString(CPacket.SW, 1);

				return strResult.AllocSysString();
			}
		}

	}
	else
	{
//			strResult = "이카드는 충전을 할 수 없습니다.";
//			strResult = GetErrorString(CPacket.SW, 0);				// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
			strResult = GetErrorString(CPacket.SW, 1);

			return strResult.AllocSysString();

	}

	// Get Data
	// RID 값을 산출한다. ++c.s.w in 2008/11/25
	//
	memset(RID, 0x00, sizeof(RID));
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xCA;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x24;
	CPacket.Le		= 0x05;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)
		{
			CPacket.Le = CPacket.SW2;
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{

			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
	}
	else
	{

		strResult = GetErrorString(CPacket.SW, 1);
		return strResult.AllocSysString();
	}

	Util_Decompress(CPacket.byOutData, RID, 5);



	// Initialize IEP Command ( Initialize for Purchase - 구매거래 초기화 )
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x50;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x1C;
		
	CPacket.Case	= '1';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
//				strResult = GetErrorString(CPacket.SW, 0);					// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
				strResult = GetErrorString(CPacket.SW, 1);
				return strResult.AllocSysString();
			}
		}			
		else if(CPacket.SW1 == 0x63)
		{
//			strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", CPacket.SW2-0xC0);
//			strResult = GetErrorString(CPacket.SW, 0);					// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
		else
		{
//			strResult = GetErrorString(CPacket.SW, 0);					// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
	}
	else
	{
//		strResult = GetErrorString(CPacket.SW, 0);
//		strResult = GetErrorString(CPacket.SW, 0);					// 0 --> 1 로 변경 ++ c.s.w in 2009/1/21
		strResult = GetErrorString(CPacket.SW, 1);

		return strResult.AllocSysString();
	}

	memset(compCode, 0x00, sizeof(compCode));			
//	memset(ver, 0x30, sizeof(ver));
	memset(VerCardNo, 0x00, sizeof(VerCardNo));
	memset(NTcounter, 0x00, sizeof(NTcounter));
	memset(BAL, 0x00, sizeof(BAL));
	memset(AlgID, 0x00, sizeof(AlgID));
	memset(KeyVer, 0x00, sizeof(KeyVer));
	memset(RandomNumber, 0x00, sizeof(RandomNumber));
	memset(S1, 0x00, sizeof(S1));

	Util_Decompress(CPacket.byOutData+12, compCode, 3);
//	ver[3] = 0x00;
//	Util_Decompress(CPacket.byOutData+15, ver+1, 1);
	Util_Decompress(CPacket.byOutData+15, VerCardNo, 5);
	Util_HexToDecEndian(CPacket.byOutData+2, NTcounter, 2, 9);
	Util_HexToDecEndian(CPacket.byOutData+20, BAL, 4,9);
	Util_Decompress(CPacket.byOutData, AlgID, 1);
	Util_Decompress(CPacket.byOutData+1, KeyVer, 1);
	Util_Decompress(CPacket.byOutData+4, RandomNumber, 8);
	Util_Decompress(CPacket.byOutData+24, S1, 4);



	strResult.Format("%s,%s,%s,%s,%s,%s,%s,%s,%s",  compCode,		// 발급사 코드 (6)
												 VerCardNo,			// 카드번호	(10)	
												 NTcounter,			// 거래카운트 (9)
												 BAL,				// 거래전금액 (9)
												 AlgID,				// 알고리즘 ID (2)
												 KeyVer,			// 키버전 (2)
												 RandomNumber,		// 카드생성난수 (16)
												 S1,				// S1 (8)
												 RID);				// RID (10)

	BYTE temp[100];
	memset(temp, 0x00, sizeof(temp));
	memcpy(temp, strResult.operator const char*(), strResult.GetLength());
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 구매 초기화 - 출력 ]");
	Logging_Printh(TRUE, temp, strResult.GetLength());
#endif

	return strResult.AllocSysString();
}
/*

	본 함수가 수행되기 전에 반드시 PurchaseInit() 함수가 항상 선행되어야 합니다.

     Purchase IEP
	
    등의 순서로 APDU 명령을 전송한다. 

*/
//                                  PSAM 발급기관 ID ,        PSAM ID , PSAM 거래 카운터,  구매 금액   ,  PSAM에서 생성한 사인 
BSTR CAnyQuitousCtrl::PurchaseOne(LPCTSTR strPPpsam, LPCTSTR strPSAMID, LPCTSTR strNTpsam, LPCTSTR strMoney, LPCTSTR strS2) 
{
	CString strResult;
	// TODO: Add your dispatch handler code here
	int nRet;
	BYTE	PPpsam[7];		// PSAM 발급기관 ID
	BYTE	PSAMID[9];		// PSAM ID
	BYTE	NTpsam[11];		// PSAM 거래 카운터
	BYTE	M[11];			// 거래금액
	BYTE	S2[9];			// PSAM에서 생성한 사인 


	memset(PPpsam, 0x00, sizeof(PPpsam));
	memset(PSAMID, 0x00, sizeof(PSAMID));
	memset(NTpsam, 0x00, sizeof(NTpsam));
	memset(S2, 0x00, sizeof(S2));


	memset(M , 0x30, sizeof(M));
	M[10] = 0x00;

	memcpy(M+(10-strlen(strMoney)), strMoney, strlen(strMoney)); 
	memcpy(PPpsam, strPPpsam, strlen(strPPpsam));
	memcpy(PSAMID, strPSAMID, strlen(strPSAMID));
	memcpy(NTpsam, strNTpsam, strlen(strNTpsam));
	memcpy(S2, strS2, strlen(strS2));

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 1차 구매 - 입력 ]");
	Logging_Printf(TRUE,"***** PSAM 발급 기관 ID *****");
	Logging_Printh(TRUE, PPpsam, 6);

	Logging_Printf(TRUE,"********** PSAM ID **********");
	Logging_Printh(TRUE, PSAMID, 8);

	Logging_Printf(TRUE,"****** PSAM 거래카운터 ******");
	Logging_Printh(TRUE, NTpsam, 10);

	Logging_Printf(TRUE,"******* 거 래  금 액  *******");
	Logging_Printh(TRUE, M, 10);

	Logging_Printf(TRUE,"******* PSAM 생성 사인*******");
	Logging_Printh(TRUE, S2, 8);
#endif

	
	int nPPpsam = strlen(strPPpsam);
	int nPSAMID = strlen(strPSAMID);
	int nNTpsam = strlen(strNTpsam);
	int nS2 = strlen(strS2);


	if( (nPPpsam != 6) ||
		(nPSAMID != 8) ||
		(nNTpsam != 10) ||
		(nS2 != 8))
	{

//		strResult = "Parameter 크기가 다릅니다.";
		strResult = GetErrorString(0x0003, 1);
		return strResult.AllocSysString();
	}
	if(memcmp(M, "0000000000", 10) == 0)
	{
//		strResult = "구매금액이 0원 입니다.";
		strResult = GetErrorString(0x0004, 1);
		return strResult.AllocSysString();
	}

	// Purchase IEP Command ( 첫번째 구매거래 )
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x54;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x13;
		
	CPacket.Case	= '3';

/*
	BYTE	PPpsam[7];		// PSAM 발급기관 ID
	BYTE	PSAMID[9];		// PSAM ID
	BYTE	NTpsam[10];		// PSAM 거래 카운터
	BYTE	M[11];			// 거래금액
	BYTE	S2[9];			// PSAM에서 생성한 사인 
*/

	Util_Compress(PPpsam, CPacket.byInData, 6);
	Util_Compress(PSAMID, CPacket.byInData+3, 8);
	Util_DecToHex(NTpsam, CPacket.byInData+7, 10, 4, 0); 
	Util_DecToHex(M, CPacket.byInData+11, 10, 4, 0);
	Util_Compress(S2, CPacket.byInData+15, 8);



	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
				strResult = GetErrorString(CPacket.SW, 1);
				return strResult.AllocSysString();
			}
		}			
		else if(CPacket.SW1 == 0x63)
		{
	//		strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", CPacket.SW2-0xC0);
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 1);
		return strResult.AllocSysString();
	}

	BYTE strRMoney[10];
	BYTE S3[9];
	
	memset(strRMoney, 0x00, sizeof(strRMoney));
	memset(S3, 0x00, sizeof(S3));

	memcpy(strRMoney, M+1, 9);
	Util_Decompress(CPacket.byOutData, S3, 4);


	strResult.Format("%s,%s", strRMoney, S3);				// 사용자 입력 구매 금액(9), IC 카드에서 출력한 인증자값 (8)

	BYTE temp[100];
	memset(temp, 0x00, sizeof(temp));
	memcpy(temp, strResult.operator const char*(), strResult.GetLength());

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 1차 구매 - 출력 ]");
	Logging_Printh(TRUE, temp, strResult.GetLength());
#endif
	
	return strResult.AllocSysString();
}
/*

	본 함수가 수행되기 전에 반드시 PurchaseOne() 함수가 항상 선행되어야 합니다.

     Purchase IEP
	
    등의 순서로 APDU 명령을 전송한다. 

*/
//											서명날짜  ,    서명값 
BSTR CAnyQuitousCtrl::PurchaseComplete(LPCTSTR strDate, LPCTSTR strS2) 
{
	CString strResult;
	// TODO: Add your dispatch handler code here
	int		nRet;
	BYTE	Date[9];
	BYTE	S2[9];
	BYTE	BALiep[10];	


	memset(Date, 0x00, sizeof(Date));
	memset(S2, 0x00, sizeof(S2));

	memcpy(Date, strDate, strlen(strDate));
	memcpy(S2, strS2, strlen(strS2));

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 구매 완료 - 입력 ]");
	Logging_Printf(TRUE,"********* 구매 날짜 *********");
	Logging_Printh(TRUE, Date, 8);

	Logging_Printf(TRUE,"************ S 2 ************");
	Logging_Printh(TRUE, S2, 8);
#endif

	int nDate = strlen(strDate);
	int nS2 = strlen(strS2);

	if((nDate != 8) ||			//   입력 데이타 길이가 정확한지 비교합니다.
		(nS2 != 8))				//   
	{
		//"입력 날짜 또는 서명값 크기가 틀립니다.";
		strResult = GetErrorString(0x0005,1);
		return strResult.AllocSysString();
	}

	// Purchase IEP Command ( 구매거래 완료 )
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x54;
	CPacket.P1		= 0x03;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x08;
		
	CPacket.Case	= '3';

	Util_Compress(Date, CPacket.byInData, 8);
	Util_Compress(S2, CPacket.byInData+4, 8);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if(CPacket.SW == 0x9000)
		{
//			strResult = "정상적으로 구매하였습니다.";
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
			Logging_Printf(TRUE,"[ 구매 거래 정상 완료  ]");
#endif
		}
		else if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
			strResult = GetErrorString(CPacket.SW, 1);
				return strResult.AllocSysString();
			}
		}			
		else if(CPacket.SW1 == 0x63)
		{
//			strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", CPacket.SW2-0xC0);
			GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 1);
		return strResult.AllocSysString();
	}

	



	// Read Balance
	memset(BALiep, 0x00, sizeof(BALiep));
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5C;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Le		= 0x04;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)
		{
			CPacket.Le = CPacket.SW2;
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 1);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 1);
		return strResult.AllocSysString();
	}

	Util_HexToDecEndian(CPacket.byOutData, BALiep, 4,9);	// 잔액 정보를 추출한다.

	for(int i=0;i<9; i++)								//   "00005000" 등의 정보를 "    5000" 로 변환한다.
	{
		if(BALiep[i] == 0x30) BALiep[i] = 0x20;
		else i = 9;
	}
	
	strResult.Format("%s", BALiep);





	return strResult.AllocSysString();
}
/*
	복구는  RecoveryInit() --> RecoveryCompletion() 
	처럼 2단계로 나누어 집니다. 
	본 함 수에서는 
	
	IC 카드 PowerOn --> Select File --> Initialize IEP

    등의 순서로 APDU 명령을 전송한다.

*/
BSTR CAnyQuitousCtrl::RecoveryInit() 
{
	CString strResult;
	if(DriverFind()==FALSE)
	{
		strResult = GetErrorString(0x0001, 0);
		return strResult.AllocSysString();
	}
	// TODO: Add your dispatch handler code here
	int nRet;
	char	buf_ATR[MAX_RESPONSE] = {0x00, };
	char	buf_RTN[32] = {0x00, };
	
	BYTE	compCode[7];		// 발급사 코드 (6)
	BYTE	VerCardNo[11];		// 카드 번호 (10)
	BYTE	NTcounter[10];		// 거래카운트(9)
	BYTE	preM[10];			// 거래금액 (9)
	BYTE	BAL[10];			// 거래전잔액(9)
	BYTE	AlgID[3];			// 알고리즘버전(3)
	BYTE	KeyVer[3];			// 키버전(3)
	BYTE	RandomNumber[17];	// 카드생성난수 (16)
	BYTE	S1[9];				// S1 (8)

	BYTE	NTiep_log[10];		// 전 거래의 IEP 거래 Counter(9)
	BYTE	MTOTiep_log[10];	// 전 거래의 총 구매금액(9)
	BYTE	PSAMlog[9];			// 전 거래의 PSAM ID(8)
	BYTE	NTpsam_log[11];		// 전 거래의 PSAM 거래 Counter(10)
	BYTE	Mlog[10];			// 전 거래의 구매금액(9)

//	BYTE	TRTlpt[3];			// 거래 유형(2)
	BYTE	NTiep_lpt[10];		// 전자화폐 거래 일련번호(9)
	BYTE	NTpsam_lpt[11];		// PSAM 거래 일련번호(10)
	BYTE	MTOTpsam_lpt[10];	// 거래 총액 (Mlog)

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 조작오류/에러복구 - 시작 ]");
#endif


	// TODO: Add your dispatch handler code here
	// IC PowerOn
	nRet = PCSC_ICPowerOn(buf_ATR, buf_RTN);
	if (nRet != 1)
	{   
//		strResult = "IC 카드를 컴퓨터에 삽입해 주세요.";
		GetErrorString(0x0001, 2);
		return strResult.AllocSysString();
	}


	// Applet 파일을 선택한다.
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xA4;
	CPacket.P1		= 0x04;
	CPacket.P2		= 0x00;
//	CPacket.Lc		= 0x05;
	CPacket.Lc		= 0x07;
		
	CPacket.Case	= '3';

	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x20", CPacket.Lc);
//	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10", CPacket.Lc);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			memset(&CPacket, 0x00, sizeof(CARDPACKET));

			CPacket.Class	= 0x90;
			CPacket.Command	= 0x5E;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= 0x25;
				
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);


			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
					;
				}
				else if(CPacket.SW == 0x6982)
				{

					memset(&CPacket, 0x00, sizeof(CARDPACKET));

					CPacket.Class	= 0x00;
					CPacket.Command	= 0xA4;
					CPacket.P1		= 0x04;
					CPacket.P2		= 0x00;
				//	CPacket.Lc		= 0x05;
					CPacket.Lc		= 0x07;
						
					CPacket.Case	= '3';

					memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

					nRet = PCSC_Transmit(&CPacket);
			
					if(nRet == DLL_SUCCESS)
					{
						if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
						{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
							Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");
#endif
						}
						else
						{	
//							strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
							strResult = GetErrorString(CPacket.SW, 2);

							return strResult.AllocSysString();
						}	
					}
					else
					{
//						strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
						strResult = GetErrorString(CPacket.SW, 2);
						return strResult.AllocSysString();
					}
				}
				else
				{	
//					strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
					strResult = GetErrorString(CPacket.SW, 2);
					return strResult.AllocSysString();
				}	
			}
			else
			{
//				strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
				strResult = GetErrorString(CPacket.SW, 2);
				return strResult.AllocSysString();
			}

		}
		else
		{
//			strResult = "이카드는 충전을 할 수 없습니다.";
//			테스트 카드를 선택한다.
				
			memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

			nRet = PCSC_Transmit(&CPacket);
	
			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
					Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");
#endif
				}
				else
				{	
//					strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
					strResult = GetErrorString(CPacket.SW, 2);

					return strResult.AllocSysString();
				}	
			}
			else
			{
//				strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
				strResult = GetErrorString(CPacket.SW, 2);

				return strResult.AllocSysString();
			}
		}
	}
	else
	{
//			strResult = "이카드는 충전을 할 수 없습니다.";
//			strResult = GetErrorString(CPacket.SW, 0);
//			strResult = GetErrorString(CPacket.SW, 0);	0 --> 2로 변경 ++c.s.w in 2009/1/21
			strResult = GetErrorString(CPacket.SW, 2);

			return strResult.AllocSysString();

	}
/*
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xA4;
	CPacket.P1		= 0x04;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x05;
		
	CPacket.Case	= '3';

	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10", CPacket.Lc);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			;
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();
		}
	}
	else
	{
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();

	}
*/
	// Initialize IEP Command ( Initialize for Purchase - 취소거래 초기화 )
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x50;
	CPacket.P1		= 0x02;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x2E;
		
	CPacket.Case	= '1';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
//				strResult = "카드 구매 업무를 진행할 수 없습니다.";
				strResult = GetErrorString(CPacket.SW, 2);
				return strResult.AllocSysString();
			}
		}			
		else if(CPacket.SW1 == 0x63)
		{
//			strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", CPacket.SW2-0xC0);
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();
		}
		else
		{
//			strResult = "조작오류/에러 복구 업무를 진행할 수 없습니다.";
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();
		}
	}
	else
	{
//		strResult = "조작오류/에러 복구 업무를 진행할 수 없습니다.";
		strResult = GetErrorString(CPacket.SW, 2);
		return strResult.AllocSysString();
	}
/*
	BYTE	compCode[7];		// 발급사 코드 (6)
	BYTE	VerCardNo[11];		// 카드 번호 (10)
	BYTE	NTcounter[10];		// 거래카운트(9)
	BYTE	preM[10];			// 거래금액 (9)
	BYTE	BAL[10];			// 거래전잔액(9)
	BYTE	AlgID[3];			// 알고리즘버전(3)
	BYTE	KeyVer[3];			// 키버전(3)
	BYTE	RandomNumber[17];	// 카드생성난수 (16)
	BYTE	S1[9];				// S1 (8)

	BYTE	NTiep_log[10];		// 전 거래의 IEP 거래 Counter(9)
	BYTE	MTOTiep_log[10];	// 전 거래의 총 구매금액(9)
	BYTE	PSAMlog[9];			// 전 거래의 PSAM ID(8)
	BYTE	NTpsam_log[10];		// 전 거래의 PSAM 거래 Counter(9)
	BYTE	Mlog[10];			// 전 거래의 구매금액(9)

	BYTE	NTiep_lpt[10];		// 전자화폐 거래 일련번호(9)
	BYTE	NTpsam_lpt[10];		// PSAM 거래 일련번호(9)
	BYTE	MTOTpsam_lpt[10];	// 거래 총액 (Mlog)

*/
	memset(compCode, 0x00, sizeof(compCode));			
	memset(VerCardNo, 0x00, sizeof(VerCardNo));
	memset(NTcounter, 0x00, sizeof(NTcounter));
	memset(preM, 0x00, sizeof(preM));
	
	memset(BAL, 0x00, sizeof(BAL));
	memset(AlgID, 0x00, sizeof(AlgID));
	memset(KeyVer, 0x00, sizeof(KeyVer));
	memset(RandomNumber, 0x00, sizeof(RandomNumber));
	memset(S1, 0x00, sizeof(S1));

	memset(NTiep_log,0x00, sizeof(NTiep_log));
	memset(MTOTiep_log,0x00, sizeof(MTOTiep_log));
	memset(PSAMlog,0x00, sizeof(PSAMlog));
	memset(NTpsam_log,0x00, sizeof(NTpsam_log));
	memset(Mlog,0x00, sizeof(Mlog));

	memset(NTiep_lpt,0x00, sizeof(NTiep_lpt));
	memset(NTpsam_lpt,0x00, sizeof(NTpsam_lpt));
	memset(MTOTpsam_lpt,0x00, sizeof(MTOTpsam_lpt));



	Util_Decompress(CPacket.byOutData+12, compCode, 3);
	Util_Decompress(CPacket.byOutData+15, VerCardNo, 5);
	Util_HexToDecEndian(CPacket.byOutData+2, NTcounter, 2, 9);
	Util_HexToDecEndian(CPacket.byOutData+20, BAL, 4,9);
	Util_Decompress(CPacket.byOutData, AlgID, 1);
	Util_Decompress(CPacket.byOutData+1, KeyVer, 1);
	Util_Decompress(CPacket.byOutData+4, RandomNumber, 8);
	Util_Decompress(CPacket.byOutData+42, S1, 4);
//	Util_Decompress(CPacket.byOutData+24, NTiep_log, 2);
	Util_HexToDecEndian(CPacket.byOutData+24, NTiep_log, 2, 9);
	Util_HexToDecEndian(CPacket.byOutData+26, MTOTiep_log, 4,9);
	Util_Decompress(CPacket.byOutData+30, PSAMlog, 4);
	Util_HexToDecEndian(CPacket.byOutData+34, NTpsam_log, 4,10);
	Util_HexToDecEndian(CPacket.byOutData+38, Mlog, 4,9);

	Util_HexToDecEndian(CPacket.byOutData+38, MTOTpsam_lpt, 4,9);
	memcpy(preM, Mlog, sizeof(Mlog));
	memcpy(NTiep_lpt, NTiep_log, sizeof(NTiep_log));
	memcpy(NTpsam_lpt, NTpsam_log, sizeof(NTpsam_log));

	strResult.Format("%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s",  compCode,		// 발급사 코드(6)
																		 VerCardNo,		// 카드번호 (10)	
																		 NTcounter,		// 거래카운터(9)	
																		 preM,			// 거래금액 (9)	
																		 BAL,			// 거래전 잔액(9)
																		 AlgID,			// 알고리즘 번호(3)
																		 KeyVer,		// 보충 Key버전 (2)
																		 RandomNumber,	// 카드생성난수(9)
																		 S1,			// S1(8)
																		 NTiep_log,		// 전 거래의 IEP 거래 카운터(9)
																		 MTOTiep_log,	// 전 거래의 총 구매금액 (9)
																		 PSAMlog,		// 전 거래의 PSAM ID (8)
																		 NTpsam_log,	// 전 거래의 PSAM 거래 Counter(10)
																		 Mlog,			// 전 거래의 구매금액 (9)
																		 NTiep_lpt,		// 전자화폐 거래 일련 번호 (9)
																		 NTpsam_lpt,	// PSAM 거래 일련 번호 (10)
																		 MTOTpsam_lpt);	// 거래 총액 (9 - Mlog) 
												 

	BYTE temp[256];
	memset(temp, 0x00, sizeof(temp));
	memcpy(temp, strResult.operator const char*(), strResult.GetLength());

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 조작오류/에러복구 초기화 - 출력 ]");
	Logging_Printh(TRUE, temp, strResult.GetLength());
#endif

	return strResult.AllocSysString();
}
/*

	본 함수가 수행되기 전에 반드시 RecoveryInit() 함수가 항상 선행되어야 합니다.

     Cancellation IEP
	
    등의 순서로 APDU 명령을 전송한다. 

*/
//										PSAM 거래 카운터,	PSAM 거래 유형    , 거래 날짜     , PSAM에서 생성한 사인 				
BSTR CAnyQuitousCtrl::RecoveryCompletion(LPCTSTR strNTpsam, LPCTSTR strTRTpsam, LPCTSTR strDate, LPCTSTR strS2) 
{
	CString strResult;
	// TODO: Add your dispatch handler code here
	int		nRet;
	BYTE	NTpsam[11];		// PSAM 거래 카운터 (9)
	BYTE	TRTpsam[3];		// PSAM 거래 유형   (2)
	BYTE	Date[9];		// 거래 날짜 
	BYTE	S2[9];			// PSAM에서 생성한 사인 
	BYTE	BALiep[10];		// ++ c.s.w in 2009/1/30


	memset(NTpsam, 0x00, sizeof(NTpsam));
	memset(TRTpsam, 0x00, sizeof(TRTpsam));
	memset(Date, 0x00, sizeof(Date));
	memset(S2, 0x00, sizeof(S2));

	memcpy(NTpsam, strNTpsam, strlen(strNTpsam));
	memcpy(TRTpsam, strTRTpsam, strlen(strTRTpsam));
	memcpy(Date, strDate, strlen(strDate));
	memcpy(S2, strS2, strlen(strS2));


#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Printf(TRUE,"[ 조작오류/에러복구 완료 - 입력 ]");
	Logging_Printf(TRUE,"****** PSAM 거래카운터 ******");
	Logging_Printh(TRUE, NTpsam, 10);

	Logging_Printf(TRUE,"******* PSAM 거래유형 *******");
	Logging_Printh(TRUE, TRTpsam, 2);

	Logging_Printf(TRUE,"******* 거 래  날  짜  *******");
	Logging_Printh(TRUE, Date, 8);

	Logging_Printf(TRUE,"******* PSAM 생성 사인*******");
	Logging_Printh(TRUE, S2, 8);
#endif


	// Cancellation IEP Command 
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x52;
	CPacket.P1		= 0x01;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x0D;
		
	CPacket.Case	= '3';

	Util_DecToHex(NTpsam, CPacket.byInData, 10, 4, 0); 
	Util_Compress(TRTpsam, CPacket.byInData+4, 2);
	Util_Compress(Date, CPacket.byInData+5, 8);
	Util_Compress(S2, CPacket.byInData+9, 8);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if(CPacket.SW == 0x9000)
		{
			strResult = "조작오류/에러복구  정상적으로 완료하였습니다.";		// 정상 완료시 문구 반환 	
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
			Logging_Printf(TRUE,"[ 조작오류/에러복구 정상 완료 ]");				// 정상 완료시 로그에 저장함.
#endif
		}
		else if (CPacket.SW1 == 0x61) 
		{
			// Get Response
			CPacket.Class	= 0x00;
			CPacket.Command	= 0xC0;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= CPacket.SW2;
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);
			if (nRet != DLL_SUCCESS)
			{
//				strResult = "카드 구매 업무를 진행할 수 없습니다.";
				strResult = GetErrorString(CPacket.SW, 2);
				return strResult.AllocSysString();
			}
		}			
		else if(CPacket.SW1 == 0x63)
		{
//			strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", CPacket.SW2-0xC0);
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();
		}
		else
		{
//			strResult = "카드 구매 업무를 진행할 수 없습니다.";
			strResult = GetErrorString(CPacket.SW, 2);
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
			Logging_Printf(TRUE,"[ 조작오류/에러복구 비정상 완료 ]");
#endif
			return strResult.AllocSysString();
		}
	}
	else
	{
//		strResult = "카드 구매 업무를 진행할 수 없습니다.";
		strResult = GetErrorString(CPacket.SW, 2);
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
		Logging_Printf(TRUE,"[ 조작오류/에러복구 비정상 완료 ]");
#endif
		return strResult.AllocSysString();
	}

	// Read Balance  ++ c.s.w in 2009/1/30
	memset(BALiep, 0x00, sizeof(BALiep));
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5C;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Le		= 0x04;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)
		{
			CPacket.Le = CPacket.SW2;
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 2);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 2);
		return strResult.AllocSysString();
	}

	Util_HexToDecEndian(CPacket.byOutData, BALiep, 4,9);	// 잔액 정보를 추출한다.

	for(int i=0;i<9; i++)								//   "00005000" 등의 정보를 "    5000" 로 변환한다.
	{
		if(BALiep[i] == 0x30) BALiep[i] = 0x20;
		else i = 9;
	}
	
	strResult.Format("%s", BALiep);



	return strResult.AllocSysString();
}

BSTR CAnyQuitousCtrl::GetErrorString(WORD dw, int nMode) // dw : SW , nMode : 0일 경우 충전시 오류, 1일 경우 구매시 오류,
														 //                   2일 경우 에러조치 , 3일 경우 카드 잔액 확인시 오류 
{

	WORD tdw;
	CString strResult;

	switch(dw)
	{
		case 0x6984 :
				strResult.Format("카드가 Block 되었습니다.");
				break;
		case 0x9102 :
				strResult.Format("마이비 카드 정보 파일이 손상되었습니다.");
				break;
		case 0x9103 :
				strResult.Format("마이비 카드 잔액 파일이 손상되었습니다.");
				break;
		case 0x9402 :
				strResult.Format("충전금액과 마이비 카드 잔액의 합이 충전한도를 벗어났습니다.");
				break;
		case 0x6982 :
				strResult.Format("접근 권한이 없거나 조건 충족이 안되었습니다.");
				break;
		case 0x9302:
				strResult.Format("사인검증에 실패하였습니다.");
				break;
		case 0x9202:													//	++ c.s.w in 2008/11/18
				strResult.Format("이전 거래가 구매거래가 아닙니다.");
				break;
		case 0x9403 :
				strResult.Format("거래 금액이 마이비 카드 잔액보다 큽니다.");
				break;
		case 0x0001:
//				strResult.Format("IC 카드를 컴퓨터에 삽입해 주세요.");						// blocked by c.s.w in 2009/1/21
				strResult.Format("USB 타입 카드를 슬롯에 연결하고 다시 시도하여 주세요.");  // 애니쿼터스의 요청으로 변경함. ++ c.s.w in 2009/1/21
				break;
		case 0x0002:
				strResult.Format("카드 Locking을 해제하는데 오류가 발생하였습니다.");
				break;
		case 0x0003:
				strResult.Format("Parameter 크기가 다릅니다.");
				break;
		case 0x0004:
				strResult.Format("구매금액이 0원 입니다.");
				break;
		case 0x0005:
				strResult.Format("입력 날짜 또는 서명값 크기가 틀립니다.");
				break;
		default:
			{
				tdw = dw & 0xFF00;
				if(tdw == 0x6300)
				{
					strResult.Format("PIN 번호가 틀렸습니다. 남은 횟수 : %d 회입니다.", dw-0x63C0);
					strResult = "Error," + strResult;
					return strResult.AllocSysString();					
				}
				switch(nMode)
				{
					case 0:
						strResult.Format("카드 충전업무를 진행할 수 없습니다.");
						break;
					case 1:
						strResult.Format("카드 구매업무를 진행할 수 없습니다.");
						break;
					case 2:
						strResult.Format("조작오류/에러 조치 업무를 진행할 수 없습니다.");
						break;
					case 3:			// Read Balance 추가 되면서 오류 내역 추가 ++c.s.w in 2009/1/30
						strResult.Format("카드 잔액 확인시 오류 발생하였습니다.");
						break;
					default:
						strResult.Format("기타 오류가 발생하였습니다.");
						break;
				}
			}
				break;
	}
	strResult = "Error," + strResult;
	return strResult.AllocSysString();
	
}
// ++ c.s.w in 2009/1/30 추가 
BSTR CAnyQuitousCtrl::ReadBalance() 
{

	CString strResult;
	int nRet;
	char	buf_ATR[MAX_RESPONSE] = {0x00, };
	char	buf_RTN[32] = {0x00, };
	BYTE	BALiep[10];	

	// TODO: Add your dispatch handler code here
	nRet = PCSC_ICPowerOn(buf_ATR, buf_RTN);
	if (nRet != 1)
	{
		strResult = GetErrorString(0x0001, 3);
		return strResult.AllocSysString();
	}



	//Real Applet 파일을 선택한다.
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x00;
	CPacket.Command	= 0xA4;
	CPacket.P1		= 0x04;
	CPacket.P2		= 0x00;
	CPacket.Lc		= 0x07;
		
	CPacket.Case	= '3';

	memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x20", CPacket.Lc);

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	

		if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
		{
			// Read IEP  정보를 읽어 보고 정보 추출이 되면 real 카드임.
			memset(&CPacket, 0x00, sizeof(CARDPACKET));

			CPacket.Class	= 0x90;
			CPacket.Command	= 0x5E;
			CPacket.P1		= 0x00;
			CPacket.P2		= 0x00;
			CPacket.Lc		= 0x00;
			CPacket.Le		= 0x25;
				
			CPacket.Case	= '2';

			nRet = PCSC_Transmit(&CPacket);


			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
					;
				}
				else if(CPacket.SW == 0x6982)
				{
//					테스트 Applet 파일을 선택한다.
					memset(&CPacket, 0x00, sizeof(CARDPACKET));

					CPacket.Class	= 0x00;
					CPacket.Command	= 0xA4;
					CPacket.P1		= 0x04;
					CPacket.P2		= 0x00;
				//	CPacket.Lc		= 0x05;
					CPacket.Lc		= 0x07;
						
					CPacket.Case	= '3';

					memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

					nRet = PCSC_Transmit(&CPacket);
			
					if(nRet == DLL_SUCCESS)
					{
						if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
						{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
							Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");
#endif
						}
						else
						{	
							strResult = GetErrorString(CPacket.SW, 3);

							return strResult.AllocSysString();
						}	
					}
					else
					{
						strResult = GetErrorString(CPacket.SW, 3);

						return strResult.AllocSysString();
					}
				}
				else
				{	
					strResult = GetErrorString(CPacket.SW, 3);

					return strResult.AllocSysString();
				}	
			}
			else
			{
				strResult = GetErrorString(CPacket.SW, 3);

				return strResult.AllocSysString();
			}
		}
		else
		{
		
			memcpy(CPacket.byInData, "\xD4\x10\x65\x90\x10\x00\x21", CPacket.Lc);

			nRet = PCSC_Transmit(&CPacket);
	
			if(nRet == DLL_SUCCESS)
			{
				if (CPacket.SW1 == 0x61 || CPacket.SW1 == 0x90) 
				{
#ifdef _DEBUG													// 2009/2/13 ++c.s.w
					Logging_Printf(TRUE,"본 카드는 TEST 카드입니다.");	
#endif
				}
				else
				{	
					strResult = GetErrorString(CPacket.SW, 3);

					return strResult.AllocSysString();
				}	
			}
			else
			{

				strResult = GetErrorString(CPacket.SW, 3);

				return strResult.AllocSysString();
			}
		}

	}
	else
	{

			strResult = GetErrorString(CPacket.SW, 3);

			return strResult.AllocSysString();

	}


	// Read Balance
	memset(BALiep, 0x00, sizeof(BALiep));
	memset(&CPacket, 0x00, sizeof(CARDPACKET));

	CPacket.Class	= 0x90;
	CPacket.Command	= 0x5C;
	CPacket.P1		= 0x00;
	CPacket.P2		= 0x00;
	CPacket.Le		= 0x04;
		
	CPacket.Case	= '2';

	nRet = PCSC_Transmit(&CPacket);

	if (nRet == DLL_SUCCESS)
	{	
		if (CPacket.SW1 == 0x90) 
		{
			;
		}
		else if(CPacket.SW1 == 0x6C)
		{
			CPacket.Le = CPacket.SW2;
			nRet = PCSC_Transmit(&CPacket);
		}
		else
		{
			strResult = GetErrorString(CPacket.SW, 3);
			return strResult.AllocSysString();
		}
	}
	else
	{
		strResult = GetErrorString(CPacket.SW, 3);
		return strResult.AllocSysString();
	}

	Util_HexToDecEndian(CPacket.byOutData, BALiep, 4,9);	// 잔액 정보를 추출한다.

	for(int i=0;i<9; i++)								//   "00005000" 등의 정보를 "    5000" 로 변환한다.
	{
		if(BALiep[i] == 0x30) BALiep[i] = 0x20;
		else i = 9;
	}
	
	strResult.Format("%s", BALiep);

	return strResult.AllocSysString();
}
BOOL CAnyQuitousCtrl::DriverFind()
{
	CDriverInstallDlg dlg;
	dlg.DriverInstallFunc();
	return dlg.bDriverUse;
}
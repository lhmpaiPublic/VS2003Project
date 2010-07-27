// SCardManager.cpp : implementation file
//

#include "stdafx.h"
#include "SCardManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern int Encipher(BYTE  * Source, BYTE  * Key, BYTE* Result) ;
extern int Decipher(BYTE  * Source, BYTE  * Key, BYTE* Result) ;
extern int Encipher_TowKey(BYTE  * Source, BYTE  * Key, BYTE* Result);
extern int Decipher_TwoKey(BYTE  * Source, BYTE  * Key, BYTE* Result);

extern void StrToBCD(LPSTR& StrData, int BCDNum, BYTE* Result) ;
extern void BCDToStr(BYTE* BCDData, int BCDNum, BYTE* Result) ;


/////////////////////////////////////////////////////////////////////////////
// SCardManager

SCardManager::SCardManager()
{
	m_SCardEstablishContext();
}

SCardManager::~SCardManager()
{
}


BEGIN_MESSAGE_MAP(SCardManager, CWnd)
	//{{AFX_MSG_MAP(SCardManager)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// SCardManager message handlers

LONG SCardManager::m_SCardEstablishContext()
{
	CString         Temp;
	long			lReturn;

	// Establish the context.
	lReturn = SCardEstablishContext(SCARD_SCOPE_USER,
                                NULL,
                                NULL,
                                &hContext);

	if ( SCARD_S_SUCCESS != lReturn ) {
		printf("Failed to establish contenxt with SCardEstablishContext\n");
	}
	return lReturn;
}


int SCardManager::m_FillReaderComboBox(CComboBox *combobox)
{
	//LPTSTR pmszReaders;
	LPTSTR			pReader;
	LPTSTR          pmszReaders = NULL;
	LONG            lReturn,lReturn2;
	DWORD           cch = SCARD_AUTOALLOCATE;

	m_SCardEstablishContext();

	lReturn = SCardListReaders(hContext,
                           NULL,
                           (LPTSTR)&pmszReaders,
                           &cch);

	CString szReaderTemp;	
	LPTSTR pReaderName[10];
	int n=0;

	switch( lReturn )
	{
	case SCARD_E_NO_READERS_AVAILABLE:
		m_csResult = "No Readers Available";
        break;
    case SCARD_S_SUCCESS:
		// get the first string
		m_csResult = "OK";
		pReader = pmszReaders;	

		while('\0' != *pReader)
		{	
			pReaderName[n]=(LPTSTR)pReader;
			szReaderTemp = pReaderName[n];
			combobox->AddString(szReaderTemp);
			pReader=pReader+strlen(pReader)+1;
			n++;	
		}

        // Free the memory.
        lReturn2 = SCardFreeMemory(hContext,
                                   pmszReaders );

        if ( SCARD_S_SUCCESS != lReturn2 )
			m_csResult = "FAIL";
			//MessageBox("Failed to free memory","Error",MB_OK);
			
		break;
	default:
		m_csResult = "SCardListReaders Failed";
        break;
	}

	return n;

}

long SCardManager::m_SCardConnect(LPCTSTR lpstReader)
{
	hCardHandle=NULL;
	DWORD dwWAP;
	LONG lResult=SCardConnect(hContext,
		(LPTSTR)lpstReader,
		SCARD_SHARE_SHARED,
		SCARD_PROTOCOL_T0 | SCARD_PROTOCOL_T1,
		&hCardHandle,
		&dwWAP);
	CString msg;

	SCardProtocol = 99;
	if(lResult != SCARD_S_SUCCESS)
	{
		msg.Format("%x",lResult);
		msg+="Failed SCardConnect";
	}
	else
		switch(dwWAP)
		{
			case SCARD_PROTOCOL_T0:
				{
				msg="Active protocol: T0";
				SCardProtocol = 0;
				}
				break;
			case SCARD_PROTOCOL_T1:
				{
				msg="Active protocol: T1";
				SCardProtocol = 1;
				}
				break;
			case SCARD_PROTOCOL_UNDEFINED:
			default:
				msg="Active protocol unnegotiated or unknown";
				break;
		}

	//if (SCardProtocol == 99)
		//::MessageBox(NULL, msg, "Active protocol", MB_OK);	

	m_SCardGetStatus(lpstReader);
	return lResult;
}

void SCardManager::m_SCardGetStatus(LPCTSTR lpstReader)
{

	DWORD cch=SCARD_AUTOALLOCATE;
	//while(dlgStruct.lpstrRdr[cch] != '\0')
			cch++;
	//cch--;
	
	DWORD dwState;
	DWORD dwProtocol;
	DWORD cByte=32;
	BYTE bAtr[32];

	BYTE byTEMP[200];
	LONG lResult=SCardStatus(hCardHandle,
		(LPTSTR)dlgStruct.lpstrRdr,
		&cch,
		&dwState,
		&dwProtocol,
		(LPBYTE)&bAtr,
		&cByte);
	CString msg="";
	msg.Format("%s: ",(LPTSTR)dlgStruct.lpstrRdr);

	memset(byTEMP, 0x00, sizeof(byTEMP));
	if(SCARD_S_SUCCESS != lResult)
		;//::MessageBox(NULL, "Failed SCardStatus", NULL, MB_OK);
	else
	{
		
		switch(dwState)
		{
			case SCARD_ABSENT:
				msg+="Card absent";
				break;
			case SCARD_PRESENT:
				msg+="Card present";
				break;
			case SCARD_SWALLOWED:
				msg+="Card swallowed";
				break;
			case SCARD_POWERED:
				msg+="Card powered";
				break;
			case SCARD_NEGOTIABLE:
				msg+="Card negotiable mode";
				break;
			case SCARD_SPECIFIC:
				msg+="Card specific mode";
				break;
			default:
				msg+="Unknown Status";
				break;
		}
		BCDToStr( &bAtr[0] , cByte , &byTEMP[0] );
		m_szAtr = byTEMP;
		//::MessageBox(NULL, msg, "Card status", MB_OK);
	}

}

CString SCardManager::m_SCardTransmit(CString szData)
{//                  00    a4    00    00    02    3f    00
	DWORD dwSend=255;
	DWORD dwRecv=255;
	CString cResult,s;

	dwSend = PackTrim(szData);
	
	LONG lResult;
	if (SCardProtocol ==0 )
	{	
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T0,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}
	else if (SCardProtocol == 1)
	{
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T1,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}

	if(lResult != SCARD_S_SUCCESS)
		;//::MessageBox(NULL, "Failed SCardTransmit", NULL, MB_OK);
	else
	{
		int i;
		for (i=0;i<(int)dwRecv;i++)
		{
			cResult.Format("%0.2x",RecvBuf[i]);
			s = s + cResult;
		}
		return s;
	}

	return "ERROR";
}


int SCardManager::PackTrim(CString szSource)
{
	int i, j=0;
	CString szDest="";
	
	for(i =0; i < szSource.GetLength(); i++)
	{
		if (szSource[i] != 0x20)
		{
			szDest = szDest + szSource[i]; 
			j++;
		}
	}
	
	StrToBCD((LPSTR&)szDest,szDest.GetLength(),&SendBuf[0]);
	return  j/2;
}



void SCardManager::m_SCardDisconnect()
{
	//LONG lReturn = SCardEndTransaction( hCardHandle , SCARD_UNPOWER_CARD ) ;
	//lReturn = SCardDisconnect( hCardHandle , SCARD_UNPOWER_CARD );

	//hCardHandle = NULL ;
	//hSC = NULL ;
	//LONG lResult=SCardReleaseContext(hContext);
	LONG lResult=SCardDisconnect(hCardHandle, SCARD_LEAVE_CARD);
	/*
	if(lResult != SCARD_S_SUCCESS)
		::MessageBox(NULL, "Failed SCardDisconnect", NULL, MB_OK);
	else
		::MessageBox(NULL, "Card disconnected", NULL, MB_OK);
	*/
}

CString SCardManager::m_SCardListReaders()
{
	//LPTSTR pmszReaders;
	LPTSTR			pReader;
	LPTSTR          pmszReaders = NULL;
	LONG            lReturn,lReturn2;
	DWORD           cch = SCARD_AUTOALLOCATE;

	lReturn = SCardListReaders(hContext,
                           NULL,
                           (LPTSTR)&pmszReaders,
                           &cch);

	CString szReaderTemp;	
	LPTSTR pReaderName[10];
	int n=0;

	switch( lReturn )
	{
	case SCARD_E_NO_READERS_AVAILABLE:
		return "";
        break;
    case SCARD_S_SUCCESS:
		// get the first string
		m_csResult = "OK";
		pReader = pmszReaders;	

		while('\0' != *pReader)
		{	
			pReaderName[n]=(LPTSTR)pReader;
			szReaderTemp = pReaderName[n];
			//combobox->AddString(szReaderTemp);
			pReader=pReader+strlen(pReader)+1;
			n++;	
		}
		return szReaderTemp;

        // Free the memory.
        lReturn2 = SCardFreeMemory(hContext,
                                   pmszReaders );

        if ( SCARD_S_SUCCESS != lReturn2 )
			//MessageBox("Failed to free memory","Error",MB_OK);
			return "";
			
		break;
	default:
		//m_csResult = "SCardListReaders Failed";
		return "";
        break;
	}

}

CString SCardManager::CommTrans(CString szSendData)
{
	CString sResult;

	sResult = m_SCardTransmit(szSendData);
	if (sResult != "ERROR")
	{
		return sResult;
		//if (sResult.Right(4) ="9") return sResult;
		//else return "ERROR";
	}
	else
	{
		return "ERROR";
	}
}

CString SCardManager::MakeRandomNumber(int nCnt)
{
	CString sValue[36] = {"1","2","3","4","5","6","7","8","9","0",
						  "A","B","C","D","E","F","G","H","I","J",
						  "K","L","M","N","O","P","Q","R","S","T",
						  "U","V","W","X","Y","Z",};

	int randed;
	CString szReturn;

	szReturn = "";

	for (int i=0; i<nCnt; i++)
	{
		randed = (rand()%36);
		szReturn = szReturn + sValue[randed];
	}
		
	return szReturn;
}

BOOL SCardManager::NumberValueCheck(CString szData)
{
	for (int i=1; i<szData.GetLength(); i++)
	{
		if ((0x29 < szData[i]) && (szData[i] < 0x40)) {}
		else
			return false;
	}
	return true;
}

BOOL SCardManager::InsertValueCheck(CString szData)
{
	for (int i=1; i<szData.GetLength(); i++)
	{
		if (('0' <= szData[i]) && (szData[i] <= '9')) {}
		else if (('a' <= szData[i]) && (szData[i] <= 'z')) {}
		else if (('A' <= szData[i]) && (szData[i] <= 'Z')) {}
		else
			return false;
	}
	return true;
}

//입력 최대 16, 출력 최대 32로 제한
CString SCardManager::StrToEnc(CString szSour, CString szKey, int nFlag)
{
	CString szTemp, szNSour;
	BYTE DesKey[16],DesData[16],DesResult[16],DesTemp[32],szTEMP[16];

		
		StrToBCD((LPSTR&)szSour,32,&szTEMP[0]);		
		for (int i=0;i<16;i++) DesData[i] = szTEMP[i];
		
		StrToBCD((LPSTR&)szKey,32,&szTEMP[0]);
		for (i=0;i<16;i++) DesKey[i] = szTEMP[i];
		
		if (nFlag == 0) 
			Encipher_TowKey(&DesData[0],&DesKey[0],&DesResult[0]);
		else if (nFlag == 1) 
			Decipher_TwoKey(&DesData[0],&DesKey[0],&DesResult[0]);
		
		memset(DesTemp, 0x00, 32);
		BCDToStr(&DesResult[0],16,&DesTemp[0]);
		szTemp = szTemp + DesTemp;
		
	return szTemp;
}

void SCardManager::ShowMsg(CString szText)
{
	::MessageBox( NULL, szText, "알림", MB_OK | MB_ICONINFORMATION | MB_TOPMOST );
}

void SCardManager::ErrorMsg(CString szText)
{
	::MessageBox( NULL, szText, "오류", MB_OK | MB_ICONERROR );
}

int SCardManager::ReqMsg(CString szText)
{
	int aReturn = ::MessageBox( NULL, szText, "알림", MB_OKCANCEL | MB_ICONINFORMATION );
	return aReturn;
}

CString SCardManager::m_SCardTransmit_Text(CString szPacket,CString szData)
{
	DWORD dwSend=255;
	DWORD dwRecv=255;
	CString cResult,s;

	dwSend = PackTrim(szPacket);

	for (int i= 0; i<szData.GetLength(); i++)
		SendBuf[i+dwSend] = szData[i];

	dwSend = dwSend + szData.GetLength();
	
	LONG lResult;
	if (SCardProtocol ==0 )
	{	
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T0,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}
	else if (SCardProtocol == 1)
	{
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T1,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}

	if(lResult != SCARD_S_SUCCESS)
	;	//::MessageBox(NULL, "Failed SCardTransmit", NULL, MB_OK);
	else
	{
		int i;
		s = "";

		if (RecvBuf[0] != 0x90)
		{
			
			cResult.Format("%0.2x",RecvBuf[18]); s = s + cResult;
			cResult.Format("%0.2x",RecvBuf[19]); s = s + cResult;

			BYTE szID[19];
			for (i=0;i<((int)dwRecv -2);i++)
				szID[i] = RecvBuf[i];
			szID[18] = 0x00;

			s = szID + s;
		}
		else
		{
			for (i=0;i<(int)dwRecv;i++)
			{
				cResult.Format("%0.2x",RecvBuf[i]);
				s = s + cResult;
			}
		}

		return s;
	}

	return "ERROR";
}

int SCardManager::m_SCardTransmit_Byte(int sCnt, BYTE *sByte, BYTE *rByte)
{
	DWORD dwSend=255;
	DWORD dwRecv=255;
	int i=0;
	
	dwSend = sCnt;
	LONG lResult;
	
	CString cResult, s;

	memset(SendBuf,0x00, sizeof(SendBuf));
	memset(RecvBuf,0x00, sizeof(RecvBuf));

	memcpy( &SendBuf[0] , &sByte[0] , sCnt ) ;

	for (i=0;i<(int)sCnt;i++)
	{
		cResult.Format("%0.2x",SendBuf[i]);
		s = s + cResult + " ";
	}
	s = "전송=>" + s;
	wrt_logfile(s,0,SendBuf);

//	CAnyLoaderDlg* dlg = new CAnyLoaderDlg;
//	::SendMessage(HWND(g_DlgHandle),WM_USER+1 ,0,(LPARAM)(LPCSTR)s);

	if (SCardProtocol ==0 )
	{	
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T0,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}
	else if (SCardProtocol == 1)
	{
		lResult=SCardTransmit(hCardHandle, 
			SCARD_PCI_T1,
			(LPCBYTE)&SendBuf[0],
			dwSend,
			NULL,
			&RecvBuf[0],
			&dwRecv);
	}

	if(lResult != SCARD_S_SUCCESS)
	{
		return 0;
	}
	else
	{
		memcpy( &rByte[0] , &RecvBuf[0] , dwRecv ) ;
		s ="";
		for (i=0;i<(int)dwRecv;i++)
		{
			cResult.Format("%0.2x",RecvBuf[i]);
			s = s + cResult + " ";
		}
		s = "수신<=" + s;
		wrt_logfile(s,0,SendBuf);
		return dwRecv;
	}

}

int SCardManager::wrt_logfile(CString sMsg, int rLen, BYTE Data[])
{
	CString szFileName;
	CString sFilecontent;

	char tempbuf[1024];
	CString szTemp;
	TCHAR WinPath[1024];

	szTemp ="";
	memset(WinPath, 0x00, sizeof(WinPath));
	memset(tempbuf, 0x00, sizeof(tempbuf));

	GetSystemDirectory(WinPath,1024); 

	szTemp = WinPath;
	//GetPrivateProfileString("LOG", "LOG", "", tempbuf, 1024,"c:\\WINDOWS\\Any.ini");
	GetPrivateProfileString("LOG", "LOG", "", tempbuf, 1024,szTemp + "\\Any.ini");
	szTemp = tempbuf;

	if (szTemp == "Y")
	{	
		CTime curTime= CTime::GetCurrentTime();

		sFilecontent.Format("%04d%02d%02d",curTime.GetYear(),curTime.GetMonth(),curTime.GetDay());
		szFileName = "c:\\" + sFilecontent + ".txt"; 
		CStdioFile fFile;
		if( !fFile.Open( szFileName, CFile::modeCreate |CFile::modeNoTruncate | CFile::modeWrite | CFile::typeText ) )    
			return 0;


		// 파일 포인터를 맨 끝으로 보낸다.
		fFile.SeekToEnd();
		int i = (int)fFile.GetLength();
		
		CString cResult, s;

		curTime= CTime::GetCurrentTime();
		szTemp.Format("[ %02d:%02d:%02d ] : ",curTime.GetHour(),curTime.GetMinute(),curTime.GetSecond());

		for (i=0;i<rLen;i++)
		{
			cResult.Format("%0.2x",Data[i]);
			//s = s + cResult + " ";
			s = s + cResult;
		}

		sMsg.MakeUpper();
		s.MakeUpper();
		fFile.WriteString(szTemp + sMsg + " : " + s + "\r\n");
		fFile.Close();
	}
	return 0;
}

int SCardManager::wrt_CapFileInfo(CString sMsg)
{
	CString szFileName;
	szFileName = "c:\\CapFileIno.txt"; 
	CStdioFile fFile;
    if( !fFile.Open( szFileName, CFile::modeCreate |CFile::modeNoTruncate | CFile::modeWrite | CFile::typeText ) )    
		return 0;

    // 파일 포인터를 맨 끝으로 보낸다.
    fFile.SeekToEnd();
    fFile.WriteString(sMsg + "\r\n");
    fFile.Close();

	return 0;
}



int SCardManager::Seed_Encrypt(int nMode, BYTE *inData, int nLen, BYTE nKey[])
{
	//입력 16 Byte, 키 16 Byte, 출력 16 Byte
	DWORD pdwRoundKey[32];
	/* Key Schedule Algorithm */
	SeedEncRoundKey(pdwRoundKey, nKey);	
	
	if ( nMode == 0 )
	{
		SeedEncrypt(inData, pdwRoundKey);	/* Encryption Algorithm */
	}
	else
	{
		SeedDecrypt(inData, pdwRoundKey);	/* Decryption Algorithm */
	}

	return 0;
}



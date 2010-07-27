#include "stdafx.h"
#include "Logging.h"
#include "Util.h"

/************************************************************************************************/
/* Structure																					*/
/************************************************************************************************/
CLOGGING						m_logging;						// Logging 관련

/************************************************************************************************/
/* Buffer																						*/
/************************************************************************************************/
BYTE	m_strLogFilename[MAX_FILE_LEN];		// 로그 폴더와 파일 이름이 저장되는 버퍼
BYTE	m_strCurFolder[MAX_FILE_LEN];		// 현재 폴더

/************************************************************************************************/
/* Logging 함수																					*/
/************************************************************************************************/
void Logging_Start()
{
	char	szLibDir[200];
	UINT	nSize = 0;
	SYSTEMTIME systime;
	GetLocalTime(&systime);

	memset(szLibDir, 0x00, sizeof(szLibDir));
	nSize = GetCurrentDirectory(200, szLibDir);

	memset(m_strLogFilename, 0x00, sizeof(m_strLogFilename));
	sprintf((char *)m_strLogFilename, "C:\\AnyQuitous_%02u%02u%02u.log",systime.wYear, systime.wMonth, systime.wDay);

//	sprintf((char *)m_strLogFilename, "c:\\temp\\KCI_TP9000_%02u%02u%02u.log",systime.wYear, systime.wMonth, systime.wDay);
//   C:\\Hana\\Tlrman\\TP9000
	memset(m_strCurFolder, 0x00, sizeof(m_strCurFolder));
//	sprintf((char *)m_strCurFolder, "c:\\temp", szLibDir);
	sprintf((char *)m_strCurFolder, "C:\\"); //, szLibDir);

	Logging_DeleteFileBefore((char *)m_strCurFolder, 10);			// 로그 삭제(10일 경과 로그)
	Logging_CreateFolder((LPCTSTR)m_strCurFolder);

	m_logging.mhLogFile = (HANDLE) -1;
	memset(m_logging.mstrFileName, 0x00, sizeof(m_logging.mstrFileName));

	if(Logging_SetFileName(m_strLogFilename))
		Logging_Printf(TRUE,"Start AnyQuitous OCX Version 1,0,1,3");
			
}

void Logging_Input(BYTE sjobcode, BYTE * sdata, int ssize)
{
	BYTE tmpBuf[2048];

	Logging_Printf(TRUE, "---------------------------------------------------------------------");
	switch(sjobcode)
	{
		case 0x90:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 기본 정보 읽기]", sjobcode);
			break;
		case 0x91:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 개인 정보 읽기]", sjobcode);
			break;
		case 0x92:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 개인 정보 쓰기]", sjobcode);
			break;
		case 0x93:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 계좌 정보 읽기]", sjobcode);
			break;
		case 0x94:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 계좌 정보 쓰기]", sjobcode);
			break;
		case 0x95:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC FCI 정보 읽기]", sjobcode);
			break;
		case 0x96:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC FCI 정보 쓰기]", sjobcode);
			break;
		case 0x97:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 비밀번호 Unblock 및 변경]", sjobcode);
			break;
		case 0x98:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC 계좌 출금 (비밀번호 암호화)]", sjobcode);
			break;
		case 0x99:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [현금 IC PIN 인증]", sjobcode);
			break;

		case 0x9A:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [ V-CASH Card Manager 2]", sjobcode);
			break;
		case 0x9B:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [ID Data 읽기]", sjobcode);
			break;
		case 0x9C:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [ V-CASH 신규1 / 정보 변경1 / 재발급1]", sjobcode);
			break;

		case 0xA0:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 기본 정보 읽기]", sjobcode);
			break;
		case 0xA1:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 신규 / 재발급]", sjobcode);
			break;
		case 0xA2:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 가치저장 / 가치환불]", sjobcode);
			break;
		case 0xA3:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 주계좌 번호 읽기]", sjobcode);
			break;
		case 0xAB:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 거래 내역 읽기]", sjobcode);
			break;
		case 0xAD:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 비밀번호 변경]", sjobcode);
			break;
		case 0xAE:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 파라메터 갱신]", sjobcode);
			break;
		case 0xAF:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 해지 / 해지취소]", sjobcode);
			break;
		case 0xB0:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 임시중지 요구]", sjobcode);
			break;
		case 0xB1:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 임시중지 해지]", sjobcode);
			break;
		case 0xB4:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 주 계좌번호 변경]", sjobcode);
			break;
		case 0xBB:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 카드 소지자 정보 변경]", sjobcode);
			break;
		case 0xBE:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [K-Cash 최종 거래 내역 읽기]", sjobcode);
			break;

		case 0x70:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 기본정보 읽기]", sjobcode);
			break;
		case 0x71:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 Card Manager 인증 1]", sjobcode);
			break;
		case 0x72:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 Card Manager 인증 2]", sjobcode);
			break;
		case 0x73:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 PIN 변경]", sjobcode);
			break;
		case 0x74:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 개인 정보 읽기]", sjobcode);
			break;
		case 0x75:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 해지]", sjobcode);
			break;
		case 0x76:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 계좌 정보 읽기]", sjobcode);
			break;
		case 0x77:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 입금 계좌 정보 읽기]", sjobcode);
			break;
		case 0x78:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 최종 거래 정보 읽기]", sjobcode);
			break;
		case 0x79:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 로그 정보 읽기]", sjobcode);
			break;
		case 0x7A:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 PIN Lock 해제]", sjobcode);
			break;
		case 0x7B:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 PIN Lock 요구]", sjobcode);
			break;
		case 0x7C:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 계좌 정보 쓰기]", sjobcode);
			break;
		case 0x7D:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 개인 정보 쓰기]", sjobcode);
			break;
		case 0x7E:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 기타 정보 쓰기]", sjobcode);
			break;
		case 0x7F:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 Applet Delete]", sjobcode);
			break;
		case 0x80:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 Applet Download]", sjobcode);
			break;
		case 0x85:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 URL 정보 읽기]", sjobcode);
			break;
		case 0x86:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 URL 정보 쓰기]", sjobcode);
			break;
		case 0x87:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 ARQC 읽기]", sjobcode);
			break;
		case 0x88:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 신용 발급/재발급/재기록/비밀번호 변경 (하렉스 포함)]", sjobcode);
			break;
		case 0x89:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 신용 발급/재발급/재기록/비밀번호 변경]", sjobcode);
			break;
		case 0x8A:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 신용 하렉스 정보 쓰기]", sjobcode);
			break;
		case 0x8B:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 GP SKT CMK 변경]", sjobcode);
			break;
		case 0x8C:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 GP System 초기 정보 쓰기]", sjobcode);
			break;
		case 0x8D:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [모바일 GP Applet 초기 정보 쓰기]", sjobcode);
			break;

		case 0xB2:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [즉발기 인증 1]", sjobcode);
			break;
		case 0xB3:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [즉발기 인증 2]", sjobcode);
			break;
		case 0xB5:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [M/S Track Read]", sjobcode);
			break;
		case 0xB6:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [M/S Track Write]", sjobcode);
			break;
		case 0xB7:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [Card Status]", sjobcode);
			break;
		case 0xB8:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [Card Eject]", sjobcode);
			break;

		case 0x60:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [Card Print]", sjobcode);
			break;

		default:
			Logging_Printf(TRUE, "InPut Code = 0x%2X [알 수 없는 명령]", sjobcode);
			break;
	}

	if (ssize > 0)
	{
		memset(tmpBuf, 0x00, sizeof(tmpBuf));
		memcpy(tmpBuf, sdata, ssize);
		Logging_Printf(TRUE, "InPut Data = %s", tmpBuf);
	}
}

void Logging_Output(BYTE rjobcode, BYTE * rdata)
{
	BYTE tmpBuf[2048];

	Logging_Printf(TRUE, "OutPut Code = 0x%2X", rjobcode);
	if (rjobcode == 0xD2)
	{
		memset(tmpBuf, 0x00, sizeof(tmpBuf));
		Util_Decompress(rdata, tmpBuf, 3);
		Logging_Printf(TRUE, "OutPut Data = %s", tmpBuf);
	}
	else
		Logging_Printf(TRUE, "OutPut Data = %s", rdata);
}

void Logging_End()
{
	CloseHandle(m_logging.mhLogFile);
	m_logging.mhLogFile = (HANDLE) -1;
}

BOOL Logging_CreateFolder(LPCTSTR szFolder)
{
	 // 로그가 저장될 폴더를 생성한다. 
	  CreateDirectory(szFolder, 0) ;

	  return TRUE;
}

BOOL Logging_SetFileName(BYTE * FileName)
{
	short	i;
    DWORD   dwWrite;

    if ((m_logging.mhLogFile = CreateFile((char *)FileName,
                            GENERIC_READ | GENERIC_WRITE,
                            0,                    // exclusive access
                            NULL,                 // no security attrs
                            OPEN_ALWAYS,
                            FILE_ATTRIBUTE_ARCHIVE,
                            NULL )) == (HANDLE) -1 )
    {
        return (FALSE);
    }

	memcpy(m_logging.mstrFileName, FileName, strlen((char *)FileName));
    SetFilePointer(m_logging.mhLogFile, 0, NULL, FILE_END);

    WriteFile( m_logging.mhLogFile, "\xd\xa", 2, &dwWrite, NULL );
    for (i=0;i<69;i++)
        WriteFile( m_logging.mhLogFile, "-", 1, &dwWrite, NULL );

	Logging_CloseFile();

	return (TRUE);
}

BOOL Logging_OpenFile()
{
    if ((m_logging.mhLogFile = CreateFile((char *)m_logging.mstrFileName,
                            GENERIC_READ | GENERIC_WRITE,
                            0,                    // exclusive access
                            NULL,                 // no security attrs
                            OPEN_ALWAYS,
                            FILE_ATTRIBUTE_ARCHIVE,
                            NULL )) == (HANDLE) -1 )
    {
        return (FALSE);
    }
    SetFilePointer(m_logging.mhLogFile, 0, NULL, FILE_END);

    return (TRUE);
}

BOOL Logging_CloseFile()
{
    if (m_logging.mhLogFile == (HANDLE) -1)
        return (FALSE);

    CloseHandle(m_logging.mhLogFile);
    m_logging.mhLogFile = (HANDLE) -1;
    return (TRUE);
}

void Logging_Logging(char *szData, BOOL startLine)
{
    char						tmpbuf[128];
    DWORD						dwWrite, dwWritten;
    BY_HANDLE_FILE_INFORMATION  FileInformation;

	char str[50];
	int result_Cmp=0;

	SYSTEMTIME systime;
	GetLocalTime(&systime);

	if (Logging_OpenFile() == FALSE)
		return;

    if (startLine) {
        GetFileInformationByHandle(m_logging.mhLogFile, &FileInformation);
        dwWrite = FileInformation.nFileSizeHigh;
        dwWrite = dwWrite << 16;
        dwWrite += FileInformation.nFileSizeLow;

        WriteFile( m_logging.mhLogFile, "\xd\xa", 2, &dwWritten, NULL );
        WriteFile( m_logging.mhLogFile, "[", 1, &dwWritten, NULL );

        _strdate( tmpbuf );
        dwWrite = lstrlen((LPCTSTR) tmpbuf);
        WriteFile( m_logging.mhLogFile, tmpbuf, dwWrite, &dwWritten, NULL );

        WriteFile( m_logging.mhLogFile, " ", 1, &dwWritten, NULL );

        _strtime( tmpbuf );
        dwWrite = lstrlen((LPCTSTR) tmpbuf);
        WriteFile( m_logging.mhLogFile, tmpbuf, dwWrite, &dwWritten, NULL );

		memset(str, 0x00, 50);
		wsprintf(str,".%03u", systime.wMilliseconds);
		WriteFile( m_logging.mhLogFile, str, 4, &dwWritten, NULL);

        WriteFile( m_logging.mhLogFile, "] ", 2, &dwWritten, NULL );
    }

    dwWrite = lstrlen((LPCTSTR) szData);
    WriteFile( m_logging.mhLogFile, szData, dwWrite, &dwWrite, NULL );

	Logging_CloseFile();
}

void Logging_PrintBytes(BYTE *szData, short length)
{
    DWORD						dwWrite;

	if (Logging_OpenFile() == FALSE)
		return;

    WriteFile( m_logging.mhLogFile, szData, length, &dwWrite, NULL );

	Logging_CloseFile();
}

void Logging_Logging(int Number)
{
    char    tmpbuf[128];
    DWORD   dwWrite;

	if (Logging_OpenFile() == FALSE)
		return;

    sprintf(tmpbuf, "%d", Number);
    dwWrite = lstrlen((LPCTSTR) tmpbuf);
    WriteFile( m_logging.mhLogFile, tmpbuf, dwWrite, &dwWrite, NULL );

	Logging_CloseFile();
}

void Logging_Printf(BOOL startLine, const char *format, ...)
{
	va_list		args;
	char		buffer[4096];

	va_start(args, format);

	vsprintf(buffer, format, args);

	va_end(args);

	Logging_Logging(buffer, startLine);

}

void Logging_Printh(BOOL startLine, void * szData, int length)
{
	BYTE buffer[BUFFER_LOG];
	BYTE bufferAppend[20];
	BYTE bufferData[BUFFER_LOG];

	int i=0, j=0, nLen = 0, nDis, k=0, a=0;

	BYTE str[BUFFER_LOG];
	BYTE tmp1[9];
	BYTE tmp2[9];


	memset(str,0x00,sizeof(str));
	memcpy(str, szData, length);
	sprintf((char*)str+length, "%16s", "");

	memset(buffer, 0x00, BUFFER_LOG);
	memset(bufferAppend, 0x20, 20);
	memcpy(bufferData, szData, length);

	
	if(startLine == TRUE)
	{
		sprintf((char *)buffer + nLen,"\r\n");
		nLen+=2;
	}
	nDis = 5 ;


	sprintf((char *)buffer + nLen, "%15s", "");
	nLen += 15;
	sprintf((char *)buffer + nLen,"%04Xh :  ",i,"");
	nLen += 9;

	a=length;

	while(i<length)
	{		
		sprintf((char *)buffer + nLen, "%02X ", (BYTE)bufferData[i]);
		nLen += 3;
		k += 3;
		++i;

		if( ((i)%8) ==0 )
		{
			if( ((i)%16) == 0 )  //&& length%16 != 0
			{
				if(a>16)
				{
				sprintf((char *)buffer + nLen, "%55s","");
				nLen += 55-k;
				
				memset(tmp1, 0x00, 9);
				memset(tmp2, 0x00, 9);
				memcpy(tmp1, str+j, 8);
				memcpy(tmp2, str+j+8, 8);
				sprintf((char *)buffer + nLen , "[%-8s %-8s]",tmp1,tmp2);
				nLen += 19;
				j += 16;

				sprintf((char *)buffer + nLen, "\r\n%15s", "");
				nLen+=17;
				sprintf((char *)buffer + nLen,"%04Xh :  ", i);
				nLen += 9;
				k=0;
				a -= 16;
				}
				
			}
			else
			{
				sprintf((char *)buffer + nLen, "- ");
				nLen += 2;
				k += 2;
			}
		}

	
	}

	sprintf((char *)buffer + nLen, "%55s","");
	nLen += 55-k;


	memset(tmp1, 0x00, 9);
	memset(tmp2, 0x00, 9);
	memcpy(tmp1, str+j, 8);
	memcpy(tmp2, str+j+8, 8);
	sprintf((char *)buffer + nLen , "[%-8s %-8s]\r\n",tmp1,tmp2);

	Logging_Logging((char *)buffer, FALSE);

}

void Logging_Printh(BOOL startLine, void *szMessage, void *szData, int length)
{
	char buffer[BUFFER_LOG];
	memset(buffer, 0x00, BUFFER_LOG);
	sprintf(buffer, "%s", szMessage);
	
	Logging_Logging(buffer, startLine);
	Logging_Printh(startLine, szData, length);

}

void Logging_DeleteFileBefore(char *strDirectoryChild, int nDays)
{
	HANDLE	hSrch;
	WIN32_FIND_DATA	wfd;
	BOOL	bWorking = TRUE;
	char	Path[512];
	char	strFileName[512];

	FILETIME   tmSYSTEM;

	DWORD	dSystemDay, dFileDay;

	dSystemDay = 0;
	dFileDay = 0;

	// System Time
	SYSTEMTIME	systime;
	GetLocalTime(&systime);
	SystemTimeToFileTime(&systime, &tmSYSTEM);
	Util_FileTimeToDay(tmSYSTEM, &dSystemDay);

	// FileFind
	sprintf(Path, "%s", strDirectoryChild);
	strcat(Path, "\\*.log");
	hSrch = FindFirstFile(Path, &wfd);

	while(bWorking)
	{
		if(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
		}
		else
		{
			// File Create Time
			Util_FileTimeToDay(wfd.ftCreationTime, &dFileDay);

			// File Name
			sprintf(strFileName, "%s\\%s", strDirectoryChild, wfd.cFileName);

			if( (DWORD)nDays < (dSystemDay - dFileDay))		
			{
				// File Delete
				DeleteFile(strFileName);
			}
		}

		bWorking = FindNextFile(hSrch, &wfd);
	}
}

/************************************************************************************************/
/*	공통 함수																					*/
/************************************************************************************************/
void Util_Decompress(BYTE *bySource, BYTE *byDestination, int byCount)
{
    int i,j = 0;
    BYTE d,f;

    for(i = 0; i < (int)byCount; i++)
    {
        d = (bySource[i] & 0xF0);   /* Get High nibble */
        f = d >> 4;
        if(f < 0x0a)
        {
            byDestination[j] = f + 0x30;
            j++;
        }
        else
        {
            byDestination[j] = f + 0x37;
            j++;
        }
        d = (bySource[i] & 0x0F);           /* Get Low nibble */
        if(d < 0x0a)
        {
            byDestination[j] = d + 0x30;
            j++;
        }
        else
        {
            byDestination[j] = d + 0x37;
            j++;
        }
    }
}


void Util_FileTimeToDay(FILETIME fst, DWORD *nDays)
{
	INT64	i64;

	i64 = (((INT64)fst.dwHighDateTime) << 32) + fst.dwLowDateTime;
	i64 = i64 / 864000000000;
	*nDays = (DWORD)i64;
}

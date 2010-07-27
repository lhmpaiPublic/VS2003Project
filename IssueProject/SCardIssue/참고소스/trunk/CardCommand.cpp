#include "stdafx.h"
#include "CardHeader.h"

int GetResponse_Data(int nLen , unsigned char Dest[] ) ;
extern void BCDToStr(BYTE* BCDData, int BCDNum, BYTE* Result) ;
int GetResponse_Data(int nLen , unsigned char Dest[] )
{
    unsigned char D[200] , S[100] , RetData[4] ;
    int  i= 0 , nLen1 = 0 , nRet = 0 , SW1 = 0 , SW2=0 , L = 0 ;
    
	memset( &D[0] , 0x00 , 200 ) ;       
	memset( &S[0] , 0x00 , 100 ) ;       
    nLen1 = 0 ;
    S[0] = 0 ;
    S[1] = 0xc0 ;
    S[2] = 0 ;
    S[3] = 0 ;
    S[4] = nLen ;
	nLen1 = nLen+2 ;
    
	//L = Send_Data(0, "Card,APDU", 0x40, &S[0], 5, &D[0], nLen1) ;
	nRet = SCManager.m_SCardTransmit_Byte(5,&S[0],&D[0]);
	
	SCManager.wrt_logfile("Get Response Data",0,D);
    if ( nRet < 1 )
	{
		SCManager.wrt_logfile("Get Response Data Error",0,D);
		return -100 ;    
	}

	memcpy( &RetData[0] , &D[nLen] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
    if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		memcpy( &Dest[0] , &D[0] , nLen ) ;
    return 1 ;
}

int SessionKeyGeneration( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	memcpy( szData , &szCardRandom[4] , 4 ) ;
	memcpy( &szData[4] , &szHostRandom[0] , 4 ) ;
	memcpy( &szData[8] , &szCardRandom[0] , 4 ) ;
	memcpy( &szData[12] , &szHostRandom[4] , 4 ) ;	// 16 bytes input data

	nRet = Encipher_TowKey( szData , szKey , szResult ) ;
	return nRet ;
}

int VOP_MAC(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum )
{
	int i;
	int nBlk;
	BYTE Block[1024] ;
	BYTE MSBKey[10] ;
	BYTE Source[10];

	memset(Source, 0x00, 10);
	memset(Block, 0x00, 1024);
	memcpy(Block, PBlock, nNum);

	memset( MSBKey , 0x00 , 10 ) ;
	memcpy( MSBKey , (char *)&Key[0] , 8 ) ;
	if ( (nNum % 8) == 0 )
		nBlk = ( nNum / 8 ) + 1 ;
	else
		nBlk = ( nNum / 8 ) + 1 ;
	Block[nNum] = 0x80 ;
//---------------------------

	for(i=0;i<nBlk;i++)
	{
		Xor(Source,Block+i*8,8);
		Encipher(Source,Key,Source);
	}
	memcpy( Sv , Source , 8 );	
	return 1 ;
}

int VOP_MAC_SCP02(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum )
{
	int i;
	int nBlk;
	BYTE Block[1024] ;
	BYTE MSBKey[10] ;
	BYTE Source[10];

	memset(Source, 0x00, 10);
	memset(Block, 0x00, 1024);
	memcpy(Block, PBlock, nNum);

	memset( MSBKey , 0x00 , 10 ) ;
	memcpy( MSBKey , (char *)&Key[0] , 8 ) ;
	if ( (nNum % 8) == 0 )
		nBlk = ( nNum / 8 ) + 1 ;
	else
		nBlk = ( nNum / 8 ) + 1 ;
	Block[nNum] = 0x80 ;
//---------------------------

	for(i=0;i<nBlk;i++)
	{
		Xor(Source,Block+i*8,8);
		Encipher_DES(Source,Key,Source);
	}

	Decipher_DES(Source, &Key[8], Source);
	Encipher_DES(Source, Key, Source);
	memcpy( Sv , Source , 8 );	
	return 1 ;
}

int SessionKeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	//memcpy( szData , &szCardRandom[4] , 4 ) ;
	szData[0] = 0x01;
	szData[1] = 0x82;
	memcpy( &szData[2] , &szCardRandom[0] , 2 ) ;
	
	//memcpy( &szData[8] , &szCardRandom[0] , 4 ) ;
	//memcpy( &szData[12] , &szHostRandom[4] , 4 ) ;	// 16 bytes input data

	//nRet = Encipher_TowKey( szData , szKey , szResult ) ;
	Encipher_CBC(szData, szKey, szResult); 
	return nRet ;
}


int MAC_KeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	//memcpy( szData , &szCardRandom[4] , 4 ) ;
	szData[0] = 0x01;
	szData[1] = 0x01;
	memcpy( &szData[2] , &szCardRandom[0] , 2 ) ;
	
	//memcpy( &szData[8] , &szCardRandom[0] , 4 ) ;
	//memcpy( &szData[12] , &szHostRandom[4] , 4 ) ;	// 16 bytes input data

	//nRet = Encipher_TowKey( szData , szKey , szResult ) ;
	Encipher_CBC(szData, szKey, szResult); 
	return nRet ;
}

int SelectFile( BYTE szData[] , int nLen )
{
    unsigned char D[200] , S[100] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 200 ) ;
	memset( S , 0x00 , 100 ) ;

    S[0] = 0x00 ;
    S[1] = 0xA4 ;
    S[2] = 0x04 ;
	S[3] = 0x00 ;
    S[4] = nLen ;	
	memcpy( &S[5] , &szData[0] , nLen ) ;

	L = SCManager.m_SCardTransmit_Byte(nLen+5,&S[0],&D[0]);

	if ( L < 1 ) 
		return -1 ;

	memset(RetData,0x00,4);
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
	
	
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 100 ) ;
        GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	else if ( SW1 == 0x90 )
	{
		return 1;
	}

	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
    return nRet;
}

int SendCommand( BYTE szData[] , int nLen )
{
    unsigned char D[200] , S[200] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 200 ) ;
	memset( S , 0x00 , 200 ) ;

	memcpy( &S[0] , &szData[0] , nLen ) ;
	L = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);

	if ( L < 1 ) 
		return -1 ;
	
	memset(RetData,0x00,4);
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
	
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 200 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	
	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
	
    return nRet;
}

//nLen : 받아야 할 데이터 Length
CString SendReceCommand( BYTE szData[] , int nLen)
{
    unsigned char D[20] , S[200] , RetData[100] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 20 ) ;
	memset( S , 0x00 , 200 ) ;

	memcpy( &S[0] , &szData[0] , nLen ) ;
	L = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);

	if ( L < 1 ) 
		return "" ;
	
	memset(RetData,0x00,sizeof(RetData));
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
	
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 20 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		L = SW2 + 2;

		RetData[0] = 0x90;
		RetData[1] = 0x00;
	}
	
	CString cResult, s;
	s="";
	i=0;

	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
	{
		nRet = L;
		memset(RetData, 0x00, sizeof(RetData));
		memcpy( &RetData[0], &D[0], L-2);
		
		//Return 값을 String으로 반환
		for (i=0;i<L-2;i++)
		{
			cResult.Format("%0.2x",RetData[i]);
			//s = s + cResult + " ";
			s = s + cResult;
		}
	}
	else
	{
		nRet = 0 ;
	}

    return s;
}

int InstallForLoad( BYTE szData[] , int nLen )
{
    unsigned char D[20] , S[200] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 20 ) ;
	memset( S , 0x00 , 200 ) ;

    S[0] = 0x80 ;
    S[1] = 0xE6 ;
    S[2] = 0x02 ;
	S[3] = 0x00 ;
    S[4] = nLen ;	
	memcpy( &S[5] , &szData[0] , nLen ) ;

	L = SCManager.m_SCardTransmit_Byte(nLen+5,&S[0],&D[0]);

	if ( L < 1 ) 
		return -1 ;
	
	memset(RetData,0x00,4);
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
	
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 20 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	else if (SW1 == 0x90 )
	{
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	
	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
	
    return nRet;
}

int Load( BYTE szData[] , int P1 , int P2 , int nLen )
{
    unsigned char D[20] , S[256] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 20 ) ;
	memset( S , 0x00 , 256 ) ;

    S[0] = 0x80 ;
    S[1] = 0xE8 ;
    S[2] = P1 ;
	S[3] = P2 ;
	S[4] = nLen ;
	memcpy( &S[5] , &szData[0] , nLen ) ;

	L = SCManager.m_SCardTransmit_Byte(nLen+5,&S[0],&D[0]);
//    L = Send_Data(0, "Card,APDU", 0x40, &S[0], 5+nLen, &D[0], nL1) ;
//	AppendLog( (unsigned char *)"Load Applet" ) ;
//	AppendLog_Byte( S , 5+nLen ) ;
//	AppendLog_Byte( D , 2 ) ;
	if ( L < 1 ) 
		return -1 ;
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 20 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}

	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
    return nRet ;
}

int InitUpdateAandExternalAuth(BYTE Kenc[] , BYTE Kmac[] , BYTE Dest[])
{
	int ll = strlen((char*)Kenc);
	int nRet = 0 , nLen = 0 , nLen1 = 0 , L = 0 ;
	BYTE HostRandom[10] , CardRandom[10] , MAC_Data[10] , RetData[4] , CardCryptogram[10] ;
	BYTE S[48] , D[128] , szTemporary[20] , szSessionKey[20] , szResult[20] ;
	BYTE szData[20] ;

	SCManager.wrt_logfile(" ",0,HostRandom);
	SCManager.wrt_logfile("=============================================================",0,HostRandom);
	memset( RetData , 0x00 , 4 ) ;
	memset( S , 0x00 , 48 ) ;
	memset( D , 0x00 , 128 ) ;
	memset( HostRandom , 0x00 , 10 ) ;
	memset( CardRandom , 0x00 , 10 ) ;
	memset( MAC_Data , 0x00 , 10 ) ;
	memset( CardCryptogram , 0x00 , 10 ) ;
	memset( szSessionKey , 0x00 , 20 ) ;

	srand(0xff) ;
	for ( int i = 0 ; i < 8 ; i++ )
		HostRandom[i] = rand() % 0xff ;

	SCManager.wrt_logfile("HostRandom",8,HostRandom);
	//00 A4 00 00 02 3F 00
	S[0] = 0x80 ;
	S[1] = 0x50 ;	// Init Update Instruction
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x08 ;
	memcpy( &S[5] , &HostRandom[0] , 8 ) ;
	nLen = 13 ;
	
	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	memcpy( &RetData[0] , &D[nRet-2] , 2 ) ;

    if ( nRet < 1 )
	{
		SCManager.wrt_logfile("Init Update Error",0,D);
		return -100 ;
	}

	unsigned char OKValue[4] ;
	int SW1 = 0 , SW2 = 0 ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;

	SW1 = RetData[0] ;
	SW2 = RetData[1] ;

    if ( SW1 == 0x61 )
	{
        nRet = GetResponse_Data(SW2, &Dest[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	else if ((SW1 == 0x90 ) && (nRet > 2))
	{
		memcpy( &Dest[0] , &D[0] , nRet ) ;
	}
    else
	{
        nRet = 0 ;
		return nRet ;
	}
	
	
	// Host Random은 이미 구함 // Host Random
	memcpy( CardRandom		, &Dest[0x0c] , 8 ) ;
	memcpy( CardCryptogram	, &Dest[0x14] , 8 ) ;
	memset( szTemporary , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;
	memset( szData , 0x00 , 20 ) ;
	
	SCManager.wrt_logfile("CardCryptogram",8,CardCryptogram);
	SCManager.wrt_logfile("CardRandom",8,CardRandom);
	SCManager.wrt_logfile("HostRandom",8,HostRandom);
	//	SCManager.wrt_logfile("Kenc",16,Kenc);

	nRet = SessionKeyGeneration_SCP02( CardRandom , HostRandom , Kenc , szSessionKey ) ;
	//nRet = SessionKeyGeneration( CardRandom , HostRandom , Kenc , szSessionKey ) ;
	//AppendLog_Byte( szSessionKey , 8 ) ;

	memcpy( szData		, HostRandom , 8 ) ;	// generate card cryptogram data
	memcpy( &szData[8]	, CardRandom , 8 ) ;

	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;
	
	SCManager.wrt_logfile("szResult",8,szResult);
	//AppendLog_Byte( szResult , 8 ) ;
	
	if ( memcmp( szResult , CardCryptogram , 8 ) != 0 )
	{
		AfxMessageBox("Crypto Error") ;
		return -1 ;
	}
	

	memset( szData , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;

	memcpy( szData		, CardRandom , 8 ) ;	// generate input data for host cryptogram data
	memcpy( &szData[8]	, HostRandom , 8 ) ;

	nRet = VOP_MAC( szResult , szData , szSessionKey , 16 ) ;

	//AppendLog_Byte( szResult , 8 ) ;

	memset( S , 0x00 , 48 ) ;
	S[0] = 0x84 ;
	S[1] = 0x82 ;
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x10 ;
	memcpy( &S[5] , &szResult[0] , 8 ) ; 

	memset( szSessionKey , 0x00 , 20 ) ;

	nRet = MAC_KeyGeneration_SCP02( CardRandom , HostRandom , Kmac , szSessionKey ) ;
	//nRet = SessionKeyGeneration( CardRandom , HostRandom , Kmac , szSessionKey ) ;


	memset( szResult , 0x00 , 20 ) ;
	nRet = VOP_MAC_SCP02( szResult , S , szSessionKey , 13 ) ;
	//nRet = VOP_MAC( szResult , S , szSessionKey , 13 ) ;
	memcpy( &S[13] , szResult , 8 ) ;
	
	nLen = 21 ;

	nRet = SCManager.wrt_logfile("InitUpdateAandExternalAuth_2",0,D) ;
	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);

    if ( nRet < 1 )
	{
		SCManager.wrt_logfile("InitUpdateAandExternalAuth_2 Error",0,D);
		return -100 ;
	}
	memcpy( &RetData[0] , &D[0] , 2 ) ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
    if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		memcpy( &Dest[0] , &D[2] , nLen ) ;

	
	return nRet ;
}

int DeleteApplet(unsigned char szData[] , int  nLen  )
{
    unsigned char D[20] , S[200] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 20 ) ;
	memset( S , 0x00 , 200 ) ;

    S[0] = 0x80 ;
    S[1] = 0xE4 ;
    S[2] = 0x00 ;

	//D410659010002100 myBi
	if (    (szData[0] == 0xD4) && (szData[1] == 0x10) && (szData[2] == 0x65)
		 && (szData[3] == 0x90) && (szData[4] == 0x10) && (szData[5] == 0x00) )
	{	//myBi
		S[3] = 0x80 ;
	}
	//D4 10 65 09 90 00 50
	//else if (    (szData[0] == 0xD4) && (szData[1] == 0x10) && (szData[2] == 0x65)
	//	 && (szData[3] == 0x09) && (szData[4] == 0x90) && (szData[5] == 0x00) && (szData[6] == 0x50) ) 
	//{
	//	S[3] = 0x04 ;
	//}
	else //이외
	{
		S[3] = 0x00 ;
	}

    S[4] = nLen+2 ;
	S[5] = 0x4f ;
	S[6] = nLen ;
	memcpy( &S[7] , &szData[0] , nLen ) ;
	BYTE reslt[30]={0,};
	BCDToStr(S,nLen+7,reslt);
//  L = Send_Data(0, "Card,APDU", 0x40, &S[0], 7+nLen, &D[0], nL1) ;
	nRet = SCManager.m_SCardTransmit_Byte(nLen+7,&S[0],&D[0]);
//	AppendLog( (unsigned char *)"DeleteApplet" ) ;
//	AppendLog_Byte( S , 5+nLen ) ;
//	AppendLog_Byte( D , 2 ) ;
	if ( nRet < 1 ) 
		return -1 ;
	memcpy( &RetData[0] , &D[nRet-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 20 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
    return nRet ;
}
int Register( BYTE szData[] , int nLen )
{
    unsigned char D[20] , S[256] , RetData[4] ;
    int i = 0 , nL1 = 20 , L = 0 , SW1 = 0 , SW2 = 0 , nRet = 0 , nLen1 = 0 ;
    
	memset( D , 0x00 , 20 ) ;
	memset( S , 0x00 , 256 ) ;

    S[0] = 0x80 ;
    S[1] = 0xE6 ;
    S[2] = 0x0c ;
	S[3] = 0x00 ;
	S[4] = nLen ;
	memcpy( &S[5] , &szData[0] , nLen ) ;
	CString find;
	BYTE temp[MAX_PATH];
	memset(temp,0,MAX_PATH);
	BCDToStr(S,nLen+5,temp);

	L = SCManager.m_SCardTransmit_Byte(nLen+5,&S[0],&D[0]);

//  L = Send_Data(0, "Card,APDU", 0x40, &S[0], 5+nLen, &D[0], nL1) ;
//	AppendLog( (unsigned char *)"Register Applet" ) ;
//	AppendLog_Byte( S , 5+nLen ) ;
//	AppendLog_Byte( D , 2 ) ;
	if ( L < 1 ) 
		return -1 ;
	memcpy( &RetData[0] , &D[L-2] , 2 ) ;
	unsigned char OKValue[4] ;
	OKValue[0] = 0x90 ;
	OKValue[1] = 0x00 ;
	SW1 = RetData[0] ;
	SW2 = RetData[1] ;
    if ( SW1 == 0x61 )
	{
		memset( D , 0x00 , 20 ) ;
        nRet = GetResponse_Data(SW2, &D[0]) ;
		RetData[0] = 0x90 ;
		RetData[1] = 0x00 ;
	}
	if ( memcmp( &RetData[0] , &OKValue[0] , 2 ) == 0 )
		nRet = 1 ;
	else
		nRet = 0 ;
    return nRet ;
}


////////////////////////////////////////////////////////////////////////////////////////////
int Man_VOP_MAC(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum )
{
	int i;
	int nBlk;
	BYTE Block[1024] ;
	BYTE MSBKey[20] ;
	BYTE Source[20];

	memset(Source, 0x00, 20);
	memset(Block, 0x00, 1024);
	memcpy(Block, PBlock, nNum);

	memset( MSBKey , 0x00 , 20 ) ;
	memcpy( MSBKey , (char *)&Key[0] , 16 ) ;
	if ( (nNum % 16) == 0 )
		nBlk = ( nNum / 16 ) + 1 ;
	else
		nBlk = ( nNum / 16 ) + 1 ;
	Block[nNum] = 0x80 ;
//---------------------------

	for(i=0;i<nBlk;i++)
	{
		Xor(Source,Block+i*16,16);
		Encipher(Source,Key,Source);
	}
	memcpy( Sv , Source , 16 );	
	return 1 ;
}

int Man_SessionKeyGeneration( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	BYTE szData[20] ;
	BYTE szData2[20] ;
	BYTE szTEMP[20];

	memset( szData , 0x00 , 20 ) ;
	memset( szTEMP , 0x00 , 20 ) ;
	memcpy( szData , &szCardRandom[0] , 16 ) ;
	SCManager.wrt_logfile("szCardRandom",16,szCardRandom);
	//SCManager.wrt_logfile("szKey",16,szKey);
	SCManager.Seed_Encrypt(0, szData, 16, szKey);
	SCManager.wrt_logfile("Result 1",16,szData);

	memset( szData2 , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;
	memcpy( szData2 , &szHostRandom[0] , 16 ) ;
	SCManager.wrt_logfile("szHostRandom",16,szHostRandom);
	SCManager.wrt_logfile("Result 1",16,szData);
	SCManager.Seed_Encrypt(0, szData2, 16, szData);
	SCManager.wrt_logfile("Session Key",16,szData2);

	memcpy( szResult, szData2, 16);
	return 1 ;
}

int Man_CardCryptogram( BYTE szSessionKey[] , BYTE szCardRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	BYTE szData[20] ;
	BYTE szData2[20] ;
	BYTE szTEMP[20];

	memset( szData , 0x00 , 20 ) ;
	memset( szTEMP , 0x00 , 20 ) ;
	memcpy( szData , &szKey[0] , 16 ) ;
	SCManager.Seed_Encrypt(0, szKey, 16, szSessionKey);

	memset( szData2 , 0x00 , 20 ) ;
	memset( szTEMP , 0x00 , 20 ) ;
	memcpy( szData2 , &szCardRandom[0] , 16 ) ;
	SCManager.Seed_Encrypt(0, szData2, 16, szKey);

	memcpy( szResult, szData2, 16);
	return 1 ;
}

int Man_Authentication(BYTE szKey[])
{
	int i;
	BYTE HostRandom[20], szCardRandom[20], szSessionKey[20], szSessionCrypto[20], szExtAuthCrypto[20];
	int SW1 = 0, SW2 =0;
	BYTE szData[20] ;
	int nRet = 0 , nLen = 0;
	BYTE S[48] , D[128];
	
	
	//File Select - 00A4040007D4106511935450
	memset(S, 0x00, 48);
	SCManager.wrt_logfile("=================================",0,S);
	S[0] = 0x00 ;
	S[1] = 0xA4 ;
	S[2] = 0x04 ;
	S[3] = 0x00 ;
	S[4] = 0x07 ;
	S[5] = 0xD4 ;  S[6] = 0x10 ;  S[7] = 0x65 ; S[8] = 0x11 ;
	S[9] = 0x93 ;  S[10] = 0x54 ; S[11] = 0x50 ; 
	nLen = 12;

	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	if (D[0] != 0x90)
	{
		AfxMessageBox("Get Challenge Error");
		return 0;
	}

	//Request CardRandom - Get Challenge
	//00 84 00 00 10
	memset(S, 0x00, 48);
	S[0] = 0x00 ;
	S[1] = 0x84 ;
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x10 ;
	nLen = 5;

	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	if (D[16] == 0x90)
	{
		memset(szCardRandom, 0x00, 20);
		memcpy(&szCardRandom[0], &D[0], 16);
	}
	else if (D[0] == 0x61)
	{
		SW2 = D[1];
		memset( D , 0x00 , 100 ) ;
        GetResponse_Data(SW2, &D[0]) ;

		memset(szCardRandom, 0x00, 20);
		memcpy(&szCardRandom[0], &D[0], 16);
	}
	else
	{
		AfxMessageBox("Get Challenge Error");
		return 0;
	}

	//Make HostRandom
	memset(HostRandom, 0x00, 20);
	srand(0xff) ;
	for ( i = 0 ; i < 16 ; i++ )
		HostRandom[i] = rand() % 0xff ;
	
	//SessionKey Create
	memset(szSessionKey, 0x00, 20);
	Man_SessionKeyGeneration( szCardRandom, HostRandom, szKey, szSessionKey);

	//Session Key Cryptogram
	memset(szSessionCrypto, 0x00, 20);
	SCManager.wrt_logfile("szSessionKey",16,szSessionKey);
	SCManager.wrt_logfile("szCardRandom",16,szCardRandom);
	memcpy(szSessionCrypto, szCardRandom, 16);
	SCManager.Seed_Encrypt( 0, szSessionCrypto, 16, szSessionKey);
	SCManager.wrt_logfile("szSessionCrypto",16,szSessionCrypto);

	//Create Session
	//90 8A 00 81 14
	memset(S, 0x00, 48);
	S[0] = 0x90 ;
	S[1] = 0x8A ;
	S[2] = 0x00 ;
	S[3] = 0x82 ;	//Issuer Key =81, User Key=82
	S[4] = 0x14 ;

	memcpy(&S[5],  &HostRandom[0], 16);
	memcpy(&S[21], szSessionCrypto, 4);
	nLen = 25;

	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	
	if (D[0] != 0x90)
	{
		AfxMessageBox("Create Session Error");
		return 0;
	}

	//Request CardRandom - Get Challenge
	//00 84 00 00 10
	memset(S, 0x00, 48);
	S[0] = 0x00 ;
	S[1] = 0x84 ;
	S[2] = 0x00 ;
	S[3] = 0x00 ;
	S[4] = 0x10 ;
	nLen = 5;

	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	if (D[16] == 0x90)
	{
		memset(szCardRandom, 0x00, 20);
		memcpy(&szCardRandom[0], &D[0], 16);
	}
	else if (D[0] == 0x61)
	{
		SW2 = D[1];

		memset( D , 0x00 , 100 ) ;
        GetResponse_Data(SW2, &D[0]) ;

		memset(szCardRandom, 0x00, 20);
		memcpy(&szCardRandom[0], &D[0], 16);
	}
	else
	{
		AfxMessageBox("Get Challenge Error");
		return 0;
	}

	//Make External Cryptogram
	memset(szData, 0x00, 20);
	memcpy(&szData[0], &szKey[0], 16);
	SCManager.Seed_Encrypt( 0, szData, 16, szSessionKey);

	memset(szExtAuthCrypto, 0x00, 20);
	memcpy(&szExtAuthCrypto[0], &szCardRandom[0], 16);
	SCManager.Seed_Encrypt( 0, szExtAuthCrypto, 16, szData);

	//External Authentication
	//00 82 00 81 04
	memset(S, 0x00, 48);
	S[0] = 0x00 ;
	S[1] = 0x82 ;
	S[2] = 0x00 ;
	S[3] = 0x81 ;	//Issuer Key =81, User Key=82
	S[4] = 0x04 ;

	memcpy(&S[5],  &szExtAuthCrypto[0], 4);
	nLen = 9;

	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	
	if (D[0] != 0x90)
	{
		AfxMessageBox("External Auth Error");
		return 0;
	}

	/*
	//00 DA 00 11 08 02 00 01 07 10 00 00 29
	memset(S, 0x00, 48);
	S[0] = 0x00 ;
	S[1] = 0xDA ;
	S[2] = 0x00 ;
	S[3] = 0x11 ;	//Issuer Key =81, User Key=82
	S[4] = 0x08 ;

	S[5] = 0x02 ;
	S[6] = 0x00 ;
	S[7] = 0x01 ;
	S[8] = 0x07 ;	//Issuer Key =81, User Key=82
	S[9] = 0x10 ;

	S[10] = 0x00 ;
	S[11] = 0x00 ;
	S[12] = 0x29 ;
	
	nLen = 13;
	nRet = SCManager.m_SCardTransmit_Byte(nLen,&S[0],&D[0]);
	
	if (D[0] != 0x90)
	{
		AfxMessageBox("pUT daTA eRROR");
		return 0;
	}
	*/

	return 1;
}


#include "stdafx.h"
#include "des.h"
extern void StrToBCD(LPSTR& StrData, int BCDNum, BYTE* Result) ;

static  void Init_bit_tab(unsigned char *dest, unsigned char *source, unsigned char n);
static  unsigned char puissance(unsigned char puissance);
static  void Bin_to_Hex(char *vect, char *source);
static  void Vect_Permutation(unsigned char *vect, unsigned char n_vect,
                           unsigned char* regle, unsigned char n_regle);
void    Xor(unsigned char *vect1, unsigned char *vect2, unsigned char nbre_bit);
static  void S_Box_Calc(unsigned char *vect);
static  void Init_4bit_tab(unsigned char *dest, unsigned char *source);
static  void Left_shifts(unsigned char *vect, unsigned char n);
static  void Calcul_sous_cles(unsigned char *K);

extern void BCDToStr(BYTE* BCDData, int BCDNum, BYTE* Result) ;

unsigned char IP[64] =
{
    58,50,42,34,26,18,10,2,
    60,52,44,36,28,20,12,4,
    62,54,46,38,30,22,14,6,
    64,56,48,40,32,24,16,8,
    57,49,41,33,25,17,9,1,
    59,51,43,35,27,19,11,3,
    61,53,45,37,29,21,13,5,
    63,55,47,39,31,23,15,7
};

unsigned char IPinv[64]=
{
    40,8,48,16,56,24,64,32,
    39,7,47,15,55,23,63,31,
    38,6,46,14,54,22,62,30,
    37,5,45,13,53,21,61,29,
    36,4,44,12,52,20,60,28,
    35,3,43,11,51,19,59,27,
    34,2,42,10,50,18,58,26,
    33,1,41,9,49,17,57,25
};

unsigned char E[48]=
{
    32,1,2,3,4,5,
    4,5,6,7,8,9,
    8,9,10,11,12,13,
    12,13,14,15,16,17,
    16,17,18,19,20,21,
    20,21,22,23,24,25,
    24,25,26,27,28,29,
    28,29,30,31,32,1
};

unsigned char S1[64]=
{
    14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7,
    0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8,
    4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0,
    15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13
};

unsigned char S2[64]=
{
    15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10,
    3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5,
    0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15,
    13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9
};

unsigned char S3[64]=
{
    10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8,
    13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1,
    13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7,
    1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12
};

unsigned char S4[64]=
{
    7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15,
    13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9,
    10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4,
    3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14
};

unsigned char S5[64]=
{
    2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9,
    14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6,
    4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14,
    11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3
};

unsigned char S6[64]=
{
    12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11,
    10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8,
    9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6,
    4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13
};

unsigned char S7[64]=
{
    4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1,
    13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6,
    1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2,
    6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12
};

unsigned char S8[64]=
{
    13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7,
    1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2,
    7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8,
    2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11
};


unsigned char P[32]=
{
    16,7,20,21,
    29,12,28,17,
    1,15,23,26,
    5,18,31,10,
    2,8,24,14,
    32,27,3,9,
    19,13,30,6,
    22,11,4,25
};


unsigned char PC1[56] =
{
    57,49,41,33,25,17,9,
    1,58,50,42,34,26,18,
    10,2,59,51,43,35,27,
    19,11,3,60,52,44,36,
    63,55,47,39,31,23,15,
    7,62,54,46,38,30,22,
    14,6,61,53,45,37,29,
    21,13,5,28,20,12,4
};


unsigned char PC2[48] =
{
    14,17,11,24,1,5,
    3,28,15,6,21,10,
    23,19,12,4,26,8,
    16,7,27,20,13,2,
    41,52,31,37,47,55,
    30,40,51,45,33,48,
    44,49,39,56,34,53,
    46,42,50,36,29,32
};


unsigned char LS[17] = { 0,1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1 };


unsigned char Ki[17][49];

int ConvertData( char szT )
{
	int nRet = 0 ;
	switch (szT)
	{
		case '0' : nRet = 0 ; break ;
		case '1' : nRet = 1 ; break ;
		case '2' : nRet = 2 ; break ;
		case '3' : nRet = 3 ; break ;
		case '4' : nRet = 4 ; break ;
		case '5' : nRet = 5 ; break ;
		case '6' : nRet = 6 ; break ;
		case '7' : nRet = 7 ; break ;
		case '8' : nRet = 8 ; break ;
		case '9' : nRet = 9 ; break ;
		case 'a' : case 'A' : nRet = 10 ; break ;
		case 'b' : case 'B' : nRet = 11 ; break ;
		case 'c' : case 'C' : nRet = 12 ; break ;
		case 'd' : case 'D' : nRet = 13 ; break ;
		case 'e' : case 'E' : nRet = 14 ; break ;
		case 'f' : case 'F' : nRet = 15 ; break ;
	}
	return nRet ;
}

void Init_bit_tab(unsigned char *dest, unsigned char *source, unsigned char n)
{
    unsigned char masque, i, j;

    for (i=0;i<n;i++)
    {
        masque=0x80;
        for (j=0;j<8;j++)
        {
             dest[8*i+j] = (source[i] & masque) >> (7-j);
             masque >>= 1;
        }
    }
}

void Bin_to_Hex(char *vect, char *source)
{
    unsigned char i, j, masque;

    memset(vect, 0, 8);
    for (i=0; i <8; i++)
    {
        masque=7;
        for (j=0; j<8; j++)
        {
            vect[i] += (puissance(masque)) * source[i*8+j];
            --masque;
        }
    }
}

unsigned char puissance(unsigned char puissance)
{
    unsigned char res = 1, i;

    for (i=1 ; i <= puissance; i++)
         res *= 2;

    return(res);
}

void Vect_Permutation(BYTE *vect,BYTE n_vect,BYTE *regle,BYTE n_regle)
{					 // Source,Dest				// table
    unsigned char buff[65],i;

    memset(buff, 0, 65);
    memcpy(buff, vect, n_vect);

    for (i=0; i<n_regle; i++)
        vect[i] = buff[regle[i]-1];
}

void InVect_Permutation(BYTE *vect,BYTE n_vect,BYTE *regle,BYTE n_regle)
{					 // Source,Dest				// table
    unsigned char buff[65],i;

    memset(buff, 0, 65);
    memcpy(buff, vect, n_vect);

    for (i=0; i<n_regle; i++)
        vect[regle[i]-1] = buff[i];
}

void S_Box_Calc(unsigned char *vect)
{
    unsigned char *S_Box[8];
    unsigned lig, col, i;

    S_Box[0]=S1;
    S_Box[1]=S2;
    S_Box[2]=S3;
    S_Box[3]=S4;
    S_Box[4]=S5;
    S_Box[5]=S6;
    S_Box[6]=S7;
    S_Box[7]=S8;

    for (i=0;i<8;i++)
    {
        col= 8*vect[1+6*i] + 4*vect[2+6*i] + 2*vect[3+6*i] + vect[4+6*i];
        lig= 2*vect[6*i] + vect[5+6*i];
        Init_4bit_tab(&vect[4*i], &S_Box[i][col+lig*16]);
    }
}


void Init_4bit_tab(unsigned char *dest,unsigned char *source)
{
    unsigned char masque, i;

    masque=0x08;
    for (i=0; i<4; i++)
    {
        dest[i] = (*source & masque)>>(3-i);
        masque >>= 1;
    }
}


void Xor(unsigned char *vect1, unsigned char *vect2, unsigned char nbre_bit)
{
    unsigned char i;

    for (i=0; i<nbre_bit; i++)
        vect1[i] ^= vect2[i];
}

void Left_shifts(unsigned char *vect, unsigned char n)
{
    unsigned char i, sauve28, sauve0;

    for (i=0; i<n; i++)
    {
		// <------
        sauve0 = vect[0];
        memcpy(vect, &vect[1], 27);
        vect[27] = sauve0;

        sauve28 = vect[28];
        memcpy(&vect[28], &vect[29], 27);
        vect[55] = sauve28;
    }
}

void Calcul_sous_cles(unsigned char *K)
{
    unsigned char i;
    unsigned char Kb[65], inter_key[57];

    Init_bit_tab(&Kb[1], K, 8);
    Vect_Permutation(&Kb[1], 64, PC1, 56);

    for (i=1; i<=16; i++)
    {
        Left_shifts(&Kb[1], LS[i]);
        memcpy(&inter_key[1], &Kb[1], 56);
        Vect_Permutation(&inter_key[1], 56, PC2, 48);
        memcpy(&Ki[i][1], &inter_key[1], 48);
    }
}

int Encipher_DES(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	int i = 0 ;
	memset( Kl , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;

	DES(ENCRYPT, (char *)Source, Kl, (char *)Result, 8);
	return 0 ;
}

int Decipher_DES(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	int i = 0 , j = 0 ;
	memset( Kl , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	DES(DECRYPT, (char *)Source, Kl, (char *)Result, 8);
	return 0 ;
}

//int Encipher(BYTE G_FAR * Source, BYTE G_FAR * Key, WORD8* Result)
int Encipher(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;

	//BYTE szRe1[20];
	//CString  Temp;

	int i = 0 , j = 0 ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;

	DES(ENCRYPT, (char *)Source, Kl, (char *)Result, 8);
	//BCDToStr( &Result[0] , 8 , &szRe1[0] ) ;
	//Temp = szRe1;
	//AfxMessageBox(Temp);

	DES(DECRYPT, (char *)Result, Kr, (char *)Result, 8);
	//BCDToStr( &Result[0] , 8 , &szRe1[0] ) ;
	//Temp = szRe1;
	//AfxMessageBox(Temp);
	
	DES(ENCRYPT, (char *)Result, Kl, (char *)Result, 8);
	//BCDToStr( &Result[0] , 8 , &szRe1[0] ) ;
	//Temp = szRe1;
	//AfxMessageBox(Temp);

	return 0 ;
}

int Decipher(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	int i = 0 , j = 0 ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;
	DES(DECRYPT, (char *)Source, Kl, (char *)Result, 8);
	DES(ENCRYPT, (char *)Result, Kr, (char *)Result, 8);
	DES(DECRYPT, (char *)Result, Kl, (char *)Result, 8);
	return 0 ;
}


int Encipher_16(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	char TempKl[16] , TempKr[16] ;
	int i = 0 , j = 0 ;

	memset( TempKl , 0x00 , 16 ) ;
	memset( TempKr , 0x00 , 16 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;
//-----------------------------
	DES(ENCRYPT, (char *)Source, Kl, (char *)TempKl, 8);
	DES(DECRYPT, (char *)TempKl, Kr, (char *)TempKl, 8);
	DES(ENCRYPT, (char *)TempKl, Kl, (char *)TempKl, 8);

//-----------------------------
	DES(ENCRYPT, (char *)Source, Kr, (char *)TempKr, 8);
	DES(DECRYPT, (char *)TempKr, Kl, (char *)TempKr, 8);
	DES(ENCRYPT, (char *)TempKr, Kr, (char *)TempKr, 8);

	memcpy( (char *)&Result[0] , (const char *)&TempKl[0] , 8 ) ;
	memcpy( (char *)&Result[8] , (const char *)&TempKr[0] , 8 ) ;

	return 0 ;
}

int Decipher_16(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	int i = 0 , j = 0 ;
	char TempKl[16] , TempKr[16] ;

	memset( Kl , 0x00 , 16 ) ;
	memset( TempKl , 0x00 , 16 ) ;
	memset( TempKr , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;

	DES(DECRYPT, (char *)Source, Kl, (char *)TempKl, 8);
	DES(ENCRYPT, (char *)TempKl, Kr, (char *)TempKl, 8);
	DES(DECRYPT, (char *)TempKl, Kl, (char *)TempKl, 8);

	DES(DECRYPT, (char *)Source, Kr, (char *)TempKr, 8);
	DES(ENCRYPT, (char *)TempKr, Kl, (char *)TempKr, 8);
	DES(DECRYPT, (char *)TempKr, Kr, (char *)TempKr, 8);
	
	memcpy( (char *)&Result[0] , (const char *)&TempKl[0] , 8 ) ;
	memcpy( (char *)&Result[8] , (const char *)&TempKr[0] , 8 ) ;
	return 0 ;
}

int Encipher_TowKey(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	char TempKl[16] , TempKr[16] ;
	int i = 0 , j = 0 ;

	memset( TempKl , 0x00 , 16 ) ;
	memset( TempKr , 0x00 , 16 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;
//-----------------------------
	DES(ENCRYPT, (char *)Source, Kl, (char *)TempKl, 8);
	DES(DECRYPT, (char *)TempKl, Kr, (char *)TempKl, 8);
	DES(ENCRYPT, (char *)TempKl, Kl, (char *)TempKl, 8);

//-----------------------------
	DES(ENCRYPT, (char *)&Source[8], Kl, (char *)TempKr, 8);
	DES(DECRYPT, (char *)TempKr, Kr, (char *)TempKr, 8);
	DES(ENCRYPT, (char *)TempKr, Kl, (char *)TempKr, 8);

	memcpy( (char *)&Result[0] , (const char *)&TempKl[0] , 8 ) ;
	memcpy( (char *)&Result[8] , (const char *)&TempKr[0] , 8 ) ;

	return 0 ;
}

int Decipher_TwoKey(BYTE  * Source, BYTE  * Key, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	int i = 0 , j = 0 ;
	char TempKl[16] , TempKr[16] ;

	memset( Kl , 0x00 , 16 ) ;
	memset( TempKl , 0x00 , 16 ) ;
	memset( TempKr , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	for ( i = 0 ; i < 8 ; i++ )
		Kl[i] = Key[i] ;
	for ( i = 8 , j = 0 ; i < 16 ; i++ )
		Kr[j++] = Key[i] ;

	DES(DECRYPT, (char *)Source, Kl, (char *)TempKl, 8);
	DES(ENCRYPT, (char *)TempKl, Kr, (char *)TempKl, 8);
	DES(DECRYPT, (char *)TempKl, Kl, (char *)TempKl, 8);

	DES(DECRYPT, (char *)&Source[8], Kl, (char *)TempKr, 8);
	DES(ENCRYPT, (char *)TempKr, Kr, (char *)TempKr, 8);
	DES(DECRYPT, (char *)TempKr, Kl, (char *)TempKr, 8);
	
	memcpy( (char *)&Result[0] , (const char *)&TempKl[0] , 8 ) ;
	memcpy( (char *)&Result[8] , (const char *)&TempKr[0] , 8 ) ;
	return 0 ;
}

void DES(BYTE cryp_decrypt, LPSTR Data, LPSTR K, LPSTR Des_res, int Num)
{
    unsigned char right32_bit[32], i;
    unsigned char Data_B[81];
	unsigned char Data_O[9] = {0x00,};
	memcpy(Data_O, Data, Num);

	if ( Num != 8 )
	{
		Data_O[Num] = 0x00;
	}

    Init_bit_tab(&Data_B[1],(BYTE *)Data_O, 8);
    Vect_Permutation(&Data_B[1], 64, IP, 64);

    Calcul_sous_cles((BYTE *)K);

    for (i=1; i<=15; i++)
    {
        memcpy(right32_bit, &Data_B[33], 32);
        Vect_Permutation(&Data_B[33], 32, E, 48);

        switch(cryp_decrypt)
        {
            case ENCRYPT : Xor(&Data_B[33], &Ki[i][1], 48);    break;
            case DECRYPT : Xor(&Data_B[33], &Ki[17-i][1], 48); break;
        }

        S_Box_Calc(&Data_B[33]);
        Vect_Permutation(&Data_B[33], 32, P, 32);
        Xor(&Data_B[33], &Data_B[1], 32);
        memcpy(&Data_B[1], right32_bit, 32);
    }


    memcpy(right32_bit, &Data_B[33], 32);
    Vect_Permutation(&Data_B[33], 32, E, 48);

    if (cryp_decrypt==ENCRYPT)
        Xor(&Data_B[33], &Ki[16][1], 48);
    else
        Xor(&Data_B[33], &Ki[1][1], 48);

    S_Box_Calc(&Data_B[33]);
    Vect_Permutation(&Data_B[33], 32, P, 32);
    Xor(&Data_B[1], &Data_B[33], 32);
    memcpy(&Data_B[33], right32_bit, 32);
    Vect_Permutation(&Data_B[1], 64, IPinv, 64);

    Bin_to_Hex(Des_res,(char *) &Data_B[1]);
}
/*
void MAC(BYTE *Sv,BYTE *PBlock,BYTE *Key,int nNum)
{
	 int i;
	 int nBlk;
	 BYTE* Block = new BYTE[nNum+9];
	 memset(Block, 0x00, nNum+9);
	 memcpy(Block, PBlock, nNum);

	 if ( (nNum % 8) == 0 )
	 {
		 nBlk = nNum / 8;
	 }
	 else
	 {
		 nBlk = ( nNum / 8 ) + 1;
		 Block[nNum] = 0x80; 
	 }

	 for(i=0;i<nBlk;i++)
	 {
		Xor(Sv,Block+i*8,8);
		DES(ENCRYPT,(LPSTR)Sv,(LPSTR)Key,(LPSTR)Sv,8);
	 }
}
*/
void Sign(BYTE *Sv,BYTE *PBlock,BYTE *Key,int nNum)
{
	 int i;
	 int nBlk;
	 BYTE* Block = new BYTE[nNum+9];
	 memset(Block, 0x00, nNum+9);
	 memcpy(Block, PBlock, nNum);

	 if ( (nNum % 8) == 0 )
	 {
		 nBlk = nNum / 8;
	 }
	 else
	 {
		 nBlk = ( nNum / 8 ) + 1;
		 Block[nNum] = 0xFF;
	 }

	 for(i=0;i<nBlk;i++)
	 {
		Xor(Sv,Block+i*8,8);
		DES(ENCRYPT,(LPSTR)Sv,(LPSTR)Key,(LPSTR)Sv,8);
	 }
}

void CRYCKS(BYTE *PBlock,int nNum,BYTE *Key,BYTE *CRYCKS)
{
	int i;
	int nBlk;
	BYTE* Block = new BYTE[nNum+9];
	BYTE* Result = new BYTE[9];

	memset(Block, 0x00, nNum+9);
	memset(Result, 0x00, 9);

	memcpy(Block, PBlock, nNum);

	if ( (nNum % 8) == 0 )
		nBlk = nNum / 8;
	else
	{
		nBlk = ( nNum / 8 ) + 1;
		Block[nNum] = 0x00;
	}

	for(i=0;i<nBlk;i++)
	{
		Xor(Result,Block+i*8,8);
		Encipher((unsigned char *)Result,(unsigned char *)Key,(unsigned char *)Result);
	}
	memcpy((char *)&CRYCKS[0] , (char *)&Result[5] , 3 ) ;
	delete [] Block ;
	delete [] Result ;
}

int MAC(WORD  * Sv,BYTE  * PBlock,BYTE  * Key,int nNum)
{
	 int i;
	 int nBlk;
	 BYTE* Block = new BYTE[nNum+9];
	 BYTE* MSBKey = new BYTE[9];
	 BYTE* Source = new BYTE[nNum+9];
	 memset(Block, 0x00, nNum+9);
	 memset(Source, 0x00, nNum+9);
	 memcpy(Block, PBlock, nNum);
	 memset( MSBKey , 0x00 , 9 ) ;
	 memcpy( MSBKey , (char *)&Key[0] , 8 ) ;
/*	 if ( (nNum % 8) == 0 )
		 nBlk = nNum / 8;
	 else
	 {
		 nBlk = ( nNum / 8 ) + 1;
		 Block[nNum] = 0x80;
	 }
*/
	nBlk = nNum / 8;

	for(i=0;i<nBlk-1;i++)
	{
		Xor(Source,Block+i*8,8);
		DES(ENCRYPT,(LPSTR)Source,(LPSTR)MSBKey,(LPSTR)Source,8);
	}
	Xor(Source,Block+i*8,8);
	Encipher((unsigned char *)Source,(unsigned char *)Key,(unsigned char *)Sv);

	delete [] Block ;
	delete [] MSBKey ;
	delete [] Source ;
	return 1 ;
}

int Encipher_40(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Source1[50] , Temp[100] ;
	char Temp1[16] , Temp2[16] , Temp3[16] , Temp4[16] , Temp5[16] , Temp6[16];
	int i = 0 , j = 0 ;
	// BNI Key
	memset( Source1 , 0x00 , 50 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;

	memset( Temp1 , 0x00 , 16 ) ;memset( Temp2 , 0x00 , 16 ) ;memset( Temp3 , 0x00 , 16 ) ;memset( Temp4 , 0x00 , 16 ) ;
	memset( Temp5 , 0x00 , 16 ) ;memset( Temp6 , 0x00 , 16 ) ;

	memcpy( (char *)&Source1[0] , (char *)&Source[0] , 7 ) ;
	memcpy( (char *)&Source1[8] , (char *)&Source[7] , 8 ) ;
	memcpy( (char *)&Source1[16] , (char *)&Source[15] , 7 ) ;
	memcpy( (char *)&Source1[24] , (char *)&Source[22] , 8 ) ;
	memcpy( (char *)&Source1[32] , (char *)&Source[30] , 7 ) ;
//-----------------------------
	DES(ENCRYPT, (char *)&Source1[0], Kl, (char *)Temp1, 8);
	DES(DECRYPT, (char *)Temp1, Kr, (char *)Temp1, 8);
	DES(ENCRYPT, (char *)Temp1, Kl, (char *)Temp1, 8);

	DES(ENCRYPT, (char *)&Source1[8], Kl, (char *)Temp2, 8);
	DES(DECRYPT, (char *)Temp2, Kr, (char *)Temp2, 8);
	DES(ENCRYPT, (char *)Temp2, Kl, (char *)Temp2, 8);

	DES(ENCRYPT, (char *)&Source1[16], Kl, (char *)Temp3, 8);
	DES(DECRYPT, (char *)Temp3, Kr, (char *)Temp3, 8);
	DES(ENCRYPT, (char *)Temp3, Kl, (char *)Temp3, 8);

	DES(ENCRYPT, (char *)&Source1[24], Kl, (char *)Temp4, 8);
	DES(DECRYPT, (char *)Temp4, Kr, (char *)Temp4, 8);
	DES(ENCRYPT, (char *)Temp4, Kl, (char *)Temp4, 8);

	DES(ENCRYPT, (char *)&Source1[32], Kl, (char *)Temp5, 8);
	DES(DECRYPT, (char *)Temp5, Kr, (char *)Temp5, 8);
	DES(ENCRYPT, (char *)Temp5, Kl, (char *)Temp5, 8);
//-----------------------------
	memcpy( (char *)&Temp[0] , (const char *)&Temp1[0] , 8 ) ;
	memcpy( (char *)&Temp[8] , (const char *)&Temp2[0] , 8 ) ;
	memcpy( (char *)&Temp[16] , (const char *)&Temp3[0] , 8 ) ;
	memcpy( (char *)&Temp[24] , (const char *)&Temp4[0] , 8 ) ;
	memcpy( (char *)&Temp[32] , (const char *)&Temp5[0] , 8 ) ; // atoi
    for( i =0; i < 40 ; i++ , j+=2) 
        wsprintf( (char *)&Result[j] , "%02x", Temp[i] );
	return 1 ;
}

int Decipher_40(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Source1[50] , Temp[100] ;
	char Temp1[16] , Temp2[16] , Temp3[16] , Temp4[16] , Temp5[16] , Temp6[16] ;
	int i = 0 , j = 0 , nV = 0 ;
	// BNI Key
	for ( i = 0 ; i < 80 ; i++ , j++ )
	{
		nV = ConvertData( Source[i++] ) ;
		nV = nV * 16 ;
		nV = nV + ConvertData( Source[i] ) ;
		Temp[j] = nV ;
	}
	memset( Source1 , 0x00 , 50 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;

	memset( Temp1 , 0x00 , 16 ) ;memset( Temp2 , 0x00 , 16 ) ;memset( Temp3 , 0x00 , 16 ) ;memset( Temp4 , 0x00 , 16 ) ;
	memset( Temp5 , 0x00 , 16 ) ;memset( Temp6 , 0x00 , 16 ) ;

	memcpy( (char *)&Source1[0] , (char *)&Temp[0] , 8 ) ;
	memcpy( (char *)&Source1[8] , (char *)&Temp[8] , 8 ) ;
	memcpy( (char *)&Source1[16] , (char *)&Temp[16] , 8 ) ;
	memcpy( (char *)&Source1[24] , (char *)&Temp[24] , 8 ) ;
	memcpy( (char *)&Source1[32] , (char *)&Temp[32] , 8 ) ;
//-----------------------------
	DES(DECRYPT, (char *)&Source1[0], Kl, (char *)Temp1, 8);
	DES(ENCRYPT, (char *)Temp1, Kr, (char *)Temp1, 8);
	DES(DECRYPT, (char *)Temp1, Kl, (char *)Temp1, 8);

	DES(DECRYPT, (char *)&Source1[8], Kl, (char *)Temp2, 8);
	DES(ENCRYPT, (char *)Temp2, Kr, (char *)Temp2, 8);
	DES(DECRYPT, (char *)Temp2, Kl, (char *)Temp2, 8);

	DES(DECRYPT, (char *)&Source1[16], Kl, (char *)Temp3, 8);
	DES(ENCRYPT, (char *)Temp3, Kr, (char *)Temp3, 8);
	DES(DECRYPT, (char *)Temp3, Kl, (char *)Temp3, 8);

	DES(DECRYPT, (char *)&Source1[24], Kl, (char *)Temp4, 8);
	DES(ENCRYPT, (char *)Temp4, Kr, (char *)Temp4, 8);
	DES(DECRYPT, (char *)Temp4, Kl, (char *)Temp4, 8);

	DES(DECRYPT, (char *)&Source1[32], Kl, (char *)Temp5, 8);
	DES(ENCRYPT, (char *)Temp5, Kr, (char *)Temp5, 8);
	DES(DECRYPT, (char *)Temp5, Kl, (char *)Temp5, 8);
//-----------------------------
	memcpy( (char *)&Result[0] , (const char *)&Temp1[0] , 7 ) ;
	memcpy( (char *)&Result[7] , (const char *)&Temp2[0] , 8 ) ;
	memcpy( (char *)&Result[15] , (const char *)&Temp3[0] , 7 ) ;
	memcpy( (char *)&Result[22] , (const char *)&Temp4[0] , 8 ) ;
	memcpy( (char *)&Result[30] , (const char *)&Temp5[0] , 7 ) ;

	return 0 ;
}

int Encipher_Pwd(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Temp[20] ;
	int i = 0 , j = 0 ;
	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;
	DES(ENCRYPT, (char *)Source, Kl, (char *)Temp, 8);
	DES(DECRYPT, (char *)Temp, Kr, (char *)Temp, 8);
	DES(ENCRYPT, (char *)Temp, Kl, (char *)Temp, 8);
    for( i =0; i < 8 ; i++ , j+=2) 
        wsprintf( (char *)&Result[j] , "%02x", Temp[i] );
	return 0 ;
}

int Decipher_Pwd(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Temp[20] ;
	unsigned char Source1[20] ;
	int i = 0 , j = 0 , nV = 0 ;
	memset( Source1 , 0x00 , 20 ) ;
	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
//------------------------------------------
	for ( i = 0 ; i < 16 ; i++ , j++ )
	{
		nV = ConvertData( Source[i++] ) ;
		nV = nV * 16 ;
		nV = nV + ConvertData( Source[i] ) ;
		Temp[j] = nV ;
	}
	memcpy( (char *)&Source1[0] , (char *)&Temp[0] , 8 ) ;
//----------------------------------------------------------	
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;
	DES(DECRYPT, (char *)Source1, Kl, (char *)Result, 8);
	DES(ENCRYPT, (char *)Result, Kr, (char *)Result, 8);
	DES(DECRYPT, (char *)Result, Kl, (char *)Result, 8);

	return 0 ;
}




//---------------------------------------------------------------------------------------------
//	16 Byte의 Number Encipher
//---------------------------------------------------------------------------------------------
int Encipher_ID(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Source1[50] , Temp[100] ;
	char Temp1[16] , Temp2[16] ;
	int i = 0 , j = 0 ;
	// BNI Key
	memset( Source1 , 0x00 , 50 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;

	memset( Temp1 , 0x00 , 16 ) ;memset( Temp2 , 0x00 , 16 ) ;
	
	memcpy( (char *)&Source1[0] , (char *)&Source[0] , 8 ) ;
	memcpy( (char *)&Source1[8] , (char *)&Source[8] , 8 ) ;
//-----------------------------
	DES(ENCRYPT, (char *)&Source1[0], Kl, (char *)Temp1, 8);
	DES(DECRYPT, (char *)Temp1, Kr, (char *)Temp1, 8);
	DES(ENCRYPT, (char *)Temp1, Kl, (char *)Temp1, 8);

	DES(ENCRYPT, (char *)&Source1[8], Kl, (char *)Temp2, 8);
	DES(DECRYPT, (char *)Temp2, Kr, (char *)Temp2, 8);
	DES(ENCRYPT, (char *)Temp2, Kl, (char *)Temp2, 8);

//-----------------------------
	memcpy( (char *)&Temp[0] , (const char *)&Temp1[0] , 8 ) ;
	memcpy( (char *)&Temp[8] , (const char *)&Temp2[0] , 8 ) ;
    for( i =0; i < 16 ; i++ , j+=2) 
        wsprintf( (char *)&Result[j] , "%02x", Temp[i] );
//	MessageBox( NULL , (char *)Result , "Dll" , MB_OK ) ;
	return 1 ;
}


//---------------------------------------------------------------------------------------------
//	16 Byte의 Number Decipher
//---------------------------------------------------------------------------------------------
int Decipher_ID(BYTE  * Source, BYTE* Result)
{
	char Kl[16] ;
	char Kr[16] ;
	unsigned char Source1[50] , Temp[100] ;
	char Temp1[16] , Temp2[16] ;
	int i = 0 , j = 0 , nV = 0 ;
	// BNI Key
	for ( i = 0 ; i < 32 ; i++ , j++ )
	{
		nV = ConvertData( Source[i++] ) ;
		nV = nV * 16 ;
		nV = nV + ConvertData( Source[i] ) ;
		Temp[j] = nV ;
	}
	memset( Source1 , 0x00 , 50 ) ;
	memset( Kl , 0x00 , 16 ) ;
	memset( Kr , 0x00 , 16 ) ;
	Kl[0] = 0x1a;Kl[1] = 0x2b;Kl[2] = 0x3c;Kl[3] = 0x4d;Kl[4] = 0x5e;Kl[5] = 0x6f;Kl[6] = 0x5a;Kl[7] = 0x6b;
	Kr[0] = 0x3a;Kr[1] = 0x4b;Kr[2] = 0x5a;Kr[3] = 0x6b;Kr[4] = 0x2e;Kr[5] = 0x3f;Kr[6] = 0x5a;Kr[7] = 0x6b;

	memset( Temp1 , 0x00 , 16 ) ;memset( Temp2 , 0x00 , 16 ) ;
	
	memcpy( (char *)&Source1[0] , (char *)&Temp[0] , 8 ) ;
	memcpy( (char *)&Source1[8] , (char *)&Temp[8] , 8 ) ;
//-----------------------------
	DES(DECRYPT, (char *)&Source1[0], Kl, (char *)Temp1, 8);
	DES(ENCRYPT, (char *)Temp1, Kr, (char *)Temp1, 8);
	DES(DECRYPT, (char *)Temp1, Kl, (char *)Temp1, 8);

	DES(DECRYPT, (char *)&Source1[8], Kl, (char *)Temp2, 8);
	DES(ENCRYPT, (char *)Temp2, Kr, (char *)Temp2, 8);
	DES(DECRYPT, (char *)Temp2, Kl, (char *)Temp2, 8);

//-----------------------------
	memcpy( (char *)&Result[0] , (const char *)&Temp1[0] , 8 ) ;
	memcpy( (char *)&Result[8] , (const char *)&Temp2[0] , 8 ) ;

	return 0 ;
}



//----------------------------------------------------------------------------------------------
//	Des Encipher For First two numbers of LG Password
//----------------------------------------------------------------------------------------------
//int Encipher_DesPwd(BYTE  * Source, BYTE* Result)
int Encipher_DesPwd(BYTE  * Source, BYTE * PAN , BYTE* Result)
{
	unsigned char Kl[16] ;
	unsigned char Temp[20] , Temp1[10] ,Temp2[20];
	unsigned char PinBlock[20],PinBlock1[20], InData[10] , PAN1[20] ;
	int i = 0 , j = 0 , nLen = 0 , nLen1 = 0 ;
	nLen = strlen( (char*)Source ) ;
	memset( PinBlock , 0x00 , 20 ) ;
// PIN Block 생성
	StrToBCD( (LPSTR&)Source , nLen ,  Temp1 ) ;
	if( ( nLen % 2 ) != 0 )
		Temp1[nLen/2] = Temp1[nLen/2] + 0x0f ; 
	memcpy( (char*)&PinBlock[0] , (char *)&nLen , 1 ) ;
	memcpy( (char*)&PinBlock[1] , (char *)&Temp1 , (nLen/2)+(nLen%2) ) ;
	for ( i= (nLen/2)+(nLen%2) + 1 ; i < 8 ; i++ )
		PinBlock[i] = 0xff ;
//------------------------
	memset( PAN1 , 0x00 , 20 ) ;
	nLen1 = strlen((char*)PAN) ;
	memcpy( PAN1 , (char*)PAN[nLen1-12] , 12 ) ;
	StrToBCD( (LPSTR&)PAN1 , 12 ,  Temp2 ) ;

	memset( PinBlock1 , 0x00 , 20 ) ;	// 00 00
	memcpy( (char*)&PinBlock1[2] , (char *)&Temp2 , 6 ) ; // 00 00을 제외한 PAN 12 ( 총 8Byte ) 

	for ( i = 0 ; i < 8 ; i++ )
		InData[i] = PinBlock[i] ^ PinBlock1[i] ;

	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;

	//KEY : 75 BB FD B3 EE 20 CD D3
	Kl[0] = 0x75;Kl[1] = 0xBB;Kl[2] = 0xFD;Kl[3] = 0xB3;Kl[4] = 0xEE;Kl[5] = 0x20;Kl[6] = 0xCD;Kl[7] = 0xD3;
	DES(ENCRYPT, (char *)InData, (char *)Kl, (char *)Temp, 8);
    for( i =0; i < 8 ; i++ , j+=2) 
        wsprintf( (char *)&Result[j] , "%02x", Temp[i] );
	return 0 ;
}

int Encipher_CBC(BYTE* szSrc, BYTE* szKey, BYTE* szResult)
{
	BYTE szBlk[8]={0x00,};
	//BYTE szR2[8]={0x00,};
	//memcpy(szR1, szSrc, 8);
	memcpy(szBlk, &szSrc[8], 8);
	Encipher(szSrc, szKey, szResult);
	Xor(szBlk, szResult, 8);
	Encipher(szBlk, szKey, &szResult[8]);

	return 0;
}

//----------------------------------------------------------------------------------------------
//	Des Decipher For First two numbers of LG Password
//----------------------------------------------------------------------------------------------
int Decipher_DesPwd(BYTE  * Source, BYTE* Result)
{
	unsigned char Kl[16] ;
	unsigned char Temp[20] ;
	unsigned char Source1[20] ;
	int i = 0 , j = 0 , nV = 0 ;
	memset( Source1 , 0x00 , 20 ) ;
	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;
//------------------------------------------
	for ( i = 0 ; i < 16 ; i++ , j++ )
	{
		nV = ConvertData( Source[i++] ) ;
		nV = nV * 16 ;
		nV = nV + ConvertData( Source[i] ) ;
		Temp[j] = nV ;
	}

	memcpy( (char *)&Source1[0] , (char *)&Temp[0] , 8 ) ;
//----------------------------------------------------------	
	//KEY : 75 BB FD B3 EE 20 CD D3
	Kl[0] = 0x75;Kl[1] = 0xBB;Kl[2] = 0xFD;Kl[3] = 0xB3;Kl[4] = 0xEE;Kl[5] = 0x20;Kl[6] = 0xCD;Kl[7] = 0xD3;
	DES(DECRYPT, (char *)Source1, (char *)Kl, (char *)Result, 8);

	return 0 ;
}


int Encipher_DesPwd2(BYTE  * Source, BYTE* Result)
{
	unsigned char Kl[16] ;
	unsigned char Temp[20] ;
	int i = 0 , j = 0 ;
	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;
	//KEY : 75 BB FD B3 EE 20 CD D3
	Kl[0] = 0x75;Kl[1] = 0xBB;Kl[2] = 0xFD;Kl[3] = 0xB3;Kl[4] = 0xEE;Kl[5] = 0x20;Kl[6] = 0xCD;Kl[7] = 0xD3;
	DES(ENCRYPT, (char *)Source, (char *)Kl, (char *)Temp, 8);
	memcpy( (char *)&Result[0] , (const char *)&Temp[0] , 8 ) ;
	return 0 ;
}

int Decipher_DesPwd2(BYTE  * Source, BYTE* Result)
{
	unsigned char Kl[16] ;
	unsigned char Temp[20] ;
	unsigned char Source1[20] ;
	int i = 0 , j = 0 , nV = 0 ;
	memset( Source1 , 0x00 , 20 ) ;
	memset( Temp , 0x00 , 20 ) ;
	memset( Kl , 0x00 , 16 ) ;
//------------------------------------------
/*	for ( i = 0 ; i < 16 ; i++ , j++ )
	{
		nV = ConvertData( Source[i++] ) ;
		nV = nV * 16 ;
		nV = nV + ConvertData( Source[i] ) ;
		Temp[j] = nV ;
	}
*/
//	memcpy( (char *)&Source1[0] , (char *)&Temp[0] , 8 ) ;
	memcpy( (char *)&Source1[0] , (char *)&Source[0] , 8 ) ;
//----------------------------------------------------------	
	//KEY : 75 BB FD B3 EE 20 CD D3
	Kl[0] = 0x75;Kl[1] = 0xBB;Kl[2] = 0xFD;Kl[3] = 0xB3;Kl[4] = 0xEE;Kl[5] = 0x20;Kl[6] = 0xCD;Kl[7] = 0xD3;
	DES(DECRYPT, (char *)Source1, (char *)Kl, (char *)Result, 8);

	return 0 ;
}

void StrToBCD(LPSTR&StrData, int BCDNum, BYTE* Result)
{
	BYTE Tmp = 0x00;
	// 31 32 -> 12 , 31 45 -> 1E
	for ( int StrIndex = 0, ResIndex = 0 ; ResIndex < BCDNum ; ResIndex++ )
	{
		Tmp = StrData[StrIndex++] ;
		if ( Tmp > 0x39 )	// A : 0x41 -> 0x0a
			Tmp = Tmp - 0x37 ;
		else
			Tmp = Tmp - 0x30;
		Result[ResIndex] = Tmp << 4;
		Tmp = StrData[StrIndex++] ;
		if ( Tmp > 0x39 )	// A : 0x41 -> 0x0a
			Tmp = Tmp - 0x37 ;
		else
			Tmp = Tmp - 0x30;
		Result[ResIndex] |= Tmp;
	}
}


void BCDToStr(BYTE* BCDData, int BCDNum, BYTE* Result)
{
	BYTE Tmp = 0x00;
	int BCDIndex = 0, ResIndex = 0 ;
	for ( BCDIndex = 0, ResIndex = 0 ; BCDIndex < BCDNum ; BCDIndex++ )
	{
		Tmp = BCDData[BCDIndex] >> 4;
		if ( Tmp > 9 )
			Tmp += 0x37 ;
		else
			Tmp += 0x30 ;
		Result[ResIndex++] = Tmp;
		Tmp = BCDData[BCDIndex] & 0x0F;
		if ( Tmp > 9 )
			Tmp += 0x37 ;
		else
			Tmp += 0x30 ;
		Result[ResIndex++] = Tmp;
	}

	Result[ResIndex] = 0x00;
}

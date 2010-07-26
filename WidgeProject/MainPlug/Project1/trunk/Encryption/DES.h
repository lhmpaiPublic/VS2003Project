/*[]=====================================================================[]*/
/*[]  LGCOS 2.0 Library v1.0                                             []*/
/*[]                                                                     []*/
/*[]  DES Header														 []*/
/*[]                                                                     []*/
/*[]  Copyright (c) 1997, LG Information & Communications, Ltd.          []*/
/*[]  All Rights Reserved.                                               []*/
/*[]=====================================================================[]*/
#define  ENCRYPT       1
#define  DECRYPT       2

extern void DES(BYTE, LPSTR, LPSTR, LPSTR, int);
//extern void MAC(BYTE *Sv,BYTE *PBlock,BYTE *Key,int nNum);
extern void Xor(unsigned char *vect1, unsigned char *vect2, unsigned char nbre_bit);
extern int Encipher_TowKey(BYTE  * Source, BYTE  * Key, BYTE* Result);
extern int Decipher_TwoKey(BYTE  * Source, BYTE  * Key, BYTE* Result);
extern int Encipher(BYTE  * Source, BYTE  * Key, BYTE* Result);
//extern int Encipher(BYTE G_FAR * Source, BYTE G_FAR * Key, WORD8* Result);
extern int Decipher_DES(BYTE  * Source, BYTE  * Key, BYTE* Result);
extern int Encipher_DES(BYTE  * Source, BYTE  * Key, BYTE* Result);
extern int Encipher_CBC(BYTE* szSrc, BYTE* szKey, BYTE* szResult);

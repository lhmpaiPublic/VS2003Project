#include "AnyLoader.h"

int InitUpdateAandExternalAuth(BYTE Kenc[] , BYTE Kmac[] , BYTE Dest[]);
int Man_Authentication(BYTE szKey[]);
int Load( BYTE szData[] , int P1 , int P2 , int nLen ) ;
int Register( BYTE szData[] , int nLen );
int InstallForLoad( BYTE szData[] , int nLen );
int DeleteApplet(unsigned char szData[] , int  nLen  );
int SelectFile( BYTE szData[] , int nLen );
int SendCommand( BYTE szData[] , int nLen );
CString SendReceCommand( BYTE szData[] , int nLen );


#include "stdafx.h"
#include "SmartCardApdu.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
//--------------------------------------------------------------
//|
//|전역변수
//|
//---------------------------------------------------------------
//메니지 시작--------------------------------------------------------------------------
BYTE CSmartCardApdu::Mang_Root[]={0x00,0xA4, 0x04, 0x00, 0x07, 0xD4, 0x10, 0x65, 0x11, 0x93, 0x54, 0x50};
CString CSmartCardApdu::Mang_Roots="00A4040007D4106511935450";

BYTE CSmartCardApdu::Mang_Confirm[]={0x00, 0x20, 0x00, 0x81, 0x08};
CString CSmartCardApdu::Mang_Confirms="0020008108";

BYTE CSmartCardApdu::Mang_Save[]={0x90, 0x24, 0x01, 0x01, 0x08};
CString CSmartCardApdu::Mang_Saves="90EA008108";

// 칩 정보 데이타 정보 가지고온다
CString CSmartCardApdu::Mang_Chipnums="00CA001108";
// 버전을 가지고 온다
CString CSmartCardApdu::Mang_AppVersions="00CA002102";
//스마트카드 메니지 정보를 가지고 온다
CString CSmartCardApdu::Mang_Info="00B0810011";
//자동로그인 pass, id 가지고 올때
CString CSmartCardApdu::Mang_AutoLoginGet="00B2011434";
//자동로그인 pass, id 저장할때
CString CSmartCardApdu::Mang_AutoLoginSave="00DC0114347032";
//메니지 끝-----------------------------------------------------------------------------------------

//공인인증서 1 시작--------------------------------------------------
CString CSmartCardApdu::CertiK_Roots="00A4040007D4106509900030";
CString CSmartCardApdu::CertiK_Confirms="0020000108";
CString CSmartCardApdu::CertiK_Saves="9024010108";
//공인증서 1 끝-------------------------------------------------------

//공인증서2 시작--------------------------------------------------------
CString CSmartCardApdu::CertiS_Roots="00A4040007D4106509900040";
CString CSmartCardApdu::CertiS_Confirms="0020000108";
CString CSmartCardApdu::CertiS_Saves="9024010108";
//공인증서2 끝---------------------------------------------------------

//61XX 데이타 확인 APDU
CString CSmartCardApdu::APDUFind_61XX="00C00000";

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CSmartCardApdu::CSmartCardApdu()
{
}

//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CSmartCardApdu::~CSmartCardApdu()
{
}

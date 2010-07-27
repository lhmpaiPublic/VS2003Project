

#include "stdafx.h"
#include "IssueApdu.h"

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
//커맨트 First 연결
CString CIssueApdu::Issue_Joint_Aid="00A40400";
//카드 메인 메니저id
CString CIssueApdu::Issue_Card_Manager_Aid="A000000003000000";

//공인인증서 확인용
CString CIssueApdu::Issue_CertiApp="08D410650990";
//공인인증서 서명용 애플릿 조회 id
CString CIssueApdu::Issue_Certi_Sign_App_Aid="D4106509900030";
CString CIssueApdu::Issue_Certi_Sign_Pkg_Aid="D410650990003000";

//공인인증서 키 분배용 애플릿 조회 id
CString CIssueApdu::Issue_Key_App_Aid="D4106509900040";
CString CIssueApdu::Issue_Key_Pkg_Aid="D410650990004000";

//메니지 애플릿 조회  id
CString CIssueApdu::Issue_Mang_App_Aid="D4106511935450";
CString CIssueApdu::Issue_Mang_Pkg_Aid="D410651193545000";

//마이비 리얼 애플릿 조회 id
CString CIssueApdu::Issue_Mybi_Real_App_Aid="D4106590100020";
CString CIssueApdu::Issue_Mybi_Real_Pkg_Aid="D410659010002000";

//마이비 테스트 애플릿 조회 id
CString CIssueApdu::Issue_Mybi_Test_App_Aid="D4106590100021";
CString CIssueApdu::Issue_Mybi_Test_Pkg_Aid="D410659010002100";

//인증연결 Apdu
CString CIssueApdu::Issue_CERTI_LINK="80500000";

//애플릿 조회 커멘드
CString CIssueApdu::Issue_Findapplet_Commend="80F24000024F00";
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CIssueApdu::CIssueApdu()
{
}

//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CIssueApdu::~CIssueApdu()
{
}
CString CIssueApdu::IssueLink(APPLETAPPLINK select)
{
	CString Link;
	switch(select)
	{
	case ISSUE_LINK_GET_MANAGER:Link=Issue_Card_Manager_Aid;
		break;
	case ISSUE_LINK_GET_CERTIK: Link=Issue_Key_App_Aid;
		break;
	case ISSUE_LINK_GET_CERTIS: Link=Issue_Certi_Sign_App_Aid;
		break;
	case ISSUE_LINK_GET_MANI:Link=Issue_Mang_App_Aid;
		break;
	case ISSUE_LINK_GET_MYBI:Link=Issue_Mybi_Real_App_Aid;
		break;
	case ISSUE_LINK_GET_TESTMYBI:Link=Issue_Mybi_Test_App_Aid;
		break;
	default: return "";
	}
	CString len;
	len.Format("%02X",Link.GetLength()/2);
	return Issue_Joint_Aid+len+Link;
}
CString CIssueApdu::CertiRandomLink(CString data)
{
	CString len;
	len.Format("%02X",data.GetLength()/2);
	return Issue_CERTI_LINK+len+data;
}
CString CIssueApdu::MybiAppletSelect(APPLETAPPLINK select)
{
	CString Link;
	switch(select)
	{
	case ISSUE_LINK_GET_MYBI:Link=Issue_Mybi_Real_App_Aid;
		break;
	case ISSUE_LINK_GET_TESTMYBI:Link=Issue_Mybi_Test_App_Aid;
		break;
	default: return "";
	}
	CString len;
	len.Format("%02X",Link.GetLength()/2);
	return Issue_Joint_Aid+len+Link;
}

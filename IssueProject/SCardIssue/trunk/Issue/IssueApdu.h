
#ifndef __ISSUEAPDU_H__
#define __ISSUEAPDU_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _ISSUEAPDU CIssueApdu

class CIssueApdu 
{
public:
	//생성자
	CIssueApdu();
	//소멸자
	virtual ~CIssueApdu();
	//커맨트 First 연결
	static CString Issue_Joint_Aid;
	//카드 메인 메니저id
	static CString Issue_Card_Manager_Aid;

	//공인인증서 확인용
	static CString Issue_CertiApp;
	//공인인증서 서명용 애플릿 조회 id
	static CString Issue_Certi_Sign_App_Aid;
	static CString Issue_Certi_Sign_Pkg_Aid;

	//공인인증서 키 분배용 애플릿 조회 id
	static CString Issue_Key_App_Aid;
	static CString Issue_Key_Pkg_Aid;

	//메니지 애플릿 조회  id
	static CString Issue_Mang_App_Aid;
	static CString Issue_Mang_Pkg_Aid;

	//마이비 리얼 애플릿 조회 id
	static CString Issue_Mybi_Real_App_Aid;
	static CString Issue_Mybi_Real_Pkg_Aid;

	//마이비 테스트 애플릿 조회 id
	static CString Issue_Mybi_Test_App_Aid;
	static CString Issue_Mybi_Test_Pkg_Aid;

	//
	static CString Issue_CERTI_LINK;

	//애플릿 조회 커멘드
	static CString Issue_Findapplet_Commend;

	//Apdu값 연결 CString 으로 리턴
	static CString IssueLink(APPLETAPPLINK select);
	//인증 임의 값 스트링형으로 리턴
	static CString CertiRandomLink(CString data);
	//마이비 선택
	static CString MybiAppletSelect(APPLETAPPLINK select);
};

#endif // __ISSUEAPDU_H__

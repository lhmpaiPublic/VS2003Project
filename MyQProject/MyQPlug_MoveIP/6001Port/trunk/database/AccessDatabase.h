
#if !defined(AFX_ACCESSDATABASE_H__90D30733_FF51_473a_A4A7_389E413C02A0__INCLUDED_)
#define AFX_ACCESSDATABASE_H__90D30733_FF51_473a_A4A7_389E413C02A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#import "C:\Program Files\Common Files\System\ado\msado15.dll" no_namespace rename("EOF", "adoEOF")
class CAccessDatabase
{
public:
	CAccessDatabase();
	~CAccessDatabase();
	BOOL IsDBOpen;
	//데이타 베이스 관리자 연결 
	_ConnectionPtr m_pCON ; // 연결 포인터
	//쿼리를 날리기 위해서 관리자 와 쿼리를 날린다
	_CommandPtr m_pCOM ;    // 명령 포인터
	//데이타 쿼리의 응답값을 받을 레코드 셋
	_RecordsetPtr m_pRS;   // 레코드셋 포인터

	//데이타베이스 객체 초기화
	void Init();
	//데이타베이스 연결 Access 비밀버호와 .mdb 이름
	BOOL ConnectDB(CString pass,CString strFilePath);
	//쿼리 부분을 다시 클래스로 빼서 값을 리턴 받을 수 있도록 한다
	BOOL Select(CString table, CString where, vector<CString> fields, CString& val);
	//추가
	BOOL Insert(CString table, CString fields, CString values);
	//업데이트
	BOOL Update(CString table, CString set, CString where);
	//삭제
	BOOL Delete(CString table, CString where);
	//찾은 데이타는 Variant형-> CString형으로 변환한다
	CString Convert_Variant_To_String(_variant_t &varString);
	//레코드 셋 닫기
	void Exit();
};
#endif //AFX_ACCESSDATABASE_H__90D30733_FF51_473a_A4A7_389E413C02A0__INCLUDED_
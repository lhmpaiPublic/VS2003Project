#define MAX_RECORD_NUM    100       // 최대 결과 레코드 숫자 
#define MAX_FIELD_NUM     100       // 최대 필드 숫자

class CEY_ADODB : public CWnd
{
public:

	///////////                        사용자 멤버 변수                              ///////////

    _variant_t       fldItem[MAX_RECORD_NUM][MAX_FIELD_NUM];    // DB조회 결과 내용 저장 배열
	_variant_t       fldName[MAX_FIELD_NUM];                    // DB의 필드 이름 저장 배열 

	BOOL             IsDBOpen;                                  // DB 현재 연결 상태 
 
	int              intRecordCount;                            // DB조회 결과 갯수
	int              intFieldNum;                               // DB의 필드 갯수

	_ConnectionPtr   m_pCON ;                                   // 연결 포인터
	_RecordsetPtr    m_pRS;                                     // 레코드셋 포인터
	_CommandPtr      m_pCOM ;                                   // 명령 포인터





	///////////                        사용자 멤버 함수                              ///////////

	void             Init_Value();                               // 각 변수 초기화. 

	void             Init_DB();                                  // DB변수 초기화.
	BOOL             Open_DB(CString strFilePath);               // 해당경로의 DB와의 연결.
	void             Close_DB();                                 // DB와의 연결 종료.

	void             Delete_DB(CString strQuery);                // 해당 쿼리를 실행하여 DB내용 삭제.
	void             Insert_DB(CString strQuery);                // 해당 쿼리를 실행하여 DB내용 추가.
	void             Select_DB(CString strQuery);                // 해당 쿼리를 실행하여 DB내용 조회.
	void             Update_DB(CString strQuery);                // 해당 쿼리를 실행하여 DB내용 수정.

	CString          Convert_Variant_To_String(_variant_t &varString);  // variant->CString 으로 변환.





	///////////                        시스템 멤버 함수                              ///////////

	CEY_ADODB();                                                    // 생성자 함수 
	virtual ~CEY_ADODB();                                           // 소멸자 함수  

};

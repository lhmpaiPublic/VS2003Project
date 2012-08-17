
#ifndef __STRINGSTATIC_H__
#define __STRINGSTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _STRING  CStringstatic
class CStringstatic
{
public:
	//생성자
	CStringstatic(void);
	//소멸자
	~CStringstatic(void);

	//벡터에서 인텍스 값을 삭제 한다
	static BOOL DeleteVector(vector<CString>& str ,int  index);
	//문자열 중에서 특정 문자열을 찾는 함수
	static BOOL findstring(const char* str ,const char*  fstr);
	static BOOL findCString(CString str ,CString  fstr);

	//STL 알고리즘으로 ,(콤마)로 스트링을 분리하여 넘긴다
	static void Tokenize(const tstring& str, vector<int>& tokens, const string& delimiters=",");
	static void Tokenize(const tstring& str, vector<short>& tokens, const string& delimiters=",");
	//STL 알고리즘으로 ,(콤마)로 스트링을 분리하여 넘긴다
	static void Tokenize(const tstring& str, vector<CString>& tokens, const tstring& delimiters=",");
	//공백으로 토큰 분리
	static void Tokenize(const tstring& str, vector<tstring>& tokens);
	//처음부터 케릭터 문자들을 검색한다
	static LPCTSTR FindChars(LPCTSTR p1, LPCTSTR p2);
	//특정문자를 삭제한다
	static CString DeleteChar(LPCSTR szStr, char ch);
	//
	static int BinaryToken( int nPos , BYTE Source[] , LPSTR& FindData , int nCmpLen , int nTotal );
};
#endif// __STRINGSTATIC_H__

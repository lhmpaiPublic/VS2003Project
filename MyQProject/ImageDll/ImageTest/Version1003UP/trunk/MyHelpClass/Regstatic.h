
#ifndef __REGSTATIC_H__
#define __REGSTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _REGCL  CRegstatic
class CRegstatic
{
public:
	//생성자
	CRegstatic(void);
	//소멸자
	~CRegstatic(void);
	static int RegAccessChange(HKEY hRKey,LPCTSTR pReg);
	static BOOL FindRegKeyEnum(HKEY hRKey, TCHAR *pRegName, TCHAR *pFindKeyValue);
	//서브키 찾는 함수
	static BOOL FindSubKeyEnum(HKEY hRKey, TCHAR *pRegName, TCHAR *pFindSubKey);
	static int RegDeleteKeyRecurse(HKEY hKey, LPCTSTR pRegName, char *svKeyBuf);
	static void DeleteRegKey(HKEY hRKey,TCHAR *pRegName);
	//서브키를 스트링으로 가지온다
	static size_t GetSubKeyEnum(HKEY hRKey, TCHAR *pRegName, vector<CString>* KeyString);
	//키에 대한 벨류값들을 담아온다
	static size_t GetFindRegKeyEnum(HKEY hRKey, TCHAR *pRegName, map<CString,CString>& ValueString);
};
#endif// __REGSTATIC_H__

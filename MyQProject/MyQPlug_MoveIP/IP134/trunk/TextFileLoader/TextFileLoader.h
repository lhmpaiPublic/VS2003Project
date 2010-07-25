
#ifndef __TEXTFILELOADER_H__
#define __TEXTFILELOADER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _FTEXT CTextFileLoader
class CTextFileLoader
{
public:
	//持失切
	CTextFileLoader(void);
	//社瑚切
	~CTextFileLoader(void);
	static LPSTR** openCsv(LPSTR name,int& row,int& col);
	static void closeCsv(LPSTR** csv,int& row,int& col);
	static void LoadResourceText(HINSTANCE hInst,DWORD rid, CString* str);
};
#endif// __TEXTFILELOADER_H__

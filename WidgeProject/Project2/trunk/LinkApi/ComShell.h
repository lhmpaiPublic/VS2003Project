
#ifndef __COMSHELL_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __COMSHELL_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _COMSHELL CComShell
class CComShell
{
public:
	CComShell();
	~CComShell();
	static HRESULT CreateShortcut(LPCTSTR lpszPath, LPCTSTR lpszDesc, LPCTSTR lpszShortcutPath, LPCTSTR lpszIconPath);
	static HRESULT CreateUrlShortcut(LPCTSTR lpszUrl, LPCTSTR lpszShortcutPath, LPCTSTR lpszDesc, LPCTSTR lpszIconPath, int nIconIdx);
	static void ShellExe(HWND hWnd, LPCTSTR path, int nShowCmd);
	static void ShellUrl(HWND hWnd, LPCTSTR path, int nShowCmd);
};

#endif //__COMSHELL_B7A15A9D01DC403996FC45F7F92F52D3_H__
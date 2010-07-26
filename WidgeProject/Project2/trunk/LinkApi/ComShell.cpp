
#include "stdAfx.h"
#include <intshcut.h>
#include <shlobj.h>
//--------------------------------------------------------------
//|
//|정적 멤버 변수 함수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CComShell::CComShell()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CComShell::~CComShell()
{
}
//int main(int argc, char **argv)
//{ 
//	CoInitialize(0); 
//	CreateShortcut("c:\\WINDOWS\\notepad.exe", "notepad", "c:\\notepad.lnk", "c:\\shortcut.ico");
//	CreateUrlShortcut("http://www.daum.net", "c:\\daum.url", "daum", "c:\\shortcut.ico", 0);  
//	CoUninitialize(); 
//	return 0;
//}
HRESULT CComShell::CreateShortcut(LPCTSTR lpszPath, LPCTSTR lpszDesc, LPCTSTR lpszShortcutPath, LPCTSTR lpszIconPath)
{    
	WCHAR wszShortcutPath[MAX_PATH];
	HRESULT hRet = E_FAIL;  
	CComPtr<IShellLink> ipShellLink;
	hRet = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&ipShellLink);        
	if ( FAILED(hRet) )        
		return hRet;    
	CComQIPtr<IPersistFile> ipPersistFile(ipShellLink);    
	if ( FAILED((hRet = ipShellLink->SetPath(lpszPath))) )        
		return hRet;   
	if ( FAILED((hRet = ipShellLink->SetIconLocation(lpszIconPath, 0))) )
		return hRet;            
	if ( FAILED((hRet = ipShellLink->SetDescription(lpszDesc))) ) 
		return hRet;    
	MultiByteToWideChar(CP_ACP, 0, lpszShortcutPath, -1, wszShortcutPath, MAX_PATH);    
	return 		ipPersistFile->Save(wszShortcutPath, TRUE);
}
HRESULT CComShell::CreateUrlShortcut(LPCTSTR lpszUrl, LPCTSTR lpszShortcutPath, LPCTSTR lpszDesc, LPCTSTR lpszIconPath, int nIconIdx)
{
	WORD wszShortcutPath[MAX_PATH];
	HRESULT h = NULL;    
	IPersistFile *ppf = NULL;    
	IShellLink *psl = NULL;    
	IUniformResourceLocator *pInet = NULL;
	h = CoCreateInstance(CLSID_InternetShortcut, NULL, CLSCTX_INPROC_SERVER, IID_IUniformResourceLocator, (void **)&pInet);
	if ( FAILED(h) )
		return h; 
	if ( (h = pInet->QueryInterface(IID_IPersistFile, (void **)&ppf)) != S_OK )
	{  
		pInet->Release();  
		return h;  
	}       
	if ( (h = pInet->QueryInterface(IID_IShellLink, (void **)&psl)) != S_OK )
	{ 
		pInet->Release();  
		ppf->Release();      
		return h;   
	}  
	if ( (h = pInet->SetURL(lpszUrl, 0)) != S_OK )  
	{      
		pInet->Release();  
		ppf->Release();     
		psl->Release();      
		return h;    
	}   
	if ( (h = psl->SetIconLocation(lpszIconPath, nIconIdx)) != S_OK ) 
	{     
		pInet->Release();  
		ppf->Release(); 
		psl->Release();   
		return h;  
	}  
	if ( (h = psl->SetDescription(lpszDesc)) != S_OK ) 
	{      
		pInet->Release();  
		ppf->Release();     
		psl->Release();    
		return h;  
	}  
	MultiByteToWideChar(CP_ACP, 0, lpszShortcutPath, -1, wszShortcutPath, MAX_PATH);
	if ( (h = ppf->Save(wszShortcutPath, TRUE)) != S_OK )  
	{
		pInet->Release();
		ppf->Release();   
		psl->Release();   
		return h;    
	}   
	ppf->Release(); 
	psl->Release();  
	pInet->Release();    
	return h;
} 
void CComShell::ShellExe(HWND hWnd, LPCTSTR path, int nShowCmd)
{
	ShellExecute(hWnd, TEXT("open"),path,NULL,NULL,nShowCmd);
}
void CComShell::ShellUrl(HWND hWnd, LPCTSTR path, int nShowCmd)
{
	ShellExecute(hWnd, _T("open"), _T("iexplore.exe"), path, NULL, nShowCmd);
}

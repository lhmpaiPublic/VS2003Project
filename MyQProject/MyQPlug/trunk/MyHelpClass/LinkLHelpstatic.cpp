
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CLinkHelpstatic::CLinkHelpstatic(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CLinkHelpstatic::~CLinkHelpstatic(void)
{
}
int CLinkHelpstatic::shellexelink(CString linkstring,BOOL bPost,CString postdata)
{
	CString linkkind = linkstring.Left(7);
	if(linkkind.Compare("http://")==0)
	{
		if(bPost)
		{
			
			MyPostUrl(linkstring,postdata);
		}
		else
		{
			linkstring+=postdata;
			ShellExecute(NULL, _T("open"), _T("iexplore.exe"), _T(linkstring), NULL, SW_SHOWNORMAL);
		}
	}
	else
	{
		linkkind=linkstring.Right(3);
		if(linkkind.Compare("exe")==0)
		{
			ShellExecute(NULL, _T("open"), _T(linkstring), NULL, NULL, SW_SHOW);
		}
	}
	return 0;
}
#include <comutil.h>
HRESULT CLinkHelpstatic::GetPostData(LPVARIANT pvPostData,CString postdata)
{
	HRESULT hr;
	LPSAFEARRAY psa;

	CString postInfo = postdata;
	LPCTSTR cszPostData = (LPCTSTR)postInfo;
	UINT cElems = lstrlen(cszPostData);
	LPSTR pPostData;
	if(!pvPostData)
		return E_POINTER;
	VariantInit(pvPostData);
	psa = SafeArrayCreateVector(VT_UI1,0,cElems);
	if(!psa)
		return E_OUTOFMEMORY;
	hr = SafeArrayAccessData(psa,(LPVOID*)&pPostData);
	memcpy(pPostData,cszPostData,cElems);
	hr = SafeArrayUnaccessData(psa);
	V_VT(pvPostData) = VT_ARRAY | VT_UI1;
	V_ARRAY(pvPostData) = psa;
	return NOERROR;
}
BOOL CLinkHelpstatic::MyPostUrl(CString sUrl,CString hidedata)
{
	HRESULT hr;
	IWebBrowser2* pWebBrowser=NULL;
	if(pWebBrowser!=NULL)
	{
		pWebBrowser->Quit();
		pWebBrowser->Release();
		pWebBrowser=NULL;
	}
	if(FAILED(hr=CoInitialize(NULL)))
		return FALSE;
	if(FAILED(hr=::CoCreateInstance(CLSID_InternetExplorer,NULL,CLSCTX_LOCAL_SERVER,IID_IWebBrowser2,(void**)&pWebBrowser)))
	{
		CoUninitialize();
	}
	CString strHeader, strTarget;
	strHeader = "Content-Type: application/x-www-form-urlencoded\r\n";
	strTarget = "_top";
	VARIANT vtHeader={0};
	VARIANT vtPostData={0};
	VARIANT vtTarget={0};
	VARIANT vtEmpty={0};

	vtHeader.vt=VT_BSTR;
	vtHeader.bstrVal=strHeader.AllocSysString();

	vtTarget.vt=VT_BSTR;
	vtTarget.bstrVal=strTarget.AllocSysString();

	::VariantInit(&vtEmpty); //Variant 초기화
	GetPostData(&vtPostData,hidedata);

	pWebBrowser->put_Visible(VARIANT_TRUE);
	hr=pWebBrowser->Navigate(sUrl.AllocSysString(),&vtEmpty,&vtTarget,&vtPostData,&vtHeader);

	if(SUCCEEDED(hr))
	{
	}
	else
	{
		CString msg="HyperLink Error";
		if(E_INVALIDARG==hr) msg+=":Out of memory.";
		MessageBeep(MB_ICONEXCLAMATION);
		MessageBox(NULL,msg,"MYQ",MB_ICONEXCLAMATION|MB_OK);
	}
	SysFreeString(vtHeader.bstrVal);
	SysFreeString(vtTarget.bstrVal);
	pWebBrowser->Release();
	CoUninitialize();
	return TRUE;
}
/*
#define ENCOD_BUFF 32
typedef int (WINAPI *BASE)(const void*, int, char* );
void CLinkHelpstatic::resultchange(CString dt, char buf[], BOOL b)
{
	char rnd[5];
	memset(rnd,0,sizeof(rnd));
	char r[32];
	memset(r,0,sizeof(r));
	for(int i=0; i<4; i++)
		rnd[i]=(char)(rand()%10+48);
	if(b)
		sprintf(r,"%c%c%c%c%c%c%c%s",dt.GetAt(0),rnd[0],rnd[1],dt.GetAt(1),rnd[2],dt.GetAt(2),rnd[3],dt.Mid(3,dt.GetLength()-3));
	else
		sprintf(r,"%c%c%c%c%c%c%s",dt.GetAt(0),dt.GetAt(1),rnd[0],rnd[1],dt.GetAt(2),rnd[2],dt.Mid(3,dt.GetLength()-2));
	memcpy(buf,r,32);
}
CString CLinkHelpstatic::idandpass_encode(CString mUserid,CString mPass)
{
	if(mUserid.GetLength()&&mPass.GetLength())
	{
		TCHAR buff[MAX_PATH];
		HINSTANCE hDll = NULL;
		BASE ipfnBase64;
		BASE ipfnBase64de;
		if(hDll = LoadLibrary("EncodeWeb.dll"))
		{
			char cid[ENCOD_BUFF], cpass[ENCOD_BUFF];
			resultchange(mUserid,cid,TRUE);
			resultchange(mPass,cpass,FALSE);
			char rid[ENCOD_BUFF], rpass[ENCOD_BUFF];
			memset(rid,0,ENCOD_BUFF);
			memset(rpass,0,ENCOD_BUFF);
			ipfnBase64 = (BASE)GetProcAddress(hDll, "ks_base64_encode");
			ipfnBase64de = (BASE)GetProcAddress(hDll, "ks_base64_decode");

			ipfnBase64((void*)(LPCSTR)cid, (int)strlen(cid), rid);
			ipfnBase64((void*)(LPCTSTR)cpass, (int)strlen(cpass),rpass);
			FreeLibrary(hDll); hDll=NULL;
			sprintf(buff,"part=%s&list=%s",rid, rpass);
			return buff;
		}
	}
	return "";
}
*/
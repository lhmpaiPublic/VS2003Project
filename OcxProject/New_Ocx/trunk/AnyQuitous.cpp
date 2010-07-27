// AnyQuitous.cpp : Implementation of CAnyQuitousApp and DLL registration.

#include "stdafx.h"
#include "AnyQuitous.h"

#include <comcat.h> // ++ c.s.w in 2005/6/29   ActiveX control을 안전하게 설치하기 위함
#include "Logging.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CAnyQuitousApp NEAR theApp;

const GUID CDECL BASED_CODE _tlid =
		{ 0x87ac99db, 0xa184, 0x4465, { 0xb9, 0x6e, 0x8e, 0xfa, 0x6a, 0x71, 0x94, 0x9c } };
const WORD _wVerMajor = 1;
const WORD _wVerMinor = 0;


const CATID CATID_SafeForScripting     =
      {0x7dd95801,0x9882,0x11cf,{0x9f,0xa9,0x00,0xaa,0x00,0x6c,0x42,0xc4}};
const CATID CATID_SafeForInitializing  =
      {0x7dd95802,0x9882,0x11cf,{0x9f,0xa9,0x00,0xaa,0x00,0x6c,0x42,0xc4}}; 
const GUID CDECL BASED_CODE _ctlid = {0x4ebce562, 0x938b, 0x43f8, {0xb0, 0x12, 0x6, 0x20, 0, 0xcd, 0x53, 0x5a}};
// 	0x4ebce562, 0x938b, 0x43f8, 0xb0, 0x12, 0x6, 0x20, 0, 0xcd, 0x53, 0x5a)

////////////////////////////////////////////////////////////////////////////
// CKucbDevApp::InitInstance - DLL initialization

HRESULT CreateComponentCategory(CATID catid, WCHAR* catDescription)
{
	ICatRegister* pcr = NULL;
	HRESULT hr = S_OK;

	hr = CoCreateInstance(CLSID_StdComponentCategoriesMgr, NULL, 
							CLSCTX_INPROC_SERVER, IID_ICatRegister, (void**) &pcr);

	if(FAILED(hr))
		return hr;

	// Make sure the HKCR\Component Categories\{..catid..}
	// Key is registered.

	CATEGORYINFO catinfo;
	catinfo.catid = catid;
	catinfo.lcid = 0x0409; // english

	// Make sure the provided description is not too long.
	// Only copy the first 127 characters if it is.

	int len = wcslen(catDescription);
	if(len > 127)
		len = 127;

	wcsncpy(catinfo.szDescription, catDescription, len);
	// Make sure the Description is null terminated.

	catinfo.szDescription[len] = '\0';

	hr = pcr->RegisterCategories(1, &catinfo);
	pcr->Release();

	return hr;
}


HRESULT RegisterCLSIDInCategory(REFCLSID clsid, CATID catid)
{
	// Register your component categories information.
	ICatRegister* pcr = NULL;
	HRESULT	hr = S_OK;

	hr = CoCreateInstance(CLSID_StdComponentCategoriesMgr, NULL, 
							CLSCTX_INPROC_SERVER, IID_ICatRegister, (void**) &pcr);

	if(SUCCEEDED(hr))
	{
		// Register this category as being "implemented" by the class.

		CATID rgcatid[1];
		rgcatid[0] = catid;
		hr = pcr->RegisterClassImplCategories(clsid, 1, rgcatid);
	}
	
	if(pcr != NULL)
		pcr->Release();

	return hr;
}

HRESULT UnRegisterCLSIDInCategory(REFCLSID clsid, CATID catid)
{
	ICatRegister* pcr = NULL;
	HRESULT hr = S_OK;

	hr = CoCreateInstance(CLSID_StdComponentCategoriesMgr, NULL,
							CLSCTX_INPROC_SERVER, IID_ICatRegister, (void**) &pcr);

	if(SUCCEEDED(hr))
	{
		// Unregister this category as being "implemented" by the class.
		CATID rgcatid[1];
		rgcatid[0] = catid;
		hr = pcr->UnRegisterClassImplCategories(clsid, 1, rgcatid);
	}


	if(pcr != NULL)
		pcr->Release();
		
	return hr;

}


////////////////////////////////////////////////////////////////////////////
// CAnyQuitousApp::InitInstance - DLL initialization

BOOL CAnyQuitousApp::InitInstance()
{
	BOOL bInit = COleControlModule::InitInstance();

	if (bInit)
	{
		// TODO: Add your own module initialization code here.
	}

	return bInit;
}


////////////////////////////////////////////////////////////////////////////
// CAnyQuitousApp::ExitInstance - DLL termination

int CAnyQuitousApp::ExitInstance()
{
	// TODO: Add your own module termination code here.

	return COleControlModule::ExitInstance();
}


/////////////////////////////////////////////////////////////////////////////
// DllRegisterServer - Adds entries to the system registry

STDAPI DllRegisterServer(void)
{
	AFX_MANAGE_STATE(_afxModuleAddrThis);

	if (!AfxOleRegisterTypeLib(AfxGetInstanceHandle(), _tlid))
		return ResultFromScode(SELFREG_E_TYPELIB);

	if (!COleObjectFactoryEx::UpdateRegistryAll(TRUE))
		return ResultFromScode(SELFREG_E_CLASS);

#ifdef _DEBUG													// 2009/2/13 ++c.s.w
	Logging_Start();											// 로그 저장 시작 
	Logging_Printf(TRUE,"AnyQuitous DllRegisterServer Start");  // OCX의 신규 등록, 업데이트등시 현 문구가 저장됨.
	Logging_End();												// 로그 저장 종료
#endif															// 2009/2/13 ++c.s.w

	HRESULT hr;		// return for safety functions

	// Mark the control as safe for initializing.
	hr = CreateComponentCategory(CATID_SafeForInitializing,
		L"Controls safely initializable from persistent data!");
	if(FAILED(hr))
		return hr;

	hr = RegisterCLSIDInCategory(_ctlid, CATID_SafeForInitializing);
	if(FAILED(hr))
		return hr;

	// Mark the control as safe for scripting.
	hr = CreateComponentCategory(CATID_SafeForScripting,
		L"Controls safely scriptable!");
	if(FAILED(hr))
		return hr;

	hr = RegisterCLSIDInCategory(_ctlid, CATID_SafeForScripting);
	if(FAILED(hr))
		return hr;

 
	return NOERROR;
}


/////////////////////////////////////////////////////////////////////////////
// DllUnregisterServer - Removes entries from the system registry

STDAPI DllUnregisterServer(void)
{
	AFX_MANAGE_STATE(_afxModuleAddrThis);

	if (!AfxOleUnregisterTypeLib(_tlid, _wVerMajor, _wVerMinor))
		return ResultFromScode(SELFREG_E_TYPELIB);

	if (!COleObjectFactoryEx::UpdateRegistryAll(FALSE))
		return ResultFromScode(SELFREG_E_CLASS);

	return NOERROR;
}

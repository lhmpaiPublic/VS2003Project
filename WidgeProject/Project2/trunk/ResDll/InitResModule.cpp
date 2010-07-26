
#include "stdAfx.h"

CInitResModule* CInitResModule::my=NULL;
//--------------------------------------------------------------
//|
//|持失切
//|
//---------------------------------------------------------------
CInitResModule::CInitResModule(void):
hModule(NULL)
{
}
//--------------------------------------------------------------
//|
//|社瑚切
//|
//---------------------------------------------------------------
CInitResModule::~CInitResModule(void)
{
	ReleaseModule();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CInitResModule::initModule(LPCTSTR strModule)
{
	my=this;
	hModule  = LoadLibrary(strModule);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CInitResModule::ReleaseModule()
{
	if(hModule)
	{
		FreeLibrary(hModule); hModule=NULL;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HMODULE CInitResModule::GetInstance()
{
	if(hModule)
	{
		return hModule;
	}
	return NULL;
}
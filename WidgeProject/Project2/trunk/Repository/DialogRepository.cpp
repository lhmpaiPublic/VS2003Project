
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDialogRepository::CDialogRepository(void)
{
	
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDialogRepository::~CDialogRepository(void)
{
	POSITION pos = mapMask.GetStartPosition();
	while(pos)
	{
		vecDlgRgn rgnbit;
		rgnbit = mapMask.GetNextValue(pos);
		for(int rg = 0; rg<(int)rgnbit.size(); rg++)
		{
			rgnbit[rg].DeleteObject();
		}
	}
	mapMask.RemoveAll();

	pos = mapSkin.GetStartPosition();
	while(pos)
	{
		vecDlgSkin skbit;
		skbit = mapSkin.GetNextValue(pos);
		for(int sk = 0; sk<(int)skbit.size(); sk++)
		{
			skbit[sk].DeleteObject();
		}
	}
	mapSkin.RemoveAll();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDialogRepository::init()
{
	//DLG 마스크 저장
	CString strMask;
	vecInt maskdata;
	strMask.LoadString(_RESMODULE, IDS_ANIDLGMASK);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strMask, maskdata);
	for(int mk = maskdata[1]; mk<maskdata[2]+1; mk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, mk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgRgn dlgRgn;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static HRGN hRgn;
			if(_CONGDI::ImageLoadRgn(_RESMODULE,load,dt[1],hRgn))
				dlgRgn.push_back(hRgn);
		}
		mapMask.SetAt(mk,dlgRgn);
		dt.clear();
		loadstr="";
	}
	strMask="";
	maskdata.clear();
	strMask.LoadString(_RESMODULE, IDS_GNDLGMASK);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strMask, maskdata);
	for(int mk = maskdata[1]; mk<maskdata[2]+1; mk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, mk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgRgn dlgRgn;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static HRGN hRgn;
			if(_CONGDI::ImageLoadRgn(_RESMODULE,load,dt[1],hRgn))
				dlgRgn.push_back(hRgn);
		}
		mapMask.SetAt(mk,dlgRgn);
		dt.clear();
		loadstr="";
	}
	strMask="";
	maskdata.clear();

	strMask.LoadString(_RESMODULE, IDS_WATCHMASK);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strMask, maskdata);
	for(int mk = maskdata[1]; mk<maskdata[2]+1; mk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, mk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgRgn dlgRgn;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static HRGN hRgn;
			if(_CONGDI::ImageLoadRgn(_RESMODULE,load,dt[1],hRgn))
				dlgRgn.push_back(hRgn);
		}
		mapMask.SetAt(mk,dlgRgn);
		dt.clear();
		loadstr="";
	}
	strMask="";
	maskdata.clear();

	//DLG 스킨 저장
	CString strSkin;
	vecInt skindata;
	strSkin.LoadString(_RESMODULE, IDS_ANIDLGSKIN);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strSkin, skindata);
	for(int sk = skindata[1]; sk<skindata[2]+1; sk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, sk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgSkin dlgSkin;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static CBitmapHandle hbit;
			if(_CONGDI::SkinLoad(_RESMODULE,load,dt[1],hbit))
				dlgSkin.push_back(hbit);
		}
		mapSkin.SetAt(sk,dlgSkin);
		dt.clear();
		loadstr="";
	}
	strSkin="";
	skindata.clear();
	strSkin.LoadString(_RESMODULE, IDS_GNDLGSKIN);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strSkin, skindata);
	for(int sk = skindata[1]; sk<skindata[2]+1; sk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, sk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgSkin dlgSkin;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static CBitmapHandle hbit;
			if(_CONGDI::SkinLoad(_RESMODULE,load,dt[1],hbit))
				dlgSkin.push_back(hbit);
		}
		mapSkin.SetAt(sk,dlgSkin);
		dt.clear();
		loadstr="";
	}
	strSkin="";
	skindata.clear();

	strSkin.LoadString(_RESMODULE, IDS_WATCHSKIN);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strSkin, skindata);
	for(int sk = skindata[1]; sk<skindata[2]+1; sk++)
	{
		CString loadstr;
		vecString dt;
		loadstr.LoadString(_RESMODULE, sk);
		_STRING::Tokenize((LPSTR)(LPCTSTR)loadstr, dt);
		vecDlgSkin dlgSkin;
		int start = atoi(dt[2]);
		int end = atoi(dt[3])+1;
		for(int load = start; load<end; load++)
		{
			static CBitmapHandle hbit;
			if(_CONGDI::SkinLoad(_RESMODULE,load,dt[1],hbit))
				dlgSkin.push_back(hbit);
		}
		mapSkin.SetAt(sk,dlgSkin);
		dt.clear();
		loadstr="";
	}
	strSkin="";
	skindata.clear();
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
vecDlgRgn CDialogRepository::GethRen(UINT uid)
{
	return mapMask[uid];
}
CRgnHandle CDialogRepository::GethRen(UINT uid, UINT Num)
{
	vecDlgRgn gn;	gn = mapMask[uid];
	return gn[Num];
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
vecDlgSkin  CDialogRepository::GetSkin(UINT uid)
{
	return mapSkin[uid];
}
CBitmapHandle  CDialogRepository::GetSkin(UINT uid, UINT Num)
{
	vecDlgSkin bt;	bt = mapSkin[uid];
	return bt[Num];
}

#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CButtonRepository::CButtonRepository(void)
{
	
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CButtonRepository::~CButtonRepository(void)
{
	POSITION pos = mapMask.GetStartPosition();
	while(pos)
	{
		DeleteObject(mapMask.GetNextValue(pos));
	}
	mapMask.RemoveAll();
	pos = mapSkin.GetStartPosition();
	while(pos)
	{
		vecbmBut butbit;
		butbit = mapSkin.GetNextValue(pos);
		for(int but = 0; but<(int)butbit.size(); but++)
		{
			butbit[but].DeleteObject();
		}
	}
	mapSkin.RemoveAll();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CButtonRepository::init()
{

	//버튼 마스크 저장
	CString strMask;
	vecString maskdata;
	strMask.LoadString(_RESMODULE, IDS_BUTTONMASK);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strMask, maskdata);
	int mkstart = atoi(maskdata[2]);
	int mkend = atoi(maskdata[3])+1;

	for(int mk = mkstart; mk<mkend; mk++)
	{
		static HRGN hRgn;
		if(_CONGDI::ImageLoadRgn(_RESMODULE,mk,maskdata[1],hRgn))
			mapMask.SetAt(mk,hRgn);
	}
	maskdata.clear();

	//버튼 스킨 저장

	CString strSkin;
	vecString skindata;
	strSkin.LoadString(_RESMODULE, IDS_BUTTONSKIN);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strSkin, skindata);
	int skstart = atoi(skindata[2]);
	int skend = atoi(skindata[3])+1;

	for(int sk = skstart; sk<skend; sk++)
	{
		vecbmBut butbit;
		if(_CONGDI::ImageLoadButton(_RESMODULE,sk,skindata[1],butbit))
			mapSkin.SetAt(sk,butbit);
		butbit.clear();
	}
	skindata.clear();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HRGN CButtonRepository::GethRen(UINT uid)
{
	return mapMask[uid];
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
vecbmBut  CButtonRepository::GetSkin(UINT uid)
{
	return mapSkin[uid];
}
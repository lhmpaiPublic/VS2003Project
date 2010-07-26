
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

	pos = mapSkin.GetStartPosition();
	while(pos)
	{
		vecBut butbit = mapSkin.GetNextValue(pos);
		for(int but = 0; but<(int)butbit.size(); but++)
		{
			butbit[but].DeleteObject();
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CButtonRepository::init()
{
	//버튼 마스크 저장
	static HRGN hRgn;
	_CONGDI::ImageLoadRgn(_Module.GetResourceInstance(),IDR_BUTTONMK1,"BUTTONMK",hRgn);
	mapMask.SetAt(IDR_BUTTONMK1,hRgn);
	_CONGDI::ImageLoadRgn(_Module.GetResourceInstance(),IDR_BUTTONMK2,"BUTTONMK",hRgn);
	mapMask.SetAt(IDR_BUTTONMK2,hRgn);
	_CONGDI::ImageLoadRgn(_Module.GetResourceInstance(),IDR_BUTTONMK3,"BUTTONMK",hRgn);
	mapMask.SetAt(IDR_BUTTONMK3,hRgn);
	_CONGDI::ImageLoadRgn(_Module.GetResourceInstance(),IDR_BUTTONMK4,"BUTTONMK",hRgn);
	mapMask.SetAt(IDR_BUTTONMK4,hRgn);
	_CONGDI::ImageLoadRgn(_Module.GetResourceInstance(),IDR_BUTTONMK5,"BUTTONMK",hRgn);
	mapMask.SetAt(IDR_BUTTONMK5,hRgn);

	//버튼 스킨 저장
	vecBut butbit;
	_CONGDI::ImageLoadButton(_Module.GetResourceInstance(),IDR_BUTTON1,"BUTTON",butbit);
	mapSkin.SetAt(IDR_BUTTON1,butbit);
	butbit.clear();
	_CONGDI::ImageLoadButton(_Module.GetResourceInstance(),IDR_BUTTON2,"BUTTON",butbit);
	mapSkin.SetAt(IDR_BUTTON2,butbit);
	butbit.clear();
	_CONGDI::ImageLoadButton(_Module.GetResourceInstance(),IDR_BUTTON3,"BUTTON",butbit);
	mapSkin.SetAt(IDR_BUTTON3,butbit);
	butbit.clear();
	_CONGDI::ImageLoadButton(_Module.GetResourceInstance(),IDR_BUTTON4,"BUTTON",butbit);
	mapSkin.SetAt(IDR_BUTTON4,butbit);
	butbit.clear();
	_CONGDI::ImageLoadButton(_Module.GetResourceInstance(),IDR_BUTTON5,"BUTTON",butbit);
	mapSkin.SetAt(IDR_BUTTON5,butbit);
	butbit.clear();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
HRGN CButtonRepository::GethRen(UINT uid)
{
	HRGN value=NULL;
	mapMask.Lookup(uid,value);
	return value;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
vecBut CButtonRepository::GetSkin(UINT uid)
{
	vecBut value;
	mapSkin.Lookup(uid,value);
	return value;
}
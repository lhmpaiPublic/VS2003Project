#ifndef __TEMPLATESCARD_H__
#define __TEMPLATESCARD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateSCard : public myTSCard
{
private:
	TClass* SCardObject; 
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_TakeScardInfo)();
	void (TClass::*_LoadScardInfo)();
	void (TClass::*_step)(float _floop);
public:
	//持失切
	CTemplateSCard(void):
	SCardObject(NULL),
	_Callfunc(NULL),
	_TakeScardInfo(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateSCard(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*SCardObject.*_Callfunc)(callfunc);
	}
	virtual void TakeSCardInfo()
	{
		if(_TakeScardInfo)
			(*SCardObject.*_TakeScardInfo)();
	}
	virtual void LoadSCardInfo()
	{
		if(_LoadScardInfo)
			(*SCardObject.*_LoadScardInfo)();
	}
	virtual void step(float _floop=0)
	{
		if(_step)
			(*SCardObject.*_step)(_floop);
	}
	void SetClass(TClass* _classObject)
	{
		SCardObject=_classObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void SetTakeScardInfo(void(TClass::*_func)())
	{
		_TakeScardInfo=_func;
	}
	void SetLoadScardInfo(void(TClass::*_func)())
	{
		_LoadScardInfo=_func;
	}
	void Setstep(void(TClass::*_func)(float _floop))
	{
		_step=_func;
	}
	void ReleaseClase()
	{
		if(SCardObject)
		{
			delete SCardObject; SCardObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATESCARD_H__
#ifndef __TEMPLATEENCRPSEEDX_H__
#define __TEMPLATEENCRPSEEDX_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateEncrypSeedx : public myTEncrypt
{
private:
	TClass* SeedxObject; 
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_step)(float);
	int (TClass::*_Man_SessionKeyGeneration)(BYTE[], BYTE[], BYTE[], BYTE[]);
	int (TClass::*_Seed_Encrypt)(int, BYTE *, int, BYTE[]);
public:
	//持失切
	CTemplateEncrypSeedx(void):
	SeedxObject(NULL),
	_Callfunc(NULL),
	_step(NULL),
	_Man_SessionKeyGeneration(NULL),
	_Seed_Encrypt(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateEncrypSeedx(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*SeedxObject.*_Callfunc)(callfunc);
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*SeedxObject.*_step)(_et);
	}
	virtual int Man_SessionKeyGeneration(BYTE szCardRandom[], BYTE szHostRandom[], BYTE szKey[], BYTE szResult[])
	{
		if(_Man_SessionKeyGeneration)
			(*SeedxObject.*_Man_SessionKeyGeneration)( szCardRandom, szHostRandom, szKey, szResult);
		return 0;
	}
	virtual int Seed_Encrypt(int nMode, BYTE *inData, int nLen, BYTE nKey[])
	{
		if(_Seed_Encrypt)
			(*SeedxObject.*_Seed_Encrypt)(nMode, inData, nLen, nKey);
		return 0;
	}
	void SetClass(TClass* _classObject)
	{
		SeedxObject=_classObject;
	}
	TClass* GetClass()
	{
		return SeedxObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void Setstep(void(TClass::*_func)(float))
	{
		_step=_func;
	}
	void SetMan_SessionKeyGeneration(int(TClass::*_func)(BYTE[], BYTE[], BYTE[], BYTE[]))
	{
		_Man_SessionKeyGeneration=_func;
	}
	void SetSeed_Encrypt(int(TClass::*_func)(int, BYTE *, int, BYTE[]))
	{
		_Seed_Encrypt=_func;
	}
	void ReleaseClase()
	{
		if(SeedxObject)
		{
			delete SeedxObject; SeedxObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATEENCRPSEEDX_H__
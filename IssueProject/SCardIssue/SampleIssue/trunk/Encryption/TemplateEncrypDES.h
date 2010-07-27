#ifndef __TEMPLATEENCRPDES_H__
#define __TEMPLATEENCRPDES_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

template<typename TClass>
class CTemplateEncrypDES : public myTDESEncrypt
{
private:
	TClass* DESObject; 
	void (TClass::*_Callfunc)(UINT);
	void (TClass::*_step)(float _et);
	CString (TClass::*_StrToEnc)(CString szSour, CString szKey, int nFlag);
	int (TClass::*_SessionKeyGeneration_SCP02)(BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[]);
	int (TClass::*_VOP_MAC)(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum);
	int (TClass::*_MAC_KeyGeneration_SCP02)(BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[]);
	int (TClass::*_VOP_MAC_SCP02)(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum);
public:
	//持失切
	CTemplateEncrypDES(void):
	DESObject(NULL),
	_Callfunc(NULL),
	_step(NULL),
	_StrToEnc(NULL),
	_SessionKeyGeneration_SCP02(NULL),
	_VOP_MAC(NULL),
	_MAC_KeyGeneration_SCP02(NULL),
	_VOP_MAC_SCP02(NULL)
	{
	}
	//社瑚切
	virtual ~CTemplateEncrypDES(void)
	{
		ReleaseClase();
	}
	virtual void Callfunc(UINT callfunc)
	{
		if(_Callfunc)
			(*DESObject.*_Callfunc)(callfunc);
	}
	virtual CString StrToEnc(CString szSour, CString szKey, int nFlag=0)
	{
		if(_StrToEnc)
			return (*DESObject.*_StrToEnc)(szSour, szKey, nFlag);
		return "";
	}
	virtual int SessionKeyGeneration_SCP02(BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[])
	{
		if(_SessionKeyGeneration_SCP02)
			return (*DESObject.*_SessionKeyGeneration_SCP02)(szCardRandom ,szHostRandom ,szKey , szResult);
		return 0;
	}
	virtual int VOP_MAC(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum)
	{
		if(_VOP_MAC)
			return (*DESObject.*_VOP_MAC)(Sv , PBlock , Key , nNum);
		return 0;
	}
	virtual int MAC_KeyGeneration_SCP02(BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[])
	{
		if(_MAC_KeyGeneration_SCP02)
			return (*DESObject.*_MAC_KeyGeneration_SCP02)(szCardRandom, szHostRandom, szKey, szResult);
		return 0;
	}
	virtual int VOP_MAC_SCP02(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum)
	{
		if(_VOP_MAC_SCP02)
			return (*DESObject.*_VOP_MAC_SCP02)(Sv, PBlock, Key, nNum);
		return 0;
	}
	virtual void step(float _et=0)
	{
		if(_step)
			(*DESObject.*_step)(_et);
	}
	void SetClass(TClass* _classObject)
	{
		DESObject=_classObject;
	}
	TClass* GetClass()
	{
		return DESObject;
	}
	void SetCallfunc(void(TClass::*_func)(UINT))
	{
		_Callfunc=_func;
	}
	void Setstep(void(TClass::*_func)(float))
	{
		_step=_func;
	}
	void SetStrToEnc(CString(TClass::*_func)(CString , CString , int))
	{
		_StrToEnc=_func;
	}
	void SetSessionKeyGeneration_SCP02(int(TClass::*_func)(BYTE [] , BYTE [] , BYTE [] , BYTE []))
	{
		_SessionKeyGeneration_SCP02=_func;
	}
	void SetVOP_MAC(int(TClass::*_func)(BYTE *, BYTE * , BYTE *, int))
	{
		_VOP_MAC=_func;
	}
	void SetMAC_KeyGeneration_SCP02(int(TClass::*_func)(BYTE [], BYTE [], BYTE [], BYTE []))
	{
		_MAC_KeyGeneration_SCP02=_func;
	}
	void SetVOP_MAC_SCP02(int(TClass::*_func)(BYTE *, BYTE *, BYTE *, int))
	{
		_VOP_MAC_SCP02=_func;
	}
	void ReleaseClase()
	{
		if(DESObject)
		{
			delete DESObject; DESObject=NULL;
		}
	}
};
#endif//#ifndef __TEMPLATEENCRPDES_H__
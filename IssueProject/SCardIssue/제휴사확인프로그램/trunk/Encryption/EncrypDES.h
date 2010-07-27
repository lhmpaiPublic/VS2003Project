#ifndef __ENCRYPDES_H__
#define __ENCRYPDES_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CEncrypDES
{
public:
	//持失切
	CEncrypDES(void);
	//社瑚切
	~CEncrypDES(void);
	void init();
	void Callfunc(UINT callfunc);
	CString StrToEnc(CString szSour, CString szKey, int nFlag);
	int SessionKeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] );
};
#endif//#ifndef __ENCRYPDES_H__

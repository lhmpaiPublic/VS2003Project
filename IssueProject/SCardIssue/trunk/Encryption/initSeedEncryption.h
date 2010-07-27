#ifndef __INITENCYPTION_H__
#define __INITENCYPTION_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CinitEncryption
{
	static myTEncrypt* Seedx;
	static myTEncrypt* Des;
public:
	//持失切
	CinitEncryption(void);
	//社瑚切
	~CinitEncryption(void);
	void init();
	static myTEncrypt* GetSeedxPointer(){return Seedx;}
	static myTEncrypt* GetDESPointer(){return Des;}
};
#endif//#ifndef __INITENCYPTION_H__

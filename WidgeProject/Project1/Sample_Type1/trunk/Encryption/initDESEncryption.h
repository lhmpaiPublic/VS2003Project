#ifndef __INITDESENCYPTION_H__
#define __INITDESENCYPTION_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CinitDESEncryption
{
	static myTDESEncrypt* Des;
public:
	//持失切
	CinitDESEncryption(void);
	//社瑚切
	~CinitDESEncryption(void);
	void init();
	static myTDESEncrypt* GetDESPointer(){return Des;}
};
#endif//#ifndef __INITDESENCYPTION_H__

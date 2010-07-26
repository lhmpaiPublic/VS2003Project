#ifndef __INITSCARDINFO_H__
#define __INITSCARDINFO_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CInitSCardinfo
{
	static myTSCard* card;
public:
	//持失切
	CInitSCardinfo(void);
	//社瑚切
	~CInitSCardinfo(void);
	void init();
	static myTSCard* GetSCPointer(){return card;}
};
#endif//#ifndef __INITSCARDINFO_H__
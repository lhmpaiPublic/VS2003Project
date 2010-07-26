#ifndef __SCARDINFO_H__
#define __SCARDINFO_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSCardCommunit;
class CSCardinfo
{
	typedef struct _CardInfo
	{
		CString Chipnum;
		CString version;
		CString info;
		void operator=(const _CardInfo& f)
		{
			if(this!=&f)
			{
				Chipnum=f.Chipnum;version=f.version;info=f.info;
			}
		}
	} CardInfo;
	vecString SCard;
	size_t SCvecSize;
	CString SCConnectstr;
	CSCardCommunit* SCardCommunit;
	CardInfo SCActiveinfo;
public:
	//생성자
	CSCardinfo(void);
	//소멸자
	~CSCardinfo(void);
	void init();
	void Callfunc(UINT callfunc);
	BOOL SmartCardSetting(vecString _scard);
	void TakeSCardList();
	void step(float _floop);
	void LoadSCardInfo();
};
#endif//#ifndef __SCARDINFO_H__
//**********************************************//
//       Chipnum Chipnum.Mid(0,16); 전체  Chipnum..Left(16);
//       Chipnum.Mid(0,2); 칩 종류 M350, AQ20, AQ20A  //Chipnum.Left(2);
//       Chipnum.Mid(2,4); 제휴사 코드 cooper
//       Chipnum.Mid(6,2)  년도 2000 + 2자리
//       Chipnum.Mid(8,8); //칩 시리얼   Chipnum.R(8);
//       version   version.Left(4); 전체
//       info      info.Mid(0,34); 전체 info.Left(34);
//       info.Mid(0,6);  발급기관(PP)  
//       info.Mid(6,4);  지점(BAR)
//       info.Mid(10,8);  날짜
//       info.Mid(18,4);  카드타입
//       info.Mid(22,4);  서비스형태 
//       info.Mid(26,8);   ?
//*************************************************//

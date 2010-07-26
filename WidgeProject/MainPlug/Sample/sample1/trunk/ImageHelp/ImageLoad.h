#ifndef __IMAGELOAD_H__
#define __IMAGELOAD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CImageLoad
{
	HBITMAP hbit;
public:
	//생성자
	CImageLoad(void);
	//소멸자
	~CImageLoad(void);
	//png, bmp, jpg 파일 로드 CImage 클래스로 로드함수
	BOOL ImageLoad(HMODULE hModule,UINT ResourceName, LPCTSTR ResourceType);
	BOOL ImagefileLoad(LPCTSTR filename);
	void Draw(HDC hdc,RECT rc);
};
#endif//#ifndef __IMAGELOAD_H__
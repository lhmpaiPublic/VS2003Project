
#ifndef __GENREFERENCE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __GENREFERENCE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _UNICODE
#define tstring wstring
#else
#define tstring string
#endif 
//
typedef vector<int> vecInt;
typedef vector<CString> vecString;
typedef vector<short> vecShort;
typedef vector<char> vecChar;
//
typedef vector<CPoint> vecPoint;
//스트링 저장
typedef CAtlArray<CString> AtlArrayString;
//버튼 이미지 핸들 저장
typedef std::vector<CBitmapHandle> vecbmBut;
//리스트 이미지 핸들 저장
typedef std::vector<CBitmapHandle> vecbmList;

//벡터에 다이얼로그 Rgn 저장
typedef std::vector<CBitmapHandle> vecDlgSkin;
//팔레트 생성 핸들 저장
typedef std::vector<CPaletteHandle> vecDlgpalette;
//Rgn 이미지 핸들 저장
typedef std::vector<CRgnHandle> vecDlgRgn;

//스트링 저장 CAtlMap
typedef CAtlMap<CString,CString,CStringElementTraits<CString> > sstAtlMap;
typedef CAtlMap<CString,CString,CStringElementTraits<CString> >::CPair* sstpPair;

#endif //__GENREFERENCE_B7A15A9D01DC403996FC45F7F92F52D3_H__
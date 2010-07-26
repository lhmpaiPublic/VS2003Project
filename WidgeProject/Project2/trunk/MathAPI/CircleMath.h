
#ifndef __CIRCLEMATH_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __CIRCLEMATH_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#define  MAX_COORDINATES 8
class CCircleMath
{
	vecPoint point;
public:
	CCircleMath();
	~CCircleMath();
	void init(CPoint _center, int fram, int _rad);
	int insertFrame(int fram);
	CPoint GetPoint(int& index);
};
#endif// __CIRCLEMATH_B7A15A9D01DC403996FC45F7F92F52D3_H__


#include "stdAfx.h"
#include <math.h>
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CCircleMath::CCircleMath()
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CCircleMath::~CCircleMath()
{}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
#define  PI 3.14
void CCircleMath::init(CPoint _center, int fram, int _rad)
{
	float add=360.f/(fram*MAX_COORDINATES);
	double radian=PI/180.f;
	for(int fm=0, re=0; fm<360; fm=(int)(add*re),re++)
	{
		CPoint pt;
		pt.x=(int)(sin(fm*radian)*_rad + _center.x);
		pt.y=(int)(-cos(fm*radian)*_rad + _center.y);
		point.push_back(pt);

	}
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
int CCircleMath::insertFrame(int fram)
{
	return 360/fram;
}
CPoint CCircleMath::GetPoint(int& index)
{
	index++;
	if(index>=(int)point.size())
		index=0;
	return point[index];
}
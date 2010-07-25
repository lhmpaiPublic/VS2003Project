// BuffCanvas.cpp: implementation of the CBuffCanvas class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "BuffCanvas.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBuffCanvas::CBuffCanvas(CWnd *pWnd, CRect bounds, COLORREF bkColor, bool isTransparent)
{
	CPaintDC dc(pWnd);
	
	m_bounds = bounds;
	m_pWnd = pWnd;
	m_pDC = new CDC;
	m_colorTransparent = bkColor;
	m_bShowBackground = isTransparent;

	m_bmOffScreen.CreateCompatibleBitmap(&dc, bounds.right, bounds.bottom);
	m_pDC->CreateCompatibleDC(&dc);
	m_pDC->SelectObject(m_bmOffScreen);

	CBrush myBrush(m_colorTransparent);
	CPen myPen(PS_SOLID, 1, m_colorTransparent);
	m_pDC->SelectObject(myBrush);
	m_pDC->SelectObject(myPen);
	m_pDC->Rectangle(m_bounds);
}

CBuffCanvas::~CBuffCanvas()
{

}

///////////////////////////////////////////////////////////////////////
//  Rotation Functions

void CBuffCanvas::Rotate(int degrees)
{

	// Calculate the origin and input into the rotate
	CPoint origin(m_bounds.left + m_bounds.Width()/2, m_bounds.top + m_bounds.Height()/2);
	Rotate(degrees, origin);
}

void CBuffCanvas::Rotate(int degrees, CPoint origin)
{
	// Change from degrees to radians
	double dRadians = degrees / 180.00 * 3.14159265358979;

	// Temp canvas to rotate image onto
	CPaintDC tempCanvas(m_pWnd);
	CDC tempDC;
	CBitmap tempMap;

	tempMap.CreateCompatibleBitmap(&tempCanvas, m_bounds.right, m_bounds.bottom);
	tempDC.CreateCompatibleDC(&tempCanvas);
	tempDC.SelectObject(tempMap);

	
	// Go through the final rows and columns, filling in the data
	for (int cols = m_bounds.left; cols < m_bounds.right; cols++) 
	{
        for (int rows = m_bounds.top; rows < m_bounds.bottom; rows++) 
		{
			POINT before;
			POINT after;

			after.x = cols;
			after.y = rows;

			// Calculate the original x and y
			int x1 = Round((after.x-origin.x) * cos(dRadians) - (after.y-origin.y) * sin(dRadians) + origin.x);
			int y1 = Round((after.y-origin.y) * cos(dRadians) + (after.x-origin.x) * sin(dRadians) + origin.y);
			
			before.x = x1;
			before.y = y1;

			// Do the copy
			if(before.x > m_bounds.left && before.x < m_bounds.right && before.y < m_bounds.bottom && before.y > m_bounds.top)
				tempDC.SetPixel(after, m_pDC->GetPixel(before));
			else
				tempDC.SetPixel(after, m_colorTransparent);
        }
    }
	
	// Copy temp image back to the original
	m_pDC->BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), &tempDC, m_bounds.left, m_bounds.top, SRCCOPY);
}


////////////////////////////////////////////////////////////////////////
//  Drawing Methods

void CBuffCanvas::Draw(CDC *screen)
{
	if(m_bShowBackground)
	{
		CDC bgDC, objDC, maskDC;
		CBitmap bgMap, objMap, maskMap;

		// Load bit mask
		PrepareMask(screen, &maskMap);
		maskDC.CreateCompatibleDC(NULL);
		maskDC.SelectObject(maskMap);

		// Load background
		bgMap.CreateCompatibleBitmap(screen, m_bounds.right, m_bounds.bottom);
		bgDC.CreateCompatibleDC(screen);
		bgDC.SelectObject(bgMap);
		bgDC.BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), &maskDC, m_bounds.left, m_bounds.top, SRCCOPY);
		bgDC.BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), screen, m_bounds.left, m_bounds.top, SRCERASE);

		// Load image
		objMap.CreateCompatibleBitmap(screen, m_bounds.right, m_bounds.bottom);
		objDC.CreateCompatibleDC(screen);
		objDC.SelectObject(objMap);
		objDC.BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), &maskDC, m_bounds.left, m_bounds.top, SRCCOPY);
		objDC.BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), m_pDC, m_bounds.left, m_bounds.top, SRCAND);
	
		// Stack images
		bgDC.BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), &objDC, m_bounds.left, m_bounds.top, SRCPAINT);
		
		// Copy to screen
		screen->BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), &bgDC, m_bounds.left, m_bounds.top, SRCCOPY);	
	}
	else
	{
		screen->BitBlt(m_bounds.left, m_bounds.top, m_bounds.Width(), m_bounds.Height(), m_pDC, m_bounds.left, m_bounds.top, SRCCOPY);	
	}
}

CDC* CBuffCanvas::GetDC()
{
	// Return the DC so user can do the drawing
	return m_pDC;
}

/////////////////////////////////////////////////////////////////////////
//  Helper Methods

int CBuffCanvas::Round(double num)
{
	int temp = (int)(num * 10);

	if(temp % 10 < 4)
		return (int)floor(num);
	else
		return (int)ceil(num);

}

/////////////////////////////////////////////////////////////////////////
// Bitmap with white for valid data, and black for invalid data

CBitmap* CBuffCanvas::PrepareMask(CDC* pDC, CBitmap * bitMask)
{
	// First, check to make sure they gave us a valid bitmap
	if(!bitMask) return NULL;
	
	// Create the mask bitmap
	CDC maskDC;
	bitMask->CreateBitmap(m_bounds.right,m_bounds.bottom, 1, 1, NULL);	
	maskDC.CreateCompatibleDC(NULL);
	maskDC.SelectObject(bitMask);
   
	// Create the temp bitmap to do the work on
	CDC tempDC;
	CBitmap tempMap;
	tempMap.CreateCompatibleBitmap(pDC, m_bounds.right, m_bounds.bottom);
	tempDC.CreateCompatibleDC(pDC);
	tempDC.SelectObject(tempMap);

	COLORREF colorWhite = RGB(255,255,255);
	COLORREF colorComplement = colorWhite - m_colorTransparent;
	
	// Fill the background in with the transparent color for the BitBlt's
	CBrush myBrush(colorComplement);
	CPen myPen(PS_SOLID, 1, colorComplement);
	tempDC.SelectObject(myBrush);
	tempDC.SelectObject(myPen);
	tempDC.Rectangle(m_bounds);

	// Do the copy operations to get the black and white mask
	tempDC.BitBlt(0,0,m_bounds.right, m_bounds.bottom, m_pDC, 0, 0, SRCINVERT);
	maskDC.BitBlt(0,0,m_bounds.right, m_bounds.bottom, &tempDC, 0, 0, NOTSRCCOPY);

	return bitMask;
}

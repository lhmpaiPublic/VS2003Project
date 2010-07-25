// StaticAnimation.cpp : 구현 파일입니다.
//

#include "stdAfx.h"
#include "StaticAnimation.h"
#include "../MyQWidgetDlg.h"

// CStaticAnimation
#define  STATICTOOLTIP_MAXWIDTH  90
IMPLEMENT_DYNAMIC(CStaticAnimation, CStatic)
CStaticAnimation::CStaticAnimation():
butset(ANIBUT_NON),
binit(0),
dwAnicount(0),
animationsec(0),
aniloop(0),
ecAni(0),
Width(0),
Height(0),
delaytime(0),
balwaysani(0),
LinkFlag(0),
Link(0),
bHome(0),
bHomeLink(0)
{
}

CStaticAnimation::~CStaticAnimation()
{
}

BEGIN_MESSAGE_MAP(CStaticAnimation, CStatic)
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CStaticAnimation 메시지 처리기입니다.


void CStaticAnimation::PreSubclassWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CStatic::PreSubclassWindow();
}

BOOL CStaticAnimation::init(void (CMyQWidgetDlg::*f)(CPoint p), CWnd* p,DWORD start, BYTE end,DWORD pos,DWORD tooltip, DWORD anisec,BOOL bani)
{
	if(!CStaticGDI::hUse)
	{
		_SFILE::logfile("11009");
		MessageBox("lib로드해라","MYQ");
		return FALSE;
	}
	if(binit)
	{
		DeleteItemAll(); binit = FALSE;		
	}
	vector<int> data;
	CString str;
	str.LoadString(CStaticGDI::hUse,pos);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			pfunc=f;
			pPWnd=p;
			if(data[6])
				delaytime=animationsec=data[6];
			else
				delaytime=animationsec=anisec;
			if(data[5])
				end=(BYTE)data[5];
			dwAnicount=end-1;
			balwaysani= bani;
			CImage* tempImage=NULL;
			for(DWORD im= start; im<start+end; im++)
			{
				tempImage=new CImage;
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,im,"IMAGE",*tempImage))
				{
					if(tempImage)
					{
						anyImage.push_back(tempImage);
					}
					/*d2picture d;
					d.LoadBITMAP((HBITMAP)*tempImage);
					char n[64];
					sprintf(n,"%dImage.jpg",im);
					d.SaveJPG(n);*/
				}
				tempImage=NULL;
			}
			Width=anyImage[0]->GetWidth();
			Height=anyImage[0]->GetHeight();
			RECT rcp;
			p->GetClientRect(&rcp);

			if(data[0])
				SetWindowPos(p,rcp.left+data[1],rcp.top+data[2],Width,Height, SWP_NOZORDER);
			LinkFlag=data[3];
			Link=data[4];
			binit=TRUE;
			if(tooltip)
			{
				SetToolTipText(tooltip,TRUE);
			}
			data.clear();
			return binit;
		}
		else
		{
			SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
			data.clear();
		}
	}
	else
	{
		SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
	}
	return FALSE;
}

void CStaticAnimation::stepLoop(BYTE et)
{
	memset(&mywinrc,0,sizeof(mywinrc));
	GetWindowRect(&mywinrc);
	BYTE oldecAni = ecAni;
	get_delay(et);
	if(oldecAni != ecAni)
	{
		aniloop=ecAni&0x0F;
	}
	InvalidateRect(NULL);
}
void CStaticAnimation::SetEc(BYTE& v,BYTE a)
{
	int t=v&0x0F;
	t++;
	if(t>a)
		t=0;  
	v=(a<<4)|(t&0x0F);
}
void CStaticAnimation::get_delay(BYTE dt)
{
	POINT point;
	GetCursorPos(&point);
	if(aniloop||balwaysani)
	{
		if(delaytime>0)
			delaytime-=dt;
		else if(delaytime<=0)
		{
			SetEc(ecAni,dwAnicount); delaytime=animationsec;
		}
	}
	else if((mywinrc.left<point.x&&point.x<(mywinrc.left+Width))&&(mywinrc.top<point.y&&point.y<(mywinrc.top+Height)))
	{
		if(delaytime>0)
			delaytime-=dt;
		else if(delaytime<=0)
		{
			SetEc(ecAni,dwAnicount); delaytime=animationsec;
		}
	}
}
void CStaticAnimation::Draw()
{
	if(aniloop<anyImage.size())
	{
		CDC *pDC=GetDC();
		if(!anyImage[aniloop]->IsNull())
		{
			anyImage[aniloop]->TransparentBlt(pDC->m_hDC,0,0,Width, Height,0,0,Width, Height,RGB(100,100,100));
		}
		ReleaseDC(pDC);
	}
}
void CStaticAnimation::Draw(CDC* pDC)
{
	if(aniloop<anyImage.size())
	{
		if(!anyImage[aniloop]->IsNull())
		{
			anyImage[aniloop]->TransparentBlt(pDC->m_hDC,0,0,Width, Height,0,0,Width, Height,RGB(100,100,100));
		}
	}
}

BOOL CStaticAnimation::HTCClient(CPoint point)
{
	if((mywinrc.left<point.x&&point.x<(mywinrc.left+Width))&&(mywinrc.top<point.y&&point.y<(mywinrc.top+(Height/2))))
		return TRUE;
	return FALSE;
}
BOOL CStaticAnimation::ButtonClicked(CPoint point)
{
	if((mywinrc.left<point.x&&point.x<(mywinrc.left+Width))&&(mywinrc.top<point.y&&point.y<(mywinrc.top+Height)))
		return TRUE;
	return FALSE;
}
void CStaticAnimation::OnDestroy()
{
	CStatic::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	DeleteItemAll();
}

BOOL CStaticAnimation::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//return TRUE;
	return CStatic::OnEraseBkgnd(pDC);
}
void CStaticAnimation::DeleteItemAll(void)
{
	for(DWORD im= 0; im<(DWORD)anyImage.size(); im++)
	{
		delete anyImage[im];
	}
	anyImage.clear();
}

BOOL CStaticAnimation::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CStatic::PreTranslateMessage(pMsg);
}
void CStaticAnimation::SetToolTipText(int nId, BOOL bActivate)
{
	if(!CStaticGDI::hUse)
		return;
	CString sText;
	// load string resource
	sText.LoadString(CStaticGDI::hUse,nId);
	CString define;
	define.LoadString(CStaticGDI::hUse, IDS_TOOLTIP_MAIN_DEFINE);
	if(define.GetLength())
	{
		if(sText==define)
			bHome=TRUE;
	}
	// If string resource is not empty
	if (sText.IsEmpty() == FALSE) SetToolTipText(&sText, bActivate);
}

// Set the tooltip with a CString
void CStaticAnimation::SetToolTipText(CString* spText, BOOL bActivate)
{
	// We cannot accept NULL pointer
	if (spText == NULL) return;

	// Initialize ToolTip
	InitToolTip();

	// If there is no tooltip defined then add it
	if (m_ToolTip.GetToolCount() == 0)
	{
		CRect rectBtn; 
		GetClientRect(rectBtn);
		m_ToolTip.AddTool(this, (LPCTSTR)*spText, rectBtn, 1);
	}

	// Set text for tooltip
	m_ToolTip.UpdateTipText((LPCTSTR)*spText, this, 1);
	m_ToolTip.Activate(bActivate); 
}
void CStaticAnimation::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		// Create ToolTip control
		m_ToolTip.Create(this,TTS_BALLOON|WS_POPUP|WS_EX_TOOLWINDOW);
		// Create inactive
		m_ToolTip.SetMaxTipWidth(STATICTOOLTIP_MAXWIDTH);
		//m_ToolTip.SetMargin(CRect(5,5,5,5)) //여백 설정함수
		m_ToolTip.Activate(FALSE);
	}
}

void CStaticAnimation::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(bHome)
	{
		if(CStaticGDI::pMainWnd)
			CStaticGDI::pMainWnd->ActiveMask1();
		bHomeLink=TRUE;
	}
	else
	{
		if(CStaticGDI::pMainWnd)
			(CStaticGDI::pMainWnd->*pfunc)(point);
	}
	CStatic::OnLButtonDown(nFlags, point);
}

void CStaticAnimation::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(bHome)
	{
		if(CStaticGDI::pMainWnd&&bHomeLink)
		{
			CStaticGDI::pMainWnd->PostMessage(WM_MOUSEMOVE); bHomeLink=FALSE;
		}
	}
	CStatic::OnMouseMove(nFlags, point);
}

void CStaticAnimation::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	if(bHome)
	{
		if(bHomeLink)
		{
			if(CStaticGDI::pMainWnd)
			{
				(CStaticGDI::pMainWnd->*pfunc)(point);
			}
			bHomeLink=FALSE;
		}			
	}
	CStatic::OnLButtonUp(nFlags, point);
}
void CStaticAnimation::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Draw(&dc);
	// 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.
}

void CStaticAnimation::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO:  지정된 항목을 그리는 코드를 추가합니다.
}

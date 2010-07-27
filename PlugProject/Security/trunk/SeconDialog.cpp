// SeconDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Security.h"
#include "SecurityDlg.h"
#include "SeconDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SeconDialog dialog


SeconDialog::SeconDialog(CWnd* pParent /*=NULL*/)
	: CDialog(SeconDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(SeconDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void SeconDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SeconDialog)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SeconDialog, CDialog)
	//{{AFX_MSG_MAP(SeconDialog)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SeconDialog message handlers
	extern idx;
	extern monitor monitorinfo[4];
	
BOOL SeconDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here


	if(idx > 0)
		SetWindowPos(&wndNoTopMost,monitorinfo[0].x,0,monitorinfo[1].x,monitorinfo[1].y,SWP_NOZORDER|SWP_NOREPOSITION);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
static int width, height;
void SeconDialog::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
		
		
		HKEY  hKey;
		LONG  lResult;
		TCHAR SecuOptSet[255];
		DWORD dwType = REG_SZ;
		DWORD dwSize = 255;
		CString setting = "";
		int nDesktopHeight, nDesktopWidth;

		nDesktopWidth = monitorinfo[1].x - monitorinfo[0].x;
		nDesktopHeight = monitorinfo[1].y;

		lResult = RegOpenKeyEx(HKEY_CURRENT_USER, "Software\\AnyQuitous\\"+CSecurityDlg::cooper+"PokoUSB\\Setting", 0, KEY_READ, &hKey);
		if(lResult != ERROR_SUCCESS)
			return;

		if (lResult == ERROR_SUCCESS )
		{
			RegQueryValueEx( hKey , "PicturePath", NULL , &dwType, (LPBYTE)SecuOptSet, &dwSize);
			setting.Format(_T("%s"), SecuOptSet);

			if(setting != "")
			{
				m_Picture.Load(setting);
				
				width = m_Picture.m_Width;
				height = m_Picture.m_Height;
				if(width > nDesktopWidth || height > nDesktopHeight)
				{
					if( width <= height )
					{
						while(height > nDesktopHeight)
						{
							height = (int)(height * 0.9);
							width = (int)(width * 0.9);
						}
					}
					else if( width >= height )
					{
						while(width > nDesktopWidth)
						{
							height = (int)(height * 0.9);
							width = (int)(width * 0.9);
						}
					}
				}
				int x = nDesktopWidth/2 - width/2;
				int y = nDesktopHeight/2 - height/2;
				m_Picture.Show(&dc, CRect(x,y,width+x,height+y));
			}
			else
			{
				m_Picture.Load(CSecurityDlg::hUse,IDR_JPG_MONITOR, "JPG");		
				m_Picture.Show(&dc, CRect(0,0,nDesktopWidth,nDesktopHeight)); // Change Original Dimentions
				m_Picture.UpdateSizeOnDC(&dc); // Get Picture Dimentions In Pixels
			}
		}

		RegCloseKey(hKey);
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL SeconDialog::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch(pMsg->message)
	{
	case WM_KEYDOWN :
		{	
			/*if (pMsg->wParam == VK_F1 || pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE
				|| pMsg->wParam == VK_TAB || pMsg->wParam == VK_LWIN || pMsg->wParam == VK_RWIN)
				return TRUE;*/
		}
	case WM_SYSKEYDOWN :
		{
			return TRUE;
		}
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

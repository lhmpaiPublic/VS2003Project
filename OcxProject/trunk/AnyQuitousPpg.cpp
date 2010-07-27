// AnyQuitousPpg.cpp : Implementation of the CAnyQuitousPropPage property page class.

#include "stdafx.h"
#include "AnyQuitous.h"
#include "AnyQuitousPpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CAnyQuitousPropPage, COlePropertyPage)


/////////////////////////////////////////////////////////////////////////////
// Message map

BEGIN_MESSAGE_MAP(CAnyQuitousPropPage, COlePropertyPage)
	//{{AFX_MSG_MAP(CAnyQuitousPropPage)
	// NOTE - ClassWizard will add and remove message map entries
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Initialize class factory and guid

IMPLEMENT_OLECREATE_EX(CAnyQuitousPropPage, "ANYQUITOUS.AnyQuitousPropPage.1",
	0x4971f22c, 0x7228, 0x4a01, 0x8a, 0xb5, 0xce, 0x23, 0xc0, 0, 0x89, 0x4)


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousPropPage::CAnyQuitousPropPageFactory::UpdateRegistry -
// Adds or removes system registry entries for CAnyQuitousPropPage

BOOL CAnyQuitousPropPage::CAnyQuitousPropPageFactory::UpdateRegistry(BOOL bRegister)
{
	if (bRegister)
		return AfxOleRegisterPropertyPageClass(AfxGetInstanceHandle(),
			m_clsid, IDS_ANYQUITOUS_PPG);
	else
		return AfxOleUnregisterClass(m_clsid, NULL);
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousPropPage::CAnyQuitousPropPage - Constructor

CAnyQuitousPropPage::CAnyQuitousPropPage() :
	COlePropertyPage(IDD, IDS_ANYQUITOUS_PPG_CAPTION)
{
	//{{AFX_DATA_INIT(CAnyQuitousPropPage)
	// NOTE: ClassWizard will add member initialization here
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA_INIT
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousPropPage::DoDataExchange - Moves data between page and properties

void CAnyQuitousPropPage::DoDataExchange(CDataExchange* pDX)
{
	//{{AFX_DATA_MAP(CAnyQuitousPropPage)
	// NOTE: ClassWizard will add DDP, DDX, and DDV calls here
	//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA_MAP
	DDP_PostProcessing(pDX);
}


/////////////////////////////////////////////////////////////////////////////
// CAnyQuitousPropPage message handlers

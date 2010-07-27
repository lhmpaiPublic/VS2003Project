#if !defined(AFX_ANYQUITOUSPPG_H__89A502FD_DED9_4669_81F4_72F26BF45B30__INCLUDED_)
#define AFX_ANYQUITOUSPPG_H__89A502FD_DED9_4669_81F4_72F26BF45B30__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// AnyQuitousPpg.h : Declaration of the CAnyQuitousPropPage property page class.

////////////////////////////////////////////////////////////////////////////
// CAnyQuitousPropPage : See AnyQuitousPpg.cpp.cpp for implementation.

class CAnyQuitousPropPage : public COlePropertyPage
{
	DECLARE_DYNCREATE(CAnyQuitousPropPage)
	DECLARE_OLECREATE_EX(CAnyQuitousPropPage)

// Constructor
public:
	CAnyQuitousPropPage();

// Dialog Data
	//{{AFX_DATA(CAnyQuitousPropPage)
	enum { IDD = IDD_PROPPAGE_ANYQUITOUS };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Message maps
protected:
	//{{AFX_MSG(CAnyQuitousPropPage)
		// NOTE - ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ANYQUITOUSPPG_H__89A502FD_DED9_4669_81F4_72F26BF45B30__INCLUDED)

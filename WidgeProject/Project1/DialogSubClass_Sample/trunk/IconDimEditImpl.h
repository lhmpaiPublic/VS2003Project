#if !defined(__ICONDIMEDITIMPL_H__INCLUDED__)
#define __ICONDIMEDITIMPL_H__INCLUDED__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "IconEditImpl.h"
#include "DimEditImpl.h"

using mhfx::CIconEditImplT;
using mhfx::CDimEditImplT;

namespace mhfx
{

template<class T>
class CIconDimEditImplT :
 public CDimEditImplT<T>,
 public CIconEditImplT<T>
{
  BEGIN_MSG_HOOK_MAP(CIconDimEditImplT)
    CHAIN_MSG_HOOK_MAPS_MIXIN_BEGIN
      CHAIN_MSG_HOOK_MAP(CDimEditImplT<T>)
      CHAIN_MSG_HOOK_MAP(CIconEditImplT<T>)
    CHAIN_MSG_HOOK_MAPS_MIXIN_END
  END_MSG_HOOK_MAP()

  SET_ACTIVE_MSG_HOOK(CIconEditImplT<T>)

  // operations
public:
  
	BOOL IconDimEdit_Init(HWND hWnd, BOOL bDoNotHook = FALSE)
	{
    if( !CIconEditImplT<T>::IconEdit_Init(hWnd, bDoNotHook, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

    if( !CDimEditImplT<T>::DimEdit_Init(hWnd, NULL, (COLORREF)-1, TRUE/*do not hook*/, FALSE) )
    {
      ASSERT(FALSE);
      return FALSE;
    }

		return TRUE;
	}
	
	HWND IconDimEdit_Term()
	{
    // reverse order of subclassing performed

    CDimEditImplT<T>::DimEdit_Term();

    return CIconEditImplT<T>::IconEdit_Term();
	} 

};  // class CIconDimEditImplT : public CWindowImpl<CIconDimEditImplT, CEdit>, public CDimEditImplT<T>, public CIconEditImplT<T>

} // namespace mhfx

#endif  // #if !defined(__ICONDIMEDITIMPL_H__INCLUDED__)
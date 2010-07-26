#include "stdafx.h"
#include "Singleton.h"

template<class TClass> TClass* CDlgSingleton<TClass>::m_pInstance = NULL;
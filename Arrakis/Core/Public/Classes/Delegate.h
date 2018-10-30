#pragma once
#include "RHI/Public/Delegate.inl"  //more clever including

#define FUNC_DECLARE_DELEGATE(aDelegate, ...) using aDelegate = Delegate<__VA_ARGS__>;

#if 1
#    include "DelegateMacros.h"
#endif
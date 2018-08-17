#pragma once
#include "RHI/Public/ArrakisDelegate.inl"  //more clever including

#define FUNC_DECLARE_DELEGATE(aDelegate, ...) using aDelegate = Delegate<__VA_ARGS__>;

#if 1
#    include "ArrakisDelegateMacros.h"
#endif
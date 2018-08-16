#pragma once

#define DECLARE_DELEGATE(aDelegate) FUNC_DECLARE_DELEGATE(aDelegate, void)
#define DECLATE_DELEGATE_OneParam(aDelegate, ParamType1) \
    FUNC_DECLARE_DELEGATE(aDelegate, void, ParamType1)
#define DECLATE_DELEGATE_TwoParams(aDelegate, ParamType1, ParamType2) \
    FUNC_DECLARE_DELEGATE(aDelegate, void, ParamType1, ParamType2)
#define DECLATE_DELEGATE_ThreeParams(aDelegate, ParamType1, ParamType2, ParamType3) \
    FUNC_DECLARE_DELEGATE(aDelegate, void, ParamType1, ParamType2, ParamType3)
#define DECLATE_DELEGATE_FourParams(aDelegate, ParamType1, ParamType2, ParamType3, ParamType4) \
    FUNC_DECLARE_DELEGATE(aDelegate, void, ParamType1, ParamType2, ParamType3, ParamType4)

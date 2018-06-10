#pragma once 

#include <assert.h>
#include <functional>


template <typename R, typename... Args>
class Delegate//<R(Args...)>
{
    typedef R(*ProxyFunction)(void*, Args...);

    template <R(*Function)(Args...)>
    static inline R FunctionProxy(void*, Args... args)
    {
        return Function(std::forward<Args>(args)...);
    }

    template <class C, R(C::*Function)(Args...)>
    static inline R MethodProxy(void* instance, Args... args)
    {
        return (static_cast<C*>(instance)->*Function)(std::forward<Args>(args)...);
    }

    template <class C, R(C::*Function)(Args...) const>
    static inline R ConstMethodProxy(void* instance, Args... args)
    {
        return (static_cast<const C*>(instance)->*Function)(std::forward<Args>(args)...);
    }

public:
    Delegate()
        : mInstance(nullptr)
		 ,mProxy(nullptr)
    {
    }

    template <R(*Function)(Args...)>
    void Bind(void)
    {
        mInstance = nullptr;
		mProxy = &FunctionProxy<Function>;
    }

    template <class C, R(C::*Function)(Args...)>
    void Bind(C* instance)
    {
        mInstance = instance;
		mProxy = &MethodProxy<C, Function>;
    }

    template <class C, R(C::*Function)(Args...) const>
    void Bind(const C* instance)
    {
        mInstance = const_cast<C*>(instance);
		mProxy = &ConstMethodProxy<C, Function>;
    }

    R Invoke(Args... args) const
    {
        assert((mProxy != nullptr) && "Cannot invoke unbound Delegate. Call Bind() first.");
        return mProxy(mInstance, std::forward<Args>(args)...);
    }

private:
    void* mInstance;
	ProxyFunction mProxy;
};

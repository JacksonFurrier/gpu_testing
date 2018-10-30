#pragma once
#define ARRAKIS_CORE  //just for fun

class ARRAKIS_CORE Shell
{
  public:
    Shell() {}

    virtual void Run() = 0;
    virtual void Quit() = 0;

    virtual ~Shell() {}

    Shell(const Shell& aShell) = delete;
    Shell& operator=(const Shell& sh) = delete;
};
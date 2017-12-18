#pragma once
#define ARRAKIS_CORE //just for fun

#include "ArrakisTimeManager.h"

class ARRAKIS_CORE ArrakisShell{
public:
    ArrakisShell() : mTimeManager("time_statistics.txt") {}

    virtual void Run() = 0;
    virtual void Quit() = 0;

    virtual ~ArrakisShell() {}

    ArrakisShell(const ArrakisShell &aShell) = delete;
    ArrakisShell &operator=(const ArrakisShell &sh) = delete;

    ArrakisTimeManager mTimeManager; //for saving time
};
#pragma once

#include "TmpSharedEventQueue.h"

//This class is used to store the data shared between the shell and the renderer
class TmpSharedData
{
  public:
    SharedEventQueue mEventQueue;
};
#pragma once

#include <cstdint>

class ArrakisCommandBuffer;

class ArrakisCommandQueue
{
  public:
    ArrakisCommandQueue(uint32_t aFamilyIndex) : mFamilyIndex(aFamilyIndex) {}
    virtual ~ArrakisCommandQueue() = default;

    virtual void Execute(ArrakisCommandBuffer* aBuffer) = 0;
    virtual void WaitForIdle() = 0;

    //These methods are not thread safe, they are called from the manager object
    //Assign to a thread
    void Assign(/* Some thread data? */) { mAssignedCount++; }
    //The thread will no longer use this queue
    void Release(/* Some thread data? */) { mAssignedCount--; }

    uint32_t GetAssignedCount() const { return mAssignedCount; }

    uint32_t GetFamilyIndex() const { return mFamilyIndex; }

  private:
    const uint32_t mFamilyIndex;
    // number of threads this is used by
    uint32_t mAssignedCount = 0;
};
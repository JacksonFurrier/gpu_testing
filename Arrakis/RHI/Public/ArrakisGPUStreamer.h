#pragma once

#include <condition_variable>
#include <queue>
#include "RHI/export.h"

enum class ArrakisTaskType : uint8_t
{
    DATA_UPLOAD,
    DATA_DOWNLOAD
};

class ArrakisEvent;
class ARRAKIS_RHI_EXPORT ArrakisGPUStreamer
{
  public:
    ArrakisGPUStreamer() = default;
    virtual ~ArrakisGPUStreamer() = default;

    void UploadAsync(void* aSrcData, uint64_t aSize, uint32_t aAlignment);
    void UploadAsync(void* aSrcData, uint64_t aSize, uint32_t aAlignment,
                     const std::condition_variable& aCV);
    void UploadBlocking(void* aSrcData, uint64_t aSize, uint32_t aAlignment);

    void DownloadAsync(void* aDstData, uint64_t aSize, uint32_t aAlignment);
    void DownloadAsync(void* aDstData, uint64_t aSize, uint32_t aAlginment,
                       const std::condition_variable& aCV);
    void DownloadBlocking(void* aDstData, uint64_t aSize, uint32_t aAlignment);

  private:
    virtual void UploadAsyncAPI() = 0;
    virtual void UploadAsyncAPI() = 0;

    virtual void UploadBlockingAPI() = 0;

    std::queue<std::pair<void*, uint64_t>> mTasks;
};
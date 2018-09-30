#pragma once

#include <thread>

#include "Core/Public/Timer.h"
#include "RHI/Public/ArrakisCommandQueue.h"
#include "Renderer/Public/ArrakisFrameGraph.h"
#include "Renderer/Public/ArrakisMeshManager.h"
#include "Renderer/Public/ArrakisVolumeData.h"
#include "Renderer/Public/TmpSharedData.h"
#include "Renderer/export.h"

class ArrakisDynamicRHI;
class ArrakisRHIContext;

extern ARRAKIS_RENDERER_EXPORT void StartRenderJobs(ArrakisRHIContext* aContext);
extern ARRAKIS_RENDERER_EXPORT void QuitRenderJobs();

class ARRAKIS_RENDERER_EXPORT ArrakisRenderer
{
  public:
    ArrakisRenderer(ArrakisDynamicRHI* rhi, ArrakisRHIContext* rhiContext,
                    std::shared_ptr<TmpSharedData> aSharedData);
    ArrakisRenderer(const ArrakisRenderer&) = delete;
    ArrakisRenderer(ArrakisRenderer&&) = delete;
    ArrakisRenderer& operator=(const ArrakisRenderer&) = delete;
    ArrakisRenderer& operator=(ArrakisRenderer&&) = delete;
    ~ArrakisRenderer() = default;

    void StartJobs();
    void QuitJobs();

  private:
    void SetupUp();

  private:
    ArrakisDynamicRHI* mRhi;
    ArrakisRHIContext* mRhiContext;
    std::shared_ptr<TmpSharedData> mSharedData;

    ArrakisMeshManager mMeshManager;
    bool mQuit;  //TODO: volatile?
    std::thread mRenderThread;
    TimeStat mTimeStat;
    ArrakisFrameGraph mFrameGraph;
    ArrakisCommandQueue* mQueue;
    ArrakisVolumeData mVolumeData;
};
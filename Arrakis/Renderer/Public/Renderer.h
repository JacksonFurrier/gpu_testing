#pragma once

#include <thread>

#include "Core/Public/Timer.h"
#include "RHI/Public/CommandQueue.h"
#include "Renderer/Public/FrameGraph.h"
#include "Renderer/Public/MeshManager.h"
#include "Renderer/Public/VolumeData.h"
#include "Renderer/Public/TmpSharedData.h"
#include "Renderer/export.h"

class DynamicRHI;
class RHIContext;

extern ARRAKIS_RENDERER_EXPORT void StartRenderJobs(RHIContext* aContext);
extern ARRAKIS_RENDERER_EXPORT void QuitRenderJobs();

class ARRAKIS_RENDERER_EXPORT Renderer
{
  public:
    Renderer(DynamicRHI* rhi, RHIContext* rhiContext,
                    std::shared_ptr<TmpSharedData> aSharedData);
    Renderer(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer& operator=(Renderer&&) = delete;
    ~Renderer() = default;

    void StartJobs();
    void QuitJobs();

  private:
    void SetupUp();

  private:
    DynamicRHI* mRhi;
    RHIContext* mRhiContext;
    std::shared_ptr<TmpSharedData> mSharedData;

    MeshManager mMeshManager;
    bool mQuit;  //TODO: volatile?
    std::thread mRenderThread;
    TimeStat mTimeStat;
    FrameGraph mFrameGraph;
    CommandQueue* mQueue;
    VolumeData mVolumeData;
};
#pragma once

#include <memory>
#include <thread>

#include "Engine/Public/ArrakisShell.h"

#include "Renderer/Public/TmpSharedData.h"

class ArrakisDynamicRHI;
class ArrakisWindow;
class ArrakisRHIContext;
class ArrakisRenderer;

class ArrakisShellW32 : public ArrakisShell
{
  public:
    using tPtr = std::shared_ptr<ArrakisShellW32>;
    using tConstPtr = std::shared_ptr<const ArrakisShellW32>;

    ArrakisShellW32(const std::string aApplicationName);

    void Run() override;
    void Quit() override;

    std::unique_ptr<ArrakisDynamicRHI> mRhi;
    std::unique_ptr<ArrakisWindow> mWindow;
    std::unique_ptr<ArrakisRHIContext> mContext;
    std::unique_ptr<ArrakisRenderer> mRenderer;

    std::shared_ptr<TmpSharedData> mSharedData;

    ~ArrakisShellW32();

  private:
    void AddGameTime(float aTime);
    void InitRenderingEnvironment();
};
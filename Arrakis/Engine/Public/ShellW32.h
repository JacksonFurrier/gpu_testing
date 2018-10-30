#pragma once

#include <memory>
#include <thread>

#include "Engine/Public/Shell.h"

#include "Core/Public/UniquePtr.h"
#include "Renderer/Public/TmpSharedData.h"

class DynamicRHI;
class Window;
class RHIContext;
class Renderer;

class ShellW32 : public Shell
{
  public:
    using tPtr = std::shared_ptr<ShellW32>;
    using tConstPtr = std::shared_ptr<const ShellW32>;

    ShellW32(const std::string aApplicationName);

    void Run() override;
    void Quit() override;

    UniquePtr<DynamicRHI> mRhi;
    UniquePtr<Window> mWindow;
    UniquePtr<RHIContext> mContext;
    UniquePtr<Renderer> mRenderer;

    std::shared_ptr<TmpSharedData> mSharedData;

    ~ShellW32();

  private:
    void AddGameTime(float aTime);
    void InitRenderingEnvironment();
};
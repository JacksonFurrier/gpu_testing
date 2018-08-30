#pragma once

#include "Engine/Public/ArrakisShell.h"

#include <memory>
#include <thread>

class ArrakisWindow;
class ArrakisRHIContext;

class ArrakisShellW32 : public ArrakisShell
{
  public:
    using tPtr = std::shared_ptr<ArrakisShellW32>;
    using tConstPtr = std::shared_ptr<const ArrakisShellW32>;

    ArrakisShellW32(const std::string aApplicationName);

    void Run() override;
    void Quit() override;

    ArrakisWindow* mWindow;
    ArrakisRHIContext* mContext;

    ~ArrakisShellW32();

    std::function<void()> mQuitFunction;

  private:
    void AddGameTime(float aTime);
    void InitRenderingEnvironment();
};
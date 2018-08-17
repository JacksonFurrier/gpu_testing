#pragma once

#include "Engine/Public/ArrakisShell.h"

#include <memory>
#include <thread>

class ArrakisShellW32 : public ArrakisShell
{
  public:
    using tPtr = std::shared_ptr<ArrakisShellW32>;
    using tConstPtr = std::shared_ptr<const ArrakisShellW32>;

    ArrakisShellW32(const std::string aApplicationName);

    void Run() override;
    void Quit() override;

    ~ArrakisShellW32();

  private:
    void AddGameTime(float aTime);
    void InitRenderingEnvironment();
};
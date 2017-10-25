#pragma once

#include "ArrakisShell.h"
#include "ArrakisRenderInfo.h"
#include "ArrakisWindowHandlerW32.h"
#include "ArrakisRenderObjectVulkan.h"
#include "ArrakisComputeObjectVulkan.h"
#include "ArrakisImGui.h"
#include "ArrakisImGuiRendererVulkan.h"

#include <memory>
#include <thread>


class ArrakisShellW32 : public ArrakisShell
{
public:
    using tPtr = std::shared_ptr<ArrakisShellW32>;
    using tConstPtr = std::shared_ptr<const ArrakisShellW32>;

    using tInfoPtr = ArrakisRenderInfo::tPtr;
    using tConstInfoPtr = ArrakisRenderInfo::tConstPtr;

    using tW32HandlerPtr = ArrakisWindowHandlerW32::tPtr; //could have some naming issue
    using tConstW32HandlerPtr = ArrakisWindowHandlerW32::tConstPtr;

    using tRenderVulkanPtr = ArrakisRenderObjectVulkan::tPtr;
    using tConstRenderVulkan = ArrakisRenderObjectVulkan::tConstPtr;

    using tRenderContextPtr = ArrakisRenderContextVulkan::tPtr;
    using tConstRenderContextPtr = ArrakisRenderContextVulkan::tConstPtr;

	using tComputeVulkanPtr = ArrakisComputeObjectVulkan::tPtr;
	using tConstComputeVulkanPtr = ArrakisComputeObjectVulkan::tConstPtr;

	using tGUIPtr = ArrakisImGui::tPtr;
	using tConstGUIPtr = ArrakisImGui::tConstPtr;

	using tGUIRenderPtr = ArrakisImGuiRendererVulkan::tPtr;
	using tCosntGUIRenderPtr = ArrakisImGuiRendererVulkan::tConstPtr;

    ArrakisShellW32(const std::string aApplicationName);

    void Run() override;
    void Quit() override;

    ~ArrakisShellW32();

private:

    void AddGameTime(float aTime);
    void InitRenderingEnvironment();//for later naming 

    tRenderContextPtr mRenderContext;
    tInfoPtr mRenderInfo;
    tW32HandlerPtr mWindowHandlerW32;
    tRenderVulkanPtr mRenderVulkan;
	tComputeVulkanPtr mComputeVulkan;
	tGUIPtr mGUI;
	tGUIRenderPtr mGUIRenderer;
};
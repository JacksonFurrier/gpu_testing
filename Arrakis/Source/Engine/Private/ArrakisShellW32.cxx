#include "ArrakisShellW32.h"
#include "ArrakisInputHandler.h"
#include "ImGui/imgui.h"

ArrakisShellW32::ArrakisShellW32(const std::string aApplicationName)
    : mRenderContext(std::make_shared<ArrakisRenderContextVulkan>()),
      mRenderInfo(std::make_shared<ArrakisRenderInfo>(aApplicationName, mRenderContext)),
      mWindowHandlerW32(std::make_shared<ArrakisWindowHandlerW32>(aApplicationName, 1920, 1080, mRenderInfo)),
      mRenderVulkan(std::make_shared<ArrakisRenderObjectVulkan>(std::thread::hardware_concurrency(), mRenderInfo, 2, mRenderContext)),
	  mComputeVulkan(std::make_shared<ArrakisComputeObjectVulkan>(mRenderInfo, mRenderContext)),
	  mGUI(std::make_shared<ArrakisImGui>()),
	  mGUIRenderer(std::make_shared<ArrakisImGuiRendererVulkan>(mRenderContext))
{
    InitRenderingEnvironment();
}

void ArrakisShellW32::AddGameTime(float aTime)
{
    mRenderVulkan->Simulate();
}

void ArrakisShellW32::InitRenderingEnvironment()
{    
    mWindowHandlerW32->InitWindow();
    mWindowHandlerW32->InitSwapchainExtension();

    
    mRenderInfo->InitDevice();
    mRenderInfo->InitSwapchain();
    mRenderInfo->InitBackBuffer();
    mRenderInfo->ResizeSwapchain();

    mRenderInfo->InitRenderPass();

    mRenderInfo->InitDescriptorSetLayout();
    mRenderInfo->InitPipelineLayout();

    mRenderVulkan->AllocateMemory(); //questionable
    mRenderVulkan->InitPipeline();

	//mComputeVulkan->Init();

	//wire in window handler
	mGUIRenderer->Init();
	mWindowHandlerW32->ConfigureRenderConnection(mGUI->mRenderConnection);//ugly change it later

	mGUI->Initialize();
    //mGUI->AddCompute(mComputeVulkan);
}

void ArrakisShellW32::Run()
{
    ArrakisTimeManager vTimeManager("time_statistics.csv", true, mRenderContext->mDevice); //for saving time
	const bool vIsGuiEnabled = true; // hey watch me!

	//mComputeVulkan->Dispatch();
	//mComputeVulkan->DownloadData(); //for testing purposes
    
    mRenderVulkan->CreateFrameData();    
    mRenderVulkan->StartThreads();
    
    while (true) {
        bool vQuit = false;
        
        MSG vMsg;
        while (PeekMessage(&vMsg, nullptr, 0, 0, PM_REMOVE)) {
            if (vMsg.message == WM_QUIT) {
                vQuit = true;
                break;
            }

            TranslateMessage(&vMsg);
            DispatchMessage(&vMsg);
        }

        if (vQuit) {
            break;
        }            
		
        mRenderVulkan->AcquireBackBuffer(); //should fasten up this part a little bit
		mRenderVulkan->Render();

		if (vIsGuiEnabled) {
			mGUI->NewFrame(); // render the GUI last						
			ImGui::Render(); // render the GUI last
		}

		mRenderInfo->Present();                  
    }
    //every cleanup is handle by the smart-ptr
}

void ArrakisShellW32::Quit()
{
    //do smt in the end
}

ArrakisShellW32::~ArrakisShellW32()
{
    //do smt in the end
}

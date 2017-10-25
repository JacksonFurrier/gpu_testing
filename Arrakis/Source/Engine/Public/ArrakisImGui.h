#pragma once

#include "ArrakisGUI.h"
#include "ArrakisRenderConnection.h"

#include <memory>

struct ImGuiIO;
class ArrakisDataStreamManager;
class ArrakisComputeObjectVulkan;


class ArrakisImGui : public ArrakisGUI
{
public:

	using tPtr = std::shared_ptr<ArrakisImGui>;
	using tConstPtr = std::shared_ptr<const ArrakisImGui>;

	using tUPtr = std::unique_ptr<ArrakisImGui>;
	using tUConstPtr = std::unique_ptr<const ArrakisImGui>;

    using tCompPtr = std::shared_ptr<ArrakisComputeObjectVulkan>;
    using tConstCompPtr = std::shared_ptr<const ArrakisComputeObjectVulkan>;

	ArrakisImGui();

	void Initialize();

    void AddCompute(tCompPtr aComputePtr);
	
	void NewFrame() override;
	void ShowMenuFile();
	void SetupGui(const ImGuiIO& aIO);

	~ArrakisImGui();

	ArrakisRenderConnection mRenderConnection; //cheat
private:
	void FileDialog();

	bool Initialize(void* aWindowHandle, void* aInstance) override;

	void AllowPopUpWindow(const std::string& aFileName);
	void ShowNumberTheory();
	void RequestUpload();
    
	bool mShowNumberTheoryMenu = false;

	float mWidth = 0;
	float mHeight = 0;

	void* mWindowHandle;
	void* mWindowInstance;

	std::unique_ptr<ArrakisDataStreamManager> mStreamManager;
    std::shared_ptr<ArrakisComputeObjectVulkan> mCompute;
	std::string mFileName; //just for now
	
};

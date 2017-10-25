#include <iostream>

#include "ArrakisImGUI.h"
#include "ArrakisFactory.h"

#include "ImGui/imgui.h"
#include "tinyfiledialogs/tinyfiledialogs.h"

#ifdef _WIN32
	#include <windows.h>
#endif

#include "ArrakisFileTypes.h"
#include "ArrakisDataStreamManager.h"
#include "ArrakisComputeObjectVulkan.h"

ArrakisImGui::ArrakisImGui() : mWindowHandle(nullptr),
							   mWindowInstance(nullptr),
							   mRenderConnection(),
							   mStreamManager(std::make_unique<ArrakisDataStreamManager>())
{
	/* hopefully we did the good thing */
}



bool ArrakisImGui::Initialize(void* aWindowHandle, void* aInstance)
{
	ImGuiIO& vIO = ImGui::GetIO();
	vIO.ImeWindowHandle = aWindowHandle;

	// Internal values
	mWindowHandle = aWindowHandle;
	mWindowInstance = aInstance;

#ifdef _WIN32		
	// Keymap
	vIO.KeyMap[ImGuiKey_Tab] = VK_TAB;
	vIO.KeyMap[ImGuiKey_LeftArrow] = VK_LEFT;
	vIO.KeyMap[ImGuiKey_RightArrow] = VK_RIGHT;
	vIO.KeyMap[ImGuiKey_UpArrow] = VK_UP;
	vIO.KeyMap[ImGuiKey_DownArrow] = VK_DOWN;
	vIO.KeyMap[ImGuiKey_PageUp] = VK_PRIOR;
	vIO.KeyMap[ImGuiKey_PageDown] = VK_NEXT;
	vIO.KeyMap[ImGuiKey_Home] = VK_HOME;
	vIO.KeyMap[ImGuiKey_End] = VK_END;
	vIO.KeyMap[ImGuiKey_Delete] = VK_DELETE;
	vIO.KeyMap[ImGuiKey_Backspace] = VK_BACK;
	vIO.KeyMap[ImGuiKey_Enter] = VK_RETURN;
	vIO.KeyMap[ImGuiKey_Escape] = VK_ESCAPE;
#endif

	vIO.KeyMap[ImGuiKey_A] = 'A';
	vIO.KeyMap[ImGuiKey_C] = 'C';
	vIO.KeyMap[ImGuiKey_V] = 'V';
	vIO.KeyMap[ImGuiKey_X] = 'X';
	vIO.KeyMap[ImGuiKey_Y] = 'Y';
	vIO.KeyMap[ImGuiKey_Z] = 'Z';

	return true;
}

void ArrakisImGui::Initialize()
{
	Initialize(mRenderConnection.mWindow, mRenderConnection.mConnection);

	ImGuiIO& vIO = ImGui::GetIO();
#ifdef _WIN32
	HWND vHandle = static_cast<HWND>(mWindowHandle);
	RECT vCoordinates;

	if (GetClientRect(vHandle, &vCoordinates) == 0)
	{
		return; //check me!
	}

	mWidth = static_cast<float>(vCoordinates.right - vCoordinates.left);
	mWidth = static_cast<float>(vCoordinates.bottom - vCoordinates.top);

	vIO.KeyCtrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
	vIO.KeyShift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
	vIO.KeyAlt = (GetKeyState(VK_MENU) & 0x8000) != 0;

	SetCursor(vIO.MouseDrawCursor ? nullptr : LoadCursor(nullptr, IDC_ARROW));
#endif 
}

void ArrakisImGui::AddCompute(tCompPtr aComputePtr)
{
    mCompute = aComputePtr;
}

void ArrakisImGui::NewFrame()
{
	ImGuiIO& vIO = ImGui::GetIO();
	ImGui::NewFrame();//might move it from here

	SetupGui(vIO);
}

void ArrakisImGui::ShowMenuFile()
{
	ImGui::MenuItem("(Arrakis debug menu)", nullptr, false, false);

	if(ImGui::MenuItem("Open", "Ctrl+O"))
	{
		FileDialog();		
	}

	if(ImGui::BeginMenu("Open Recent"))
	{
		ImGui::MenuItem("Take_Over_The_World.c");
		ImGui::MenuItem("BeastMode_Recepy.inl");
		ImGui::MenuItem("Hoodness.h");
		if (ImGui::BeginMenu("More.."))
		{
			ImGui::MenuItem("IndyStar");
			ImGui::MenuItem("StampedeBlue");
			if (ImGui::BeginMenu("Recurse.."))
			{
				ShowMenuFile();
				ImGui::EndMenu();
			}
			ImGui::EndMenu();
		}
		ImGui::EndMenu();
	}
	if (ImGui::MenuItem("Save", "Ctrl+S")) {}
	if (ImGui::MenuItem("Save As..")) {}
	ImGui::Separator();
	if (ImGui::BeginMenu("Options"))
	{
		static bool enabled = true;
		ImGui::MenuItem("Enabled", "", &enabled);
		ImGui::BeginChild("child", ImVec2(0, 60), true);
		for (int i = 0; i < 10; i++)
			ImGui::Text("Scrolling Text %d", i);
		ImGui::EndChild();
		static float f = 0.5f;
		static int n = 0;
		ImGui::SliderFloat("Value", &f, 0.0f, 1.0f);
		ImGui::InputFloat("Input", &f, 0.1f);
		ImGui::Combo("Combo", &n, "Yes\0No\0Maybe\0\0");
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Colors"))
	{
		for (int i = 0; i < ImGuiCol_COUNT; i++)
			ImGui::MenuItem(ImGui::GetStyleColName(static_cast<ImGuiCol>(i)));
		ImGui::EndMenu();
	}
	if (ImGui::BeginMenu("Disabled", false)) // Disabled
	{
		IM_ASSERT(0);
	}
	if (ImGui::MenuItem("Checked", nullptr, true)) {}
	if (ImGui::MenuItem("Quit", "Alt+F4")) {}
}

void ArrakisImGui::SetupGui(const ImGuiIO& aIO)
{	
	ImGui::BeginPopup("Something");
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("File"))
		{
			ShowMenuFile();
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Tools"))
		{
			if (ImGui::MenuItem("Analyse")) {}
			if (ImGui::MenuItem("Showcase")) {}
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Edit"))
		{
			if (ImGui::MenuItem("Undo", "CTRL+Z")) {}
			if (ImGui::MenuItem("Redo", "CTRL+Y", false, false)) {}  // Disabled item
			ImGui::Separator();
			if (ImGui::MenuItem("Cut", "CTRL+X")) {}
			if (ImGui::MenuItem("Copy", "CTRL+C")) {}
			if (ImGui::MenuItem("Paste", "CTRL+V")) {}
			ImGui::EndMenu();
		}
		ImGui::EndMainMenuBar();
	}

	if (mShowNumberTheoryMenu)
	{
		ShowNumberTheory();
	}
}

void ArrakisImGui::FileDialog()
{	
	char const* vFileName;

	char const * vFilterPatterns[6] = { "*.txt", "*.text", "*.cnt", "*.DICOM", "*.png", "*.gif" }; //update it later

#ifdef _MSC_VER
	#pragma warning(disable:4996) 
#endif
		
	vFileName = tinyfd_openFileDialog(
		"Open file",
		"",
		6,
		vFilterPatterns,
		NULL,
		0);

	if (!vFileName)// Handle me somehow
	{
		return;
	}

	AllowPopUpWindow(vFileName);	
	ArrakisFactory::BakeEntities(vFileName);
}

//ArrakisAsyncUploadVulkan* vUpload = new ArrakisAsyncUploadVulkan();
//void* vSmt = nullptr;
//mDelegate.Bind<ArrakisAsyncUploadVulkan, &ArrakisAsyncUploadVulkan::UploadToGPUMapped>(vUpload);
/*ArrakisStreamDelegate vDelegate;
vDelegate.Bind<ArrakisComputeObjectVulkan, &ArrakisComputeObjectVulkan::UploadData<float>>(vObject);*/

/*ArrakisStreamDelegateTwoParams vDelegateTwoParams;
vDelegateTwoParams.Bind<ArrakisComputeObjectVulkan, &ArrakisComputeObjectVulkan::UploadData>(vObject);*/
//mStreamManager->RequestAsyncLoad(vDelegateTwoParams);

void ArrakisImGui::AllowPopUpWindow(const std::string& aFileName)
{
	mFileName = aFileName;
	const char const* vFilterPatterns[6] = { "txt", "text", "cnt", "DICOM", "png", "gif" };

	std::string vType;
	for (const std::string& vFileType : vFilterPatterns)
	{
		if (!vFileType.compare(aFileName.substr(aFileName.size() - vFileType.size(), vFileType.size())))
		{
			vType = vFileType;
		}
	}

	ArrakisFileTypes vEType = ArrakisFileTypeMap::MapStringToArrakisType(vType);

	switch (vEType)
	{
	case ArrakisFileTypes::TXT:
		mShowNumberTheoryMenu ^= 1;
		break;

	case ArrakisFileTypes::TEXT:
		break;

	case ArrakisFileTypes::DICOM:
		break;

	case ArrakisFileTypes::CNT:
		break;

	case ArrakisFileTypes::GIF:
		break;

	case ArrakisFileTypes::PNG:
		break;
	}
}

void ArrakisImGui::ShowNumberTheory()
{
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_FirstUseEver);
	ImGui::Begin("Number Theory Applications", &mShowNumberTheoryMenu);
		ImGui::Text("Generalized Number Theory Applications");		
		if( ImGui::Button("Upload data") )
		{                        
			RequestUpload();
		}
		ImGui::Button("Compute");
		ImGui::Button("Render");
		ImGui::Button("Recompile shaders");
	ImGui::End();
}

void ArrakisImGui::RequestUpload()
{       
    ArrakisStreamDelegate vDelegate;
    vDelegate.Bind<ArrakisComputeObjectVulkan, &ArrakisComputeObjectVulkan::UploadDataQueued>(mCompute.get());
    mStreamManager->RequestAsyncLoad(std::move(vDelegate));
}

ArrakisImGui::~ArrakisImGui()
{
	
}


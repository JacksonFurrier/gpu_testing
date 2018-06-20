#include "ArrakisWindowHandlerW32.h"
#include "ImGui/imgui.h"

#include <cassert>


ArrakisWindowHandlerW32::ArrakisWindowHandlerW32(const std::string& aWindowName, int aWidth, int aHeight, tInfoPtr aInfoPtr)
    : ArrakisWindowHandler(aWindowName, aWidth, aHeight), mRenderInfoPtr(aInfoPtr), mRenderConnection()
{
}

void ArrakisWindowHandlerW32::InitWindow()
{
    WNDCLASSEX vWindowClass = {};

    assert(mHeight > 0);
    assert(mWidth > 0);

    vWindowClass.cbSize = sizeof(WNDCLASSEX);
    vWindowClass.style = CS_HREDRAW | CS_VREDRAW;
    vWindowClass.lpfnWndProc = WndProc;
    vWindowClass.cbClsExtra = 0;
    vWindowClass.cbWndExtra = 0;
    vWindowClass.hInstance = mRenderConnection.mConnection;
    vWindowClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    vWindowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    vWindowClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    vWindowClass.lpszMenuName = NULL;

	//std::wstring vTempWideString = std::wstring(mWindowName.begin(), mWindowName.end());//not really satisfied
	LPCSTR vLongPtrWideString = mWindowName.c_str(); //vTempWideString.c_str();

	vWindowClass.lpszClassName = vLongPtrWideString;
    vWindowClass.hIconSm = LoadIcon(NULL, IDI_WINLOGO);
    
    if (!RegisterClassEx(&vWindowClass)) {
        printf("Unexpected error trying to start the application!\n");
        fflush(stdout);
        exit(1);
    }
    
    RECT vWindowRectangle = { 0, 0, mWidth, mHeight };
    AdjustWindowRect(&vWindowRectangle, WS_OVERLAPPEDWINDOW, FALSE);

    //vTempWideString = std::wstring(mWindowName.begin(), mWindowName.end());//ugly
	LPCSTR vLongPtrWideStr = mWindowName.c_str();//vTempWideString.c_str();

    mRenderConnection.mWindow = CreateWindowEx(0,
        vLongPtrWideStr,           
        vLongPtrWideStr,           
        WS_OVERLAPPEDWINDOW | 
        WS_VISIBLE | WS_SYSMENU,
        0, 0,           
		vWindowRectangle.right - vWindowRectangle.left,
		vWindowRectangle.bottom - vWindowRectangle.top,
        nullptr,               
        nullptr,
        mRenderConnection.mConnection,
        nullptr);

    if (!(mRenderConnection.mWindow)) {
        printf("Cannot create a window in which to draw!\n");
        fflush(stdout);
        exit(1);
    }

    SetWindowLongPtr(mRenderConnection.mWindow, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));//hope it works    
}

void ArrakisWindowHandlerW32::ConfigureRenderConnection(ArrakisRenderConnection& aRenderConnection) const
{
	aRenderConnection = mRenderConnection;
}

void ArrakisWindowHandlerW32::Quit() const
{    
    PostQuitMessage(0);
}

LRESULT ArrakisWindowHandlerW32::HandleMessage(UINT aMsg, WPARAM aWParam, LPARAM aLParam)
{
    switch (aMsg) {
    case WM_SIZE:
    {
        UINT vWidth = LOWORD(aLParam);
        UINT vHeight = HIWORD(aLParam);
        //ResizeWindow(vWidth, vHeight);//expose function in ArrakisWindowHandlerW32 and sync it with ArrakisRenderInfo
    }
    break;

    case WM_KEYDOWN:
    {
        ArrakisInput::Key vKey;

        switch (aWParam) {
        case VK_ESCAPE:
            vKey = ArrakisInput::KEY_ESC;
            break;
        case VK_UP:
            vKey = ArrakisInput::KEY_UP;
            break;
        case VK_DOWN:
            vKey = ArrakisInput::KEY_DOWN;
            break;
        case VK_LEFT:
            vKey = ArrakisInput::KEY_LEFT;
            break;
        case VK_RIGHT:
            vKey = ArrakisInput::KEY_RIGHT;
            break;
        case VK_SPACE:
            vKey = ArrakisInput::KEY_SPACE;
            break;        
        case 'P':
            vKey = ArrakisInput::KEY_P;
            break;
        case 'L':
            vKey = ArrakisInput::KEY_L;
            break;
        case 'D':
            vKey = ArrakisInput::KEY_D;
            break;
        case VK_ADD:
            vKey = ArrakisInput::KEY_PLUS;
            break;
        case VK_SUBTRACT:
            vKey = ArrakisInput::KEY_MINUS;
            break;
        default:
            vKey = ArrakisInput::KEY_UNKNOWN;
            break;
        }

        mRenderInfoPtr->HandleKey(vKey);
    }

    case WM_RBUTTONDOWN:
    case WM_LBUTTONDOWN:
	{
		float vMousePosX = static_cast<float>(LOWORD(aLParam));
		float vMousePosY = static_cast<float>(HIWORD(aLParam));

		ImGuiIO& vIO = ImGui::GetIO();

		if (vIO.WantCaptureMouse)
		{			
			vIO.MousePos = ImVec2(vMousePosX, vMousePosY);
			vIO.MouseDown[0] = true;
			break;
		}
	}

	case WM_LBUTTONUP:
	{
		ImGuiIO& vIO = ImGui::GetIO();
		vIO.MouseDown[0] = false;
		break;
	}

    case WM_MBUTTONDOWN:
    {		
		ImGuiIO& vIO = ImGui::GetIO();
		if(vIO.WantCaptureMouse)
		{
			break;
		}

        float vMousePosX = static_cast<float>(LOWORD(aLParam));
        float vMousePosY = static_cast<float>(HIWORD(aLParam));
        mRenderInfoPtr->SetMousePos(vMousePosX, vMousePosY);
        break;
    }
    case WM_MOUSEMOVE:
	{
		float vMousePosX = static_cast<float>(LOWORD(aLParam));
		float vMousePosY = static_cast<float>(HIWORD(aLParam));

		ImGuiIO& vIO = ImGui::GetIO();
		vIO.MousePos = ImVec2(vMousePosX, vMousePosY);

        if (aWParam & MK_LBUTTON)
        {
			ImGuiIO& vIO = ImGui::GetIO();
			if (vIO.WantCaptureMouse)
			{
				break;
			}

            ArrakisInput::Mouse vMouse;
            vMouse = ArrakisInput::Mouse::MOUSE_MOVE;
            int32_t vPosX = LOWORD(aLParam);
            int32_t vPosY = HIWORD(aLParam);
            mRenderInfoPtr->HandleMouse(vMouse, vPosX, vPosY);
        }
        break;
    }
    case WM_MOUSEWHEEL:
    {
        ArrakisInput::Mouse vMouse;
        vMouse = ArrakisInput::Mouse::MOUSE_WHEEL;
        short vWheelDelta = GET_WHEEL_DELTA_WPARAM(aWParam);
        mRenderInfoPtr->HandleMouse(vMouse, vWheelDelta);
        break;
    }    
    case WM_CLOSE:
        mRenderInfoPtr->HandleKey(ArrakisInput::KEY_SHUTDOWN);
        break;
    case WM_DESTROY:
        Quit();
        break;
    default:
        return DefWindowProc(mRenderConnection.mWindow, aMsg, aWParam, aLParam); // TODO
        break;
    }

    return 0;
}

void ArrakisWindowHandlerW32::ResizeWindow(const uint32_t aWidth, const uint32_t aHeight) const
{
    mRenderInfoPtr->ResizeSwapchain(aWidth, aHeight);
}

void ArrakisWindowHandlerW32::InitSwapchainExtension()
{
    mRenderInfoPtr->InitSwapchainExtension(mRenderConnection);
}

void ArrakisWindowHandlerW32::DestroyWindowW32()
{    
}

ArrakisWindowHandlerW32::~ArrakisWindowHandlerW32()
{   
    DestroyWindow(mRenderConnection.mWindow);
}


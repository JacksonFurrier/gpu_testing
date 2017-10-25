#pragma once//not working on mac

#include "ArrakisWindowHandler.h"
#include "ArrakisRenderConnection.h"
#include "ArrakisRenderInfo.h"


#ifdef _WIN32
#pragma comment(linker, "/subsystem:console")
#define WIN32_LEAN_AND_MEAN
#define VK_USE_PLATFORM_WIN32_KHR
#define NOMINMAX /* Don't let Windows define min() or max() */
#define APP_NAME_STR_LEN 80
#else // _WIN32
	#define VK_USE_PLATFORM_XCB_KHR
	#include <unistd.h>
#endif // _WIN32

#include <cstdio>

class ArrakisWindowHandlerW32 : public ArrakisWindowHandler{
public:
    typedef std::shared_ptr<ArrakisWindowHandlerW32> tPtr;
    typedef std::shared_ptr<const ArrakisWindowHandlerW32> tConstPtr;

    typedef ArrakisRenderInfo::tPtr tInfoPtr;
    typedef ArrakisRenderInfo::tConstPtr tConstInfoPtr;
    
	ArrakisWindowHandlerW32(const std::string& aWindowName, int aWidth, int aHeight, tInfoPtr aInfoPtr);

	void InitWindow() override;
    void Quit() const override;

	void ConfigureRenderConnection(ArrakisRenderConnection& aRenderConnection) const;
    
    void InitSwapchainExtension();
    void DestroyWindowW32();

    ~ArrakisWindowHandlerW32();
    
private:
    static LRESULT CALLBACK WndProc(HWND aHwnd, UINT aMsg, WPARAM aWParam, LPARAM aLParam) {
        ArrakisWindowHandlerW32* vWindowHandler = reinterpret_cast<class ArrakisWindowHandlerW32*>(GetWindowLongPtr(aHwnd, GWLP_USERDATA));
        
        if (!vWindowHandler) {
            return DefWindowProc(aHwnd, aMsg, aWParam, aLParam);
        }
        return vWindowHandler->HandleMessage(aMsg, aWParam, aLParam);
        
    }

    LRESULT HandleMessage(UINT aMsg, WPARAM aWParam, LPARAM aLParam);

    void ResizeWindow(const uint32_t aWidth, const uint32_t aHeight) const; //actually it is a swapchain

    ArrakisRenderConnection mRenderConnection;
    tInfoPtr mRenderInfoPtr;    
};
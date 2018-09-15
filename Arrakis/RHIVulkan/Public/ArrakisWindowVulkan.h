#include "RHI/Public/ArrakisWindow.h"

#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

struct SDL_Window;

class ArrakisWindowVulkan final : public ArrakisWindow
{
  public:
    ArrakisWindowVulkan(const char* aName, uint32_t aWidth, uint32_t aHeight);

    ~ArrakisWindowVulkan();

    const char* const* GetRequiredExtensions() const override;
    uint32_t GetRequiredExtensionCount() const override;
    void CreateSurface(VkInstance aInstance);
    bool HandleEvents() override;

    VkSurfaceKHR& GetSurface() { return mSurface; }
    const VkSurfaceKHR& GetSurface() const { return mSurface; }

  protected:
    void InitWindow(const char* aName, uint32_t aWidth, uint32_t aHeight) override;

  private:
    SDL_Window* mWindowHandle;
    VkSurfaceKHR mSurface = VK_NULL_HANDLE;

    VkInstance mInstance;

    std::vector<const char*> mExtensions;
};

#include "RHI/Public/ArrakisTexture.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

class ArrakisTextureVulkan final : public ArrakisTexture
{
  public:
    ArrakisTextureVulkan(ArrakisDeviceVulkan* aDevice);
    ~ArrakisTextureVulkan();

    VkImageLayout GetLayout();

  private:
    friend class ArrakisCommandBufferVulkan;
    VkImage mTexture;
    ArrakisDeviceVulkan* mDevice;
};
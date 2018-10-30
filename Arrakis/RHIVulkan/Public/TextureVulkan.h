#include "RHI/Public/Texture.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class TextureVulkan final : public Texture
{
  public:
    TextureVulkan(DeviceVulkan* aDevice);
    ~TextureVulkan();

    VkImageLayout GetLayout();

  private:
    friend class CommandBufferVulkan;
    VkImage mTexture;
    DeviceVulkan* mDevice;
};
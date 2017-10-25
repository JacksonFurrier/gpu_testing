#pragma once

#include <vector>
#include <vulkan/vulkan.h>

class ArrakisRenderImagesVulkan{
public:
    ArrakisRenderImagesVulkan()
      : mImages(), mImageViews()
    {        
    }
    
    std::vector<VkImage> mImages;
    std::vector<VkImageView> mImageViews;
};
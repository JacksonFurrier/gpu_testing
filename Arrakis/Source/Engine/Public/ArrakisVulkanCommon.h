#pragma once

#include <vector>
#include <vulkan/vulkan.h>

namespace Vulkan
{
  
    inline VkBool32 GetMemoryType(uint32_t aTypeBits, VkFlags aProps, uint32_t* aTypeIndex, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
    {
        for (uint8_t i = 0; i < 32; i++)
        {
            if ((aTypeBits & 1) == 1)
            {
                if ((aMemoryFlags[i] & aProps) == aProps)
                {
                    *aTypeIndex = i;
                    return true;
                }
            }

            aTypeBits >>= 1;
        }

        return false;
    }


};
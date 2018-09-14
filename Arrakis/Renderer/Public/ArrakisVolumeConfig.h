#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <memory>
#include <cassert>

class ArrakisVolueConfig {
public:
    struct VolumeData {
        std::string filename;
        uint32_t width;
        uint32_t height;
        uint32_t depth;
        uint32_t bits;
    };
    ArrakisVolueConfig(const std::string &aFilename);

    VolumeData& operator[](const std::string &aKey);
    const VolumeData& operator[](const std::string &aKey) const;

private:
    std::map<std::string, VolumeData> mVolumes;
};

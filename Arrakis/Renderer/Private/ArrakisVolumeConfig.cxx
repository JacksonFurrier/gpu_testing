#include "Renderer/Public/ArrakisVolumeConfig.h"

ArrakisVolueConfig::ArrakisVolueConfig(const std::string& aFilename) {
    uint32_t aCount = 0;
    std::ifstream in(aFilename.c_str());
    assert(in.is_open());
    in >> aCount;
    std::string s;
    for (uint32_t i = 0; i < aCount; ++i) {
        VolumeData data;
        getline(in, s);  //end of previous line
        getline(in, s);  //name
        getline(in, data.filename);
        in >> data.width >> data.height >> data.depth >> data.bits;
        mVolumes[s] = data;
    }
}

ArrakisVolueConfig::VolumeData& ArrakisVolueConfig::operator[](const std::string& aKey) {
    return mVolumes.find(aKey)->second;
}

const ArrakisVolueConfig::VolumeData& ArrakisVolueConfig::operator[](
  const std::string& aKey) const {
    return mVolumes.find(aKey)->second;
}
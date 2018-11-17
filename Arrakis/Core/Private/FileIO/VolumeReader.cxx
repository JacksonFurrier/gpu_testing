#include "Core/Public/FileIO/VolumeReader.h"

#include <fstream>
#include <regex>

#include "Core/Public/FileIO/OmeTiffReader.h"

std::string VolumeReader::sError = "";

VolumeReader::Ptr VolumeReader::createReader(const std::string& aFilename) {
    std::regex vTifRegex(".*.tif(f)?");  // ...
    std::ifstream vInput(aFilename.c_str(), std::fstream::binary);
    if (!vInput.is_open()) {
        sError = "Unable to open file";
        return nullptr;
    }
    if (std::regex_match(aFilename, vTifRegex)) {
        //ome Tif
        return makeUnique<OmeTiffReader>(std::move(vInput));
    }
    else {
        sError = "Unknown file format";
        return nullptr;
    }
}

bool VolumeReader::fail() noexcept {
    return sError != "";
}

std::string VolumeReader::error() noexcept {
    return sError;
}

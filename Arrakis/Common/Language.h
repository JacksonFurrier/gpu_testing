#pragma once

#define ARRAKIS_NOT_COPYABLE(classname)   \
    classname(const classname&) = delete; \
    classname& operator=(const classname&) = delete
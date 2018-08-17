
add_library(ArrakisConfig INTERFACE)

add_library(ThirPartyConfig INTERFACE)

set(COMMON_FALGS 
    "/std:c++17"
    )

target_compile_options(ArrakisConfig INTERFACE
    ${COMMON_FALGS}
    "-w"
    )

target_compile_options(ThirPartyConfig INTERFACE
    ${COMMON_FALGS}
    )

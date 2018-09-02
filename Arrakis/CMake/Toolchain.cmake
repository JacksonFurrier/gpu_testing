set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_DEBUG_POSTFIX "d")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")

# TODO
# Linker can work after this issue or with patch mentined in it:
# https://gitlab.kitware.com/cmake/cmake/issues/18315
# set(CMAKE_LINKER "C:/Program Files/LLVM/bin/lld-link.exe")

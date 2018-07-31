
add_executable(amltest Unit/amltest.cxx Timer/Timer.cxx)
include_directories(Timer)
target_compile_options(amltest PRIVATE /GX)
add_test(NAME "amltest" COMMAND amltest)
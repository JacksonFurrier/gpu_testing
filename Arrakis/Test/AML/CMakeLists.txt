add_executable(amltest)

target_sources(amltest PRIVATE Unit/amltest.cxx Timer/Timer.cxx)
target_include_directories(amltest PRIVATE Timer)

target_compile_options(amltest PRIVATE /GX)

add_test(NAME "amltest" COMMAND amltest)
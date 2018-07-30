
add_executable(amltest Unit/amltest.cxx)
target_compile_options(amltest PRIVATE /GX)
add_test(NAME "amltest" COMMAND amltest)
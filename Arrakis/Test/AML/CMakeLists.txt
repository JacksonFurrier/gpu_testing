add_executable(amltest)

target_sources(amltest PRIVATE Unit/amltest.cxx)
target_link_libraries(amltest PRIVATE ArrakisCore)

target_compile_options(amltest PRIVATE /GX)

add_test(NAME "amltest" COMMAND amltest)
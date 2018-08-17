add_executable(TestAML
    AMLTest.cxx
    Timer.cxx
    Timer.h  
    )

target_link_libraries(TestAML PUBLIC
    ArrakisConfig
    ArrakisCore
    ThirdParty_glm
    ThirdParty_catch2)

target_compile_options(TestAML PRIVATE /GX)

add_test(NAME "TestAML" COMMAND TestAML)
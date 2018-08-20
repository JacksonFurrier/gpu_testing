add_executable(TestAML
    AMLTest.cxx
    Timer.cxx
    Timer.h  
    )

target_link_libraries(TestAML PUBLIC
    ArrakisConfig
    ArrakisCore
    ThirdParty-glm
    ThirdParty-catch2)

target_compile_options(TestAML PRIVATE /GX)

arrakis_add_test_and_run_if_enabled(TestAML)

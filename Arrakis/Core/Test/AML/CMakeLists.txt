add_executable(TestAML
    AMLTest.cxx
    )

target_link_libraries(TestAML PUBLIC
    ArrakisConfig
    ArrakisCore
    ThirdParty-glm
    ThirdParty-catch2)

arrakis_add_test_and_run_if_enabled(TestAML)

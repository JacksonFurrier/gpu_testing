add_executable(CoreTest
    CoreTestMain.cxx
    AMLTest.cxx
    SmartPointerTest.cxx
    )

target_link_libraries(CoreTest PUBLIC
    ArrakisCore
    ThirdParty-glm
    ThirdParty-catch2
    )

arrakis_add_test_and_run_if_enabled(CoreTest)
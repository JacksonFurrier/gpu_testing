add_executable(Core.Test
    CoreTestMain.cxx
    AMLTest.cxx
    ErrorTest.cxx
    ResultTest.cxx
    ResultMacroTest.cxx
    SmartPointerTest.cxx
    )

target_link_libraries(Core.Test PUBLIC
    Core
    ThirdParty.Catch2
    ThirdParty.glm
    )

arrakis_add_test_and_run_if_enabled(Core.Test)
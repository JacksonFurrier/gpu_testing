add_library(ArrakisCore 
    Private/Scene/ArrakisMesh.cxx
    Private/Timer.cxx
    Private/Windows/LibraryUtilitiesWindows.cxx    
    Public/AML/aml.hpp
    Public/AML/mat/mat.hpp
    Public/AML/mat/mat.inl
    Public/AML/mat/mat4x4.hpp
    Public/AML/mat/mat4x4.inl
    Public/AML/setup.hpp
    Public/AML/simd.h
    Public/AML/vec/vec.hpp
    Public/AML/vec/vec.inl
    Public/AML/vec/vec3.hpp
    Public/AML/vec/vec3.inl
    Public/AML/vec/vec4.hpp
    Public/AML/vec/vec4.inl
    Public/Classes/ArrakisDelegate.h
    Public/Classes/ArrakisDelegate.inl
    Public/Classes/ArrakisDelegateMacros.h
    Public/Classes/ArrakisEvent.h
    Public/Timer.h
    Public/Scene/ArrakisMesh.h
    Public/Windows/LibraryUtilitiesWindows.h
    Public/Windows/PlatformUtilitiesWindows.h    
	)

target_link_libraries(ArrakisCore PUBLIC ArrakisConfig)

arrakis_generate_and_apply_export_header(ArrakisCore)

add_subdirectory(Test)
add_library(ArrakisCore STATIC 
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
    Public/Timer.h
    Public/Scene/ArrakisMesh.h
    Public/Windows/LibraryUtilitiesWindows.h
	)

target_link_libraries(ArrakisCore PUBLIC ArrakisConfig)

add_subdirectory(Test)
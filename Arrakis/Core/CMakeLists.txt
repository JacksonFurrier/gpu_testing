add_library(Core 
    Private/FileIO/Compressions/OmeCompression.cxx
    Private/FileIO/Compressions/OmeCompressionNone.cxx
    Private/FileIO/OmeTiffReader.cxx
    Private/FileIO/VolumeReader.cxx
    Private/Scene/Mesh.cxx
    Private/Timer.cxx
    Private/FileIO/OmeBitStream.cxx
    Private/FileIO/OmeByteVector.cxx
    Private/FileIO/OmeTiffFormat.cxx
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
    Public/Classes/Delegate.h
    Public/Classes/Delegate.inl
    Public/Classes/DelegateMacros.h
    Public/Classes/Event.h
    Public/FileIO/OmeTiffReader.h
    Public/FileIO/VolumeReader.h
    Public/Timer.h
    Public/Scene/Mesh.h
    Public/LibraryUtil.h
    Public/PlatformUtil.h
    Public/FileIO/Compressions/OmeCompression.h
    Public/FileIO/Compressions/OmeCompressionNone.h
    Public/FileIO/OmeBitStream.h
    Public/FileIO/OmeBitStreamConnecter.h
    Public/FileIO/OmeByteVector.h
    Public/FileIO/OmeComponentStream.h
    Public/FileIO/OmeTiffFormat.h
	)

target_link_libraries(Core PUBLIC Config)

arrakis_generate_and_apply_export_header(Core)

add_subdirectory(Test)
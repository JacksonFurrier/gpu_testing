#include "gtest/gtest.h"
#include "Generated/CubeFrag.h"
#include "Generated/CubeVert.h"

TEST(CubeFragmentTest, NoSetup)
{
    // using namespace CubeFrag::Impl;
    
    // std::unique_ptr< Shader > vFailingCubeShader; //RAII
    // vFailingCubeShader->main();

    ASSERT_TRUE(true);
}

TEST(CubeFragmentTest, Setup)
{
    // using namespace CubeFrag::Impl;
    // std::unique_ptr< FragmentShader<Shader, Shader::Resources> > vShader;
    // vShader = std::make_unique< FragmentShader<Shader, Shader::Resources> >();

    // vec3 vInputColor(0.f, 0.f, 0.f);        
    // vec4 vOutPutColor(0.f, 0.f, 0.f, 0.0f);

    // spirv_cross_set_stage_input(vShader.get(), 0, &vInputColor, sizeof(vInputColor)); //set stage input stage: fragment
    // spirv_cross_set_stage_output(vShader.get(), 0, &vOutPutColor, sizeof(vOutPutColor)); //default initialization would be nice!

    // vShader->main(); //execute   

    // Shader::Resources* vShaderResources =  &vShader->resources;
    // vec4& vResultFragment = vShaderResources->fragcolor__.get();

    ASSERT_TRUE(true);
    //ASSERT_EQ(vResultFragment, vec4(0.f, 0.f, 0.f, 0.5f));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
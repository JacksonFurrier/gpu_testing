#include "ArrakisModelLoader.h"

ArrakisModelLoader::ArrakisModelLoader() :
    mStream(aiGetPredefinedLogStream(aiDefaultLogStream_STDOUT, NULL)),
    mScene(nullptr),
    mPrimitive(ArrakisRenderingPrimitive::PRIMITIVE::ARRAKIS)
{
    aiAttachLogStream(&mStream);
    mStream = aiGetPredefinedLogStream(aiDefaultLogStream_FILE, "assimp_log.txt");
    aiAttachLogStream(&mStream);
}

void ArrakisModelLoader::LoadAsset(const char* aPath)
{
    mScene = aiImportFile(aPath, aiProcess_Triangulate | aiProcess_FindDegenerates | aiProcess_FixInfacingNormals | aiProcessPreset_TargetRealtime_MaxQuality);
    assert(mScene != nullptr);   
}

void ArrakisModelLoader::GenerateMesh()
{
    GenerateMeshNodes(mScene->mRootNode);
}

const ArrakisRenderingPrimitive ArrakisModelLoader::GetPrimitve() const
{
    return mPrimitive;
}

void ArrakisModelLoader::GenerateMeshNodes(aiNode* aNode)
{
    for (uint32_t vMeshIndex = 0; vMeshIndex < aNode->mNumMeshes; vMeshIndex++) {
        const aiMesh* vMesh = mScene->mMeshes[vMeshIndex];

        for (uint32_t vFaceIndex = 0; vFaceIndex < vMesh->mNumFaces; vFaceIndex++) {
            const aiFace* vFace = &vMesh->mFaces[vFaceIndex];
             
            for (uint32_t vIndex = 0; vIndex < vFace->mNumIndices; vIndex++) {

                const uint32_t vInd = vFace->mIndices[vIndex];
                if (vMesh->HasNormals()) {
                    ArrakisRenderingPrimitive::Normal vNormal{ vMesh->mNormals[vInd].x,
                                                               vMesh->mNormals[vInd].y,
                                                               vMesh->mNormals[vInd].z };
                    mPrimitive.mNormal.push_back(vNormal);
                }
                    
                if (vMesh->HasPositions()) {
                    ArrakisRenderingPrimitive::Position vPosition{ vMesh->mVertices[vInd].x,
                                                                   vMesh->mVertices[vInd].y,
                                                                   vMesh->mVertices[vInd].z };
                    mPrimitive.mPosition.push_back(vPosition);
                }
                
            }

            
            ArrakisRenderingPrimitive::Face vFacePos{vFace->mIndices[0],
                                                     vFace->mIndices[1],
                                                     vFace->mIndices[2]};
            mPrimitive.mFace.push_back(vFacePos);
        }
    }

    uint32_t vPos = 0;
    for (uint32_t vIndex = 0; vIndex < mPrimitive.mFace.size(); vIndex++) {
        mPrimitive.mFace[vIndex].v0 = vPos;
        mPrimitive.mFace[vIndex].v1 = vPos + 1;
        mPrimitive.mFace[vIndex].v2 = vPos + 2;
        vPos += 3;
    }	

	if (aNode->mChildren == nullptr)
	{
		return;
	}
	else
	{
		GenerateMeshNodes(*aNode->mChildren);
	}
			
}

ArrakisModelLoader::~ArrakisModelLoader()
{
    aiReleaseImport(mScene);
    aiDetachAllLogStreams();
}

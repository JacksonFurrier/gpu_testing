#include "ArrakisRenderThreadPool.h"
#include "ArrakisRenderThread.h"

//ArrakisRenderThreadPool::ArrakisRenderThreadPool(const uint32_t aThreadCount, ArrakisRenderInfo::tPtr& aArrakisRInfoPtr)
//    : ArrakisThreadPool(aThreadCount), mArrakisRInfoPtr(aArrakisRInfoPtr)
//{
//    for (unsigned int vIndex = 0; vIndex < mThreads.size(); vIndex++) {
//        mThreads[vIndex] = new ArrakisRenderThread(vIndex);
//    }    
//}
//
//void ArrakisRenderThreadPool::Stop()
//{
//    for (auto& vThread : mThreads)
//        vThread->Stop();
//}
//
//void ArrakisRenderThreadPool::Draw(ArrakisFramebuffer::tPtr aFrameBuffer, const uint32_t aFrameIndex)
//{
//    ArrakisFramebufferImpl& vFramebuffers = aFrameBuffer->GetImpl();
//    for (auto& vThread : mThreads)
//        vThread->Draw(vFramebuffers.mFramebuffers[aFrameIndex]);
//}
//
//void ArrakisRenderThreadPool::Draw(ArrakisFramebuffer& aFrameBuffer, const uint32_t aFrameIndex)
//{
//    ArrakisFramebufferImpl& vFramebuffers = aFrameBuffer.GetImpl();
//    for (auto& vThread : mThreads)
//        vThread->Draw(vFramebuffers.mFramebuffers[aFrameIndex]);
//}
//
//void ArrakisRenderThreadPool::WaitIdle()
//{
//    for (auto& vThread : mThreads)
//        vThread->WaitIdle();
//}
//
//const uint32_t ArrakisRenderThreadPool::GetNumOfThreads() const
//{
//    return mNumThreads;
//}
//
//ArrakisRenderThreadPool::~ArrakisRenderThreadPool()
//{
//    for (auto& vThread : mThreads)
//        delete vThread;
//}

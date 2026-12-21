//-----------------------------------------------------------------------------
// File : ThreadPoolTest.cpp
// Desc : Thread Pool Test.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <fnd/asdxThreadPool.h>

#include <atomic>
#include <chrono>
#include <thread>

namespace {

asdx::IThreadPool::Task MakeTask(std::atomic<uint32_t>& runCount, uint32_t delay = 0)
{
    return [&runCount, delay]()
    {
        if (delay != 0)
        { std::this_thread::sleep_for(std::chrono::milliseconds(delay)); }

        ++runCount;
    };
}

} // namespace

TEST(ThreadPoolTest, CreatePushWaitAndRelease)
{
    asdx::IThreadPool* threadPool = nullptr;
    EXPECT_TRUE(asdx::CreateThreadPool(2, &threadPool));
    EXPECT_TRUE(threadPool != nullptr);

    std::atomic<uint32_t> runCount = 0;
    threadPool->Push(MakeTask(runCount, 10));
    threadPool->Wait();

    EXPECT_EQ(runCount.load(), 1);

    threadPool->Release();
}

TEST(ThreadPoolTest, PushTasksAndReuse)
{
    asdx::IThreadPool* threadPool = nullptr;
    EXPECT_TRUE(asdx::CreateThreadPool(4, &threadPool));
    EXPECT_TRUE(threadPool != nullptr);

    threadPool->Wait();

    std::atomic<uint32_t> runCount = 0;
    for (uint32_t i = 0; i < 8; ++i)
    { threadPool->Push(MakeTask(runCount, 10)); }

    threadPool->Wait();
    EXPECT_EQ(runCount.load(), 8);

    threadPool->Push(MakeTask(runCount, 10));
    threadPool->Wait();
    EXPECT_EQ(runCount.load(), 9);

    threadPool->Release();
}


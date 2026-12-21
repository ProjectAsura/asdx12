//-----------------------------------------------------------------------------
// File : RelativePtrTest.cpp
// Desc : Relative Pointer Test.
// Copyright(c) Project Asura. All right reserved.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <fnd/asdxRelativePtr.h>

#include <cstdint>
#include <cstring>


struct TestData
{
    uint32_t            IntCount;
    uint32_t            FloatCount;
    asdx::RelativePtr   IntValues;
    asdx::RelativePtr   FloatValues;
};

struct SerializedTestData
{
    TestData    Header;
    int         IntValues[4];
    float       FloatValues[4];
};

TEST(RelativePtrTest, RelativeArrayAccess)
{
    SerializedTestData data = {};
    data.Header.IntCount = 4;
    data.Header.FloatCount = 4;

    const int intValues[] = { 1, 2, 3, 4 };
    const float floatValues[] = { 5.0f, 6.0f, 7.0f, 8.0f };
    std::memcpy(data.IntValues, intValues, sizeof(intValues));
    std::memcpy(data.FloatValues, floatValues, sizeof(floatValues));

    const auto intOffset = static_cast<size_t>(
        reinterpret_cast<uintptr_t>(data.IntValues) -
        reinterpret_cast<uintptr_t>(&data.Header.IntValues));
    const auto floatOffset = static_cast<size_t>(
        reinterpret_cast<uintptr_t>(data.FloatValues) -
        reinterpret_cast<uintptr_t>(&data.Header.FloatValues));
    std::memcpy(&data.Header.IntValues, &intOffset, sizeof(intOffset));
    std::memcpy(&data.Header.FloatValues, &floatOffset, sizeof(floatOffset));

    EXPECT_EQ(data.Header.IntCount, 4u);
    EXPECT_EQ(data.Header.FloatCount, 4u);
    ASSERT_TRUE(static_cast<bool>(data.Header.IntValues));
    ASSERT_TRUE(static_cast<bool>(data.Header.FloatValues));
    EXPECT_EQ(data.Header.IntValues.GetOffset(), intOffset);
    EXPECT_EQ(data.Header.FloatValues.GetOffset(), floatOffset);

    const auto intArray = data.Header.IntValues.GetAs<int>();
    ASSERT_NE(intArray, nullptr);
    for (size_t i = 0; i < 4; ++i)
    { EXPECT_EQ(data.Header.IntValues.At<int>(i), intValues[i]); }

    const auto floatArray = data.Header.FloatValues.GetAs<float>();
    ASSERT_NE(floatArray, nullptr);
    for (size_t i = 0; i < 4; ++i)
    { EXPECT_FLOAT_EQ(data.Header.FloatValues.At<float>(i), floatValues[i]); }
}

TEST(RelativePtrTest, DefaultConstructed)
{
    const asdx::RelativePtr ptr;

    EXPECT_FALSE(static_cast<bool>(ptr));
    EXPECT_EQ(ptr.GetOffset(), 0u);
}

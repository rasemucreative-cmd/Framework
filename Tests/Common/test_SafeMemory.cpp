
#include <gtest/gtest.h>

extern "C" {
#include <SafeMemory.h>
}

/**
 * @brief SafeMallocの正常なメモリ確保
 */
TEST(SafeMemoryTest, SafeMallocSuccess)
{
    void* data = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(data, nullptr);

    EXPECT_EQ(SafeFree(data), 0);
}

/**
 * @brief サイズ0のメモリ確保
 */
TEST(SafeMemoryTest, SafeMallocZeroSize)
{
    EXPECT_EQ(
        SafeMalloc(0, __FILE__, __LINE__),
        nullptr
    );
}

/**
 * @brief ファイル名がNULLの場合
 */
TEST(SafeMemoryTest, SafeMallocNullFileName)
{
    EXPECT_EQ(
        SafeMalloc(128, nullptr, __LINE__),
        nullptr
    );
}

/**
 * @brief SafeFreeにNULLを渡す
 */
TEST(SafeMemoryTest, SafeFreeNullPointer)
{
    EXPECT_EQ(SafeFree(nullptr), 1);
}

/**
 * @brief 管理対象外のポインタを解放する
 */
TEST(SafeMemoryTest, SafeFreeUnknownPointer)
{
    int data = 10;

    EXPECT_EQ(SafeFree(&data), 2);
}

/**
 * @brief 同じポインタを二度解放する
 */
TEST(SafeMemoryTest, SafeFreeDoubleFree)
{
    void* data = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(data, nullptr);

    EXPECT_EQ(SafeFree(data), 0);

    EXPECT_EQ(SafeFree(data), 2);
}

/**
 * @brief 未解放メモリを検出して解放する
 */
TEST(SafeMemoryTest, SafeFreeCheckDetectsLeak)
{
    void* data = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(data, nullptr);

    // 未解放メモリが存在するため1
    EXPECT_EQ(SafeFreeCheck(), 1);

    // すでに解放済みなので0
    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief 未解放メモリが存在しない場合
 */
TEST(SafeMemoryTest, SafeFreeCheckNoLeak)
{
    void* data = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(data, nullptr);

    EXPECT_EQ(SafeFree(data), 0);

    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief メモリ管理プールの上限確認
 */
TEST(SafeMemoryTest, SafeMallocPoolLimit)
{
    constexpr size_t POOL_CAPACITY = 5000;

    void* allocations[POOL_CAPACITY] = {};
    size_t allocatedCount = 0;

    // プールの上限までメモリを確保する
    for (; allocatedCount < POOL_CAPACITY; ++allocatedCount)
    {
        allocations[allocatedCount] =
            SafeMalloc(1, __FILE__, __LINE__);

        if (allocations[allocatedCount] == nullptr)
        {
            break;
        }
    }

    EXPECT_EQ(allocatedCount, POOL_CAPACITY);

    // 上限に達している場合、追加確保は失敗する
    if (allocatedCount == POOL_CAPACITY)
    {
        EXPECT_EQ(SafeMalloc(1, __FILE__, __LINE__), nullptr);
    }

    // 確保済みのメモリをすべて解放する
    for (size_t index = 0; index < allocatedCount; ++index)
    {
        EXPECT_EQ(SafeFree(allocations[index]), 0);
    }

    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief 複数メモリの個別解放
 */
TEST(SafeMemoryTest, SafeFreeMultipleAllocations)
{
    void* first = SafeMalloc(32, __FILE__, __LINE__);
    void* second = SafeMalloc(64, __FILE__, __LINE__);
    void* third = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(third, nullptr);

    // 2番目だけを解放する
    EXPECT_EQ(SafeFree(second), 0);

    // 残り2つはまだ管理対象である
    EXPECT_EQ(SafeFreeCheck(), 1);

    // SafeFreeCheckで残りは解放済み
    // 以降、firstとthirdにはアクセスしない
    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief メモリ確保に失敗した場合
 */
TEST(SafeMemoryTest, SafeMallocAllocationFailure)
{
    void* data = SafeMalloc(
        static_cast<size_t>(-1),
        __FILE__,
        __LINE__
    );

    EXPECT_EQ(data, nullptr);
    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief 解放済みのプール領域を再利用できることを確認する
 */
TEST(SafeMemoryTest, SafeMallocReusePoolSlot)
{
    void* first = SafeMalloc(64, __FILE__, __LINE__);
    ASSERT_NE(first, nullptr);

    EXPECT_EQ(SafeFree(first), 0);

    void* second = SafeMalloc(64, __FILE__, __LINE__);
    ASSERT_NE(second, nullptr);

    EXPECT_EQ(SafeFree(second), 0);
    EXPECT_EQ(SafeFreeCheck(), 0);
}

/**
 * @brief 複数のメモリリークを検出して解放する
 */
TEST(SafeMemoryTest, SafeFreeCheckMultipleLeaks)
{
    void* first = SafeMalloc(32, __FILE__, __LINE__);
    void* second = SafeMalloc(64, __FILE__, __LINE__);
    void* third = SafeMalloc(128, __FILE__, __LINE__);

    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(third, nullptr);

    EXPECT_EQ(SafeFreeCheck(), 1);
    EXPECT_EQ(SafeFreeCheck(), 0);
}
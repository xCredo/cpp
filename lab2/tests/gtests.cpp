#include <gtest/gtest.h>
#include "../include/UniquePtr.h"
#include "../include/SharedPtr.h"

TEST(UniquePtrTest, BasicTest) {
    UniquePtr<int> ptr(new int(42));
    EXPECT_EQ(*ptr, 42);
    EXPECT_EQ(ptr.get(), ptr.operator->());

    ptr.reset(new int(100));
    EXPECT_EQ(*ptr, 100);

    UniquePtr<int> ptr2 = std::move(ptr);
    EXPECT_EQ(*ptr2, 100);
    EXPECT_EQ(ptr.get(), nullptr);
}

TEST(SharedPtrTest, BasicTest) {
    SharedPtr<int> ptr(new int(42));
    EXPECT_EQ(*ptr, 42);
    EXPECT_EQ(ptr.use_count(), 1);

    {
        SharedPtr<int> ptr2 = ptr;
        EXPECT_EQ(ptr.use_count(), 2);
        EXPECT_EQ(ptr2.use_count(), 2);
    }

    EXPECT_EQ(ptr.use_count(), 1);

    ptr.reset(new int(100));
    EXPECT_EQ(*ptr, 100);
    EXPECT_EQ(ptr.use_count(), 1);
}

TEST(SharedPtrTest, MoveTest) {
    SharedPtr<int> ptr(new int(42));
    SharedPtr<int> ptr2 = std::move(ptr);
    EXPECT_EQ(*ptr2, 42);
    EXPECT_EQ(ptr.get(), nullptr);
    EXPECT_EQ(ptr2.use_count(), 1);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
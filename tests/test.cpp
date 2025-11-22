#include <gtest/gtest.h>
#include "fixed_block_resource.h"
#include "dynamic_array.h"
#include <string>
#include "iterator.h"

TEST(DynamicArrayTest, BasicCreation) {
    DynamicArray<int> arr;
    EXPECT_EQ(arr.size(), 0);
}

TEST(DynamicArrayTest, PushBackAndAccess) {
    DynamicArray<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(DynamicArrayTest, OutOfBoundsAccess) {
    DynamicArray<int> arr;
    arr.push_back(1);
    
    EXPECT_THROW(arr[1], std::out_of_range);
    EXPECT_THROW(arr[100], std::out_of_range);
}

TEST(DynamicArrayTest, IteratorTest) {
    DynamicArray<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    int sum = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        sum += *it;
    }
    
    EXPECT_EQ(sum, 6);
}

TEST(DynamicArrayTest, RangeBasedForLoop) {
    DynamicArray<std::string> arr;
    arr.push_back("Hello");
    arr.push_back("World");
    arr.push_back("!");
    
    std::string result;
    for (const auto& str : arr) {
        result += str;
    }
    
    EXPECT_EQ(result, "HelloWorld!");
}

TEST(DynamicArrayTest, ClearTest) {
    DynamicArray<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    arr.clear();
    EXPECT_EQ(arr.size(), 0);
    
    arr.push_back(10);
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], 10);
}

TEST(DynamicArrayTest, ReserveTest) {
    DynamicArray<int> arr;
    
    for (int i = 0; i < 100; ++i) {
        arr.push_back(i);
    }
    
    EXPECT_EQ(arr.size(), 100);
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(DynamicArrayTest, MoveSemanticsTest) {
    DynamicArray<std::string> arr;
    arr.push_back("test1");
    arr.push_back("test2");
    
    for (int i = 0; i < 10; ++i) {
        arr.push_back("element" + std::to_string(i));
    }
    
    EXPECT_EQ(arr.size(), 12);
    EXPECT_EQ(arr[0], "test1");
    EXPECT_EQ(arr[1], "test2");
}

TEST(DynamicArrayTest, PolymorphicAllocator) {
    std::pmr::monotonic_buffer_resource buffer;
    std::pmr::polymorphic_allocator<int> alloc(&buffer);
    
    DynamicArray<int> arr(alloc);
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(DynamicArrayTest, ComplexTypeTest) {
    struct ComplexType {
        int id;
        std::string name;
        ComplexType(int i, const std::string& n) : id(i), name(n) {}
    };
    
    DynamicArray<ComplexType> arr;
    arr.push_back(ComplexType(1, "first"));
    arr.push_back(ComplexType(2, "second"));
    arr.push_back(ComplexType(3, "third"));
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0].id, 1);
    EXPECT_EQ(arr[0].name, "first");
    EXPECT_EQ(arr[1].id, 2);
    EXPECT_EQ(arr[1].name, "second");
    EXPECT_EQ(arr[2].id, 3);
    EXPECT_EQ(arr[2].name, "third");
}

TEST(DynamicArrayTest, IteratorOperations) {
    DynamicArray<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    auto it1 = arr.begin();
    auto it2 = arr.begin();
    
    EXPECT_EQ(it1, it2);
    
    EXPECT_EQ(*it1, 10);
    
    ++it1;
    EXPECT_NE(it1, it2);
    EXPECT_EQ(*it1, 20);
    
    ++it1;
    EXPECT_EQ(*it1, 30);
}

TEST(DynamicArrayTest, ExceptionSafety) {
    DynamicArray<int> arr;
    
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i);
    }
    
    try {
        auto _ = arr[10];
        FAIL() << "Expected std::out_of_range";
    } catch (const std::out_of_range&) {
    }
    
    EXPECT_EQ(arr.size(), 5);
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}
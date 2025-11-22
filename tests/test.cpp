#include <gtest/gtest.h>
#include "fixed_block_resource.h"
#include "dynamic_array.h"

class MemoryResourceTest : public ::testing::Test {
protected:
    // 2048 байт для тестов
    FixedBlockResource* res;
    
    void SetUp() override {
        res = new FixedBlockResource(2048);
    }

    void TearDown() override {
        delete res;
    }
};

TEST_F(MemoryResourceTest, SimpleTypeStorage) {
    std::pmr::polymorphic_allocator<int> alloc(res);
    DynamicArray<int> arr(alloc);

    arr.push_back(100);
    arr.push_back(200);

    auto it = arr.begin();
    EXPECT_EQ(*it, 100);
    ++it;
    EXPECT_EQ(*it, 200);
}

TEST_F(MemoryResourceTest, IteratorTag) {
    using Iter = DynamicArray<int>::Iterator;
    bool is_forward = std::is_base_of<std::forward_iterator_tag, 
                      Iter::iterator_category>::value;
    EXPECT_TRUE(is_forward);
}

TEST_F(MemoryResourceTest, MemoryReuse) {
    std::pmr::polymorphic_allocator<int> alloc(res);

    {
        DynamicArray<int> arr1(alloc);
        arr1.push_back(1);
        arr1.push_back(2);
    }

    DynamicArray<int> arr2(alloc);
    EXPECT_NO_THROW({
        for(int i=0; i<50; ++i) {
            arr2.push_back(i);
        }
    });
    
    EXPECT_EQ(arr2[49], 49);
}

TEST_F(MemoryResourceTest, OutOfMemory) {
    FixedBlockResource small_res(64); 
    std::pmr::polymorphic_allocator<int> alloc(&small_res);
    DynamicArray<int> arr(alloc);

    EXPECT_THROW({
        for(int i=0; i<100; ++i) {
            arr.push_back(i);
        }
    }, std::bad_alloc);
}
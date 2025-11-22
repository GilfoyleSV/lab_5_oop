#pragma once
#include <memory_resource>
#include <list>
#include <iostream>

struct Block {
    void* ptr;
    size_t size;
    bool is_free;
};

class CustomMemoryResource : public std::pmr::memory_resource {
    public:
        CustomMemoryResource(size_t size);
        ~CustomMemoryResource();

    protected:
        void* do_allocate(size_t bytes, size_t alignment) override;
        void do_deallocate(void* p, size_t bytes, size_t alignment) override;
        bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

    private:
        char* m_memory_start;
        size_t m_total_size;
        std::list<Block> m_blocks;
};
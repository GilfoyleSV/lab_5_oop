#include "fixed_block_resource.h"
#include <algorithm>
#include <stdexcept>

CustomMemoryResource::CustomMemoryResource(size_t size) 
    : m_total_size(size) 
{
    m_memory_start = new char[size];
    
    m_blocks.push_back({ m_memory_start, size, true });
}

CustomMemoryResource::~CustomMemoryResource() {
    delete[] m_memory_start;
}

void* CustomMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = m_blocks.begin(); it != m_blocks.end(); ++it) {
        
        if (it->is_free && it->size >= bytes) {
            
            if (it->size > bytes) {
                Block new_free_block;
                new_free_block.ptr = (char*)it->ptr + bytes;
                new_free_block.size = it->size - bytes;
                new_free_block.is_free = true;

                m_blocks.insert(std::next(it), new_free_block);
            }

            it->size = bytes;
            it->is_free = false;
            
            return it->ptr;
        }
    }

    throw std::bad_alloc();
}

void CustomMemoryResource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    for (auto it = m_blocks.begin(); it != m_blocks.end(); ++it) {
        if (it->ptr == p) {
            it->is_free = true;
            
            return;
        }
    }
}

bool CustomMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <memory_resource>
#include "iterator.h"
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
public:
    using allocator_type = std::pmr::polymorphic_allocator<T>;

    DynamicArray(allocator_type alloc = {}) 
        : m_alloc(alloc), m_data(nullptr), m_size(0), m_capacity(0) {}

    ~DynamicArray() {
        clear();
        if (m_data) {
            m_alloc.deallocate(m_data, m_capacity);
        }
    }

    void push_back(const T& value) {
        if (m_size == m_capacity) {
            reserve(m_capacity == 0 ? 2 : m_capacity * 2);
        }
        m_alloc.construct(m_data + m_size, value);
        m_size++;
    }

    T& operator[](size_t index) {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        return m_data[index];
    }

    size_t size() const { return m_size; }
    
    Iterator<T> begin() { return Iterator<T>(m_data); }
    Iterator<T> end() { return Iterator<T>(m_data + m_size); }

    void clear() {
        for (size_t i = 0; i < m_size; ++i) {
            m_alloc.destroy(m_data + i);
        }
        m_size = 0;
    }

private:
    allocator_type m_alloc;
    T* m_data;
    size_t m_size;
    size_t m_capacity;

    void reserve(size_t new_cap) {
        if (new_cap <= m_capacity) return;

        T* new_data = m_alloc.allocate(new_cap);

        for (size_t i = 0; i < m_size; ++i) {
            m_alloc.construct(new_data + i, std::move(m_data[i]));
            m_alloc.destroy(m_data + i);
        }

        if (m_data) {
            m_alloc.deallocate(m_data, m_capacity);
        }

        m_data = new_data;
        m_capacity = new_cap;
    }
};

#endif
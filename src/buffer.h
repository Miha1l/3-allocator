#pragma once

#include <cstddef>
#include <new>
#include <memory>

class Buffer {
public:
    Buffer(std::size_t bytes);
    ~Buffer();

    template <typename T>
    T* allocate(std::size_t bytes) {
        void *ptr = m_current;
        if (std::align(alignof(T), bytes, ptr, m_available) == nullptr) {
            throw std::bad_alloc();
        }

        m_current = static_cast<char *>(ptr) + bytes;
        m_available -= bytes;

        return static_cast<T *>(ptr);
    }

    void reset();
    std::size_t capacity() const;
    std::size_t size() const;

private:
    char *m_data = nullptr;
    char *m_current = nullptr;
    std::size_t m_capacity = 0;
    std::size_t m_available = 0;
};
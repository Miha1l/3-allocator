#pragma once

#include <cstddef>
#include <new>
#include <memory>
#include <vector>
#include <stack>

class Buffer {
public:
    Buffer(std::size_t objects_per_chunk);
    ~Buffer();

    template <typename T>
    T* allocate(std::size_t bytes) {
        if (m_chunks.empty()) {
            create_chunk(sizeof(T));
        }

        void *ptr = m_current;
        while (!std::align(alignof(T), bytes, ptr, m_available)) {
            create_chunk(sizeof(T));
            ptr = m_current;
        }

        m_current = static_cast<char *>(ptr) + bytes;
        m_available -= bytes;
        return static_cast<T *>(ptr);
    }

    std::size_t chunk_capacity() const;

private:
    void create_chunk(std::size_t obj_size);

    std::vector<char *> m_chunks;
    char *m_current = nullptr;
    std::size_t m_chunk_capacity = 0;
    std::size_t m_available = 0;
    std::size_t m_objects_per_chunk = 0;
};
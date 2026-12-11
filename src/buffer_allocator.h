#pragma once

#include "buffer.h"

#include <cstddef>
#include <memory>

template <typename T, std::size_t N>
class BufferAllocator {
public:
    using value_type = T;

    template <typename U>
    struct rebind {
        using other = BufferAllocator<U, N>;
    };

    BufferAllocator() {}

    template <class U>
    BufferAllocator(const BufferAllocator<U, N> &other) noexcept : m_buffer(other.m_buffer) {}

    T* allocate(std::size_t n) {
        // Создаем буффер при первом вызове выделения памяти
        if (!m_buffer) {
            m_buffer = std::make_shared<Buffer>(N * sizeof(T));
        }

        return m_buffer->allocate<T>(n * sizeof(T));
    }

    void deallocate(T *, std::size_t) noexcept {} // Не умеем освобождать отдельные элементы

    bool operator==(const BufferAllocator &other) const noexcept {
        return m_buffer == other.m_buffer;
    }

    bool operator!=(const BufferAllocator &other) const noexcept {
        return !(*this == other);
    }

    template <typename U, std::size_t M>
    friend class BufferAllocator;

private:
    std::shared_ptr<Buffer> m_buffer = nullptr;
};
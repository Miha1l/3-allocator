#include "buffer.h"

Buffer::Buffer(std::size_t bytes) 
    : m_capacity(bytes)
    , m_available(bytes) {
    m_data = static_cast<char *>(::operator new(bytes));
    m_current = m_data;
}

Buffer::~Buffer() {
    ::operator delete(m_data);
}

void Buffer::reset() {
    m_current = m_data;
    m_available = m_capacity;
}

std::size_t Buffer::capacity() const {
    return m_capacity;
}

std::size_t Buffer::size() const {
    return m_capacity - m_available;
}

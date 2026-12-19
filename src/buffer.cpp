#include "buffer.h"

Buffer::Buffer(std::size_t objects_per_chunk) 
    : m_objects_per_chunk(objects_per_chunk) {}

Buffer::~Buffer() {
    for (auto *chunk : m_chunks) {
        ::operator delete(chunk);
    }
}

std::size_t Buffer::chunk_capacity() const {
    return m_chunk_capacity;
}

void Buffer::create_chunk(std::size_t obj_size) {
    m_chunk_capacity = obj_size * m_objects_per_chunk;
    char *data = static_cast<char *>(::operator new(m_chunk_capacity));
    m_chunks.push_back(data);
    m_current = data;
    m_available = m_chunk_capacity;
}

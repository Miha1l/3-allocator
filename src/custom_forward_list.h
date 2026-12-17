#pragma once

#include <memory>

template <typename T, typename Allocator = std::allocator<T>>
class CustomForwardList {
public:
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = typename std::allocator_traits<Allocator>::pointer;
    using const_pointer = typename std::allocator_traits<Allocator>::const_pointer;

private:
    struct Node {
        T value;
        Node *next;

        Node(const_reference value, Node *next) : value(value), next(next) {}
    };

    using NodeAllocator = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
    using AllocTraits = std::allocator_traits<NodeAllocator>;

public:

    template<bool IsConst>
    class Iterator {
    public:
        using reference = std::conditional_t<IsConst, const T&, T&>;

        explicit Iterator(Node *node) : m_node(node) {}

        reference operator*() const {
            return m_node->value;
        }

        Iterator& operator++() {
            if (m_node) {
                m_node = m_node->next;
            }
            return *this;
        }

        bool operator!=(const Iterator &other) const {
            return m_node != other.m_node;
        }

        bool operator==(const Iterator &other) const {
            return m_node == other.m_node;
        }

    private:
        Node *m_node = nullptr;
    };

    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;

    CustomForwardList(const allocator_type &alloc = allocator_type())
        : m_alloc(alloc) {}
    
    ~CustomForwardList() {
        AllocTraits::deallocate(m_alloc, m_head, m_size);
    }

    iterator begin() {
        return iterator(m_head);
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(m_head);
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

    const_iterator cbegin() const {
        return begin();
    }

    const_iterator cend() const {
        return end();
    }

    void push_back(const_reference value) {       
        Node *node = AllocTraits::allocate(m_alloc, 1);
        AllocTraits::construct(m_alloc, node, value, nullptr);

        if (!m_head) {
            m_head = node;
            m_last = m_head;
        }
        else {
            m_last->next = node;
            m_last = node;
        }

        ++m_size;
    }

    void clear() {
        while (m_head) {
            Node *tmp = m_head->next;
            AllocTraits::destroy(m_alloc, tmp);
            m_head = tmp;
        }
        AllocTraits::deallocate(m_alloc, m_head, m_size);

        m_head = nullptr;
        m_last = nullptr;
        m_size = 0;
    }

    size_type size() const {
        return m_size;
    }

    bool empty() const {
        return m_head == nullptr;
    }

private:
    NodeAllocator m_alloc;
    Node *m_head = nullptr;
    Node *m_last = nullptr;
    size_type m_size = 0;
};
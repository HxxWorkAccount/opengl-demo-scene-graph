#pragma once    

namespace YAGE::Utils {

template<typename BaseIterator>
class PtrIterator
{
public:
    // C++20 之前的迭代器特性
    using iterator_category = typename std::iterator_traits<BaseIterator>::iterator_category;
    using value_type        = typename std::iterator_traits<BaseIterator>::value_type::element_type;
    using difference_type   = typename std::iterator_traits<BaseIterator>::difference_type;
    using pointer           = value_type*;
    using reference         = value_type&;

private:
    BaseIterator m_it;

public:
    explicit PtrIterator(BaseIterator it) : m_it(it) {}

    reference operator*() const { return *(*m_it); }
    pointer   operator->() const { return m_it->get(); }

    PtrIterator& operator++() { ++m_it; return *this; }
    PtrIterator  operator++(int) { PtrIterator tmp = *this; ++(*this); return tmp; }

    bool operator==(const PtrIterator& other) const { return m_it == other.m_it; }
    bool operator!=(const PtrIterator& other) const { return m_it != other.m_it; }
};

}

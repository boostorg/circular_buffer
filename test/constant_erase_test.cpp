// Special tests for erase_begin, erase_end and clear methods.

// Copyright (c) 2009 Jan Gaspar

// Use, modification, and distribution is subject to the Boost Software
// License, Version 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include "test.hpp"
#include <boost/static_assert.hpp>
#include <memory>
#include <new>
#include <utility>

int MyInteger::ms_exception_trigger = 0;
int InstanceCounter::ms_count = 0;

// Erasing a trivially destructible element leaves its memory untouched, so the old value can still be read
// through a pointer. Debug mode (BOOST_CB_ENABLE_DEBUG) overwrites erased memory, so those checks use
// CB_TEST_DEBUG_EXCLUDE.

void erase_begin_test() {

    circular_buffer<int> cb1(5);
    cb1.push_back(1);
    cb1.push_back(2);
    cb1.push_back(3);
    cb1.push_back(4);
    cb1.push_back(5);
    cb1.push_back(6);

    circular_buffer<int>::pointer p = &cb1[0];

    cb1.erase_begin(2);

    BOOST_TEST(cb1.size() == 3);
    BOOST_TEST(cb1[0] == 4);
    BOOST_TEST(cb1[1] == 5);
    BOOST_TEST(cb1[2] == 6);

    cb1.erase_begin(3);
    BOOST_TEST(cb1.empty());
    CB_TEST_DEBUG_EXCLUDE(*p == 2);
    CB_TEST_DEBUG_EXCLUDE(*(p + 1) == 3);
    CB_TEST_DEBUG_EXCLUDE(*(p + 2) == 4);

    cb1.push_back(10);
    cb1.push_back(11);
    cb1.push_back(12);

    BOOST_TEST(cb1.size() == 3);
    BOOST_TEST(cb1[0] == 10);
    BOOST_TEST(cb1[1] == 11);
    BOOST_TEST(cb1[2] == 12);

    circular_buffer<InstanceCounter> cb2(5, InstanceCounter());

    BOOST_TEST(cb2.size() == 5);
    BOOST_TEST(InstanceCounter::count() == 5);

    cb2.erase_begin(2);

    BOOST_TEST(cb2.size() == 3);
    BOOST_TEST(InstanceCounter::count() == 3);

    circular_buffer<MyInteger> cb3(5);
    cb3.push_back(1);
    cb3.push_back(2);
    cb3.push_back(3);
    cb3.push_back(4);
    cb3.push_back(5);
    cb3.push_back(6);
    cb3.erase_begin(2);

    BOOST_TEST(cb3.size() == 3);
    BOOST_TEST(cb3[0] == 4);
    BOOST_TEST(cb3[1] == 5);
    BOOST_TEST(cb3[2] == 6);


    circular_buffer<MyDefaultConstructible> cb4(5);
    cb4.push_back(1);
    cb4.push_back(2);
    cb4.push_back(3);
    cb4.push_back(4);
    cb4.push_back(5);
    cb4.push_back(6);


    circular_buffer<MyDefaultConstructible>::pointer p4 = &cb4[0];
    cb4.erase_begin(5);
    BOOST_TEST(cb4.empty());
    CB_TEST_DEBUG_EXCLUDE(p4->m_n == 2);
    CB_TEST_DEBUG_EXCLUDE((p4 + 1)->m_n == 3);
    CB_TEST_DEBUG_EXCLUDE((p4 + 2)->m_n == 4);
    CB_TEST_DEBUG_EXCLUDE((p4 + 3)->m_n == 5);
    CB_TEST_DEBUG_EXCLUDE((p4 - 1)->m_n == 6);

    cb4.push_back(10);
    cb4.push_back(11);
    BOOST_TEST(cb4.size() == 2);
    BOOST_TEST(cb4[0].m_n == 10);
    BOOST_TEST(cb4[1].m_n == 11);
}

void erase_end_test() {

    circular_buffer<int> cb1(5);
    cb1.push_back(1);
    cb1.push_back(2);
    cb1.push_back(3);
    cb1.push_back(4);
    cb1.push_back(5);
    cb1.push_back(6);

    circular_buffer<int>::pointer p = &cb1[3];

    cb1.erase_end(2);

    BOOST_TEST(cb1.size() == 3);
    BOOST_TEST(cb1[0] == 2);
    BOOST_TEST(cb1[1] == 3);
    BOOST_TEST(cb1[2] ==4);

    cb1.erase_end(3);
    BOOST_TEST(cb1.empty());
    CB_TEST_DEBUG_EXCLUDE(*p == 5);
    CB_TEST_DEBUG_EXCLUDE(*(p - 1) == 4);
    CB_TEST_DEBUG_EXCLUDE(*(p - 2) == 3);

    cb1.push_back(10);
    cb1.push_back(11);
    cb1.push_back(12);

    BOOST_TEST(cb1.size() == 3);
    BOOST_TEST(cb1[0] == 10);
    BOOST_TEST(cb1[1] == 11);
    BOOST_TEST(cb1[2] == 12);

    circular_buffer<InstanceCounter> cb2(5, InstanceCounter());

    BOOST_TEST(cb2.size() == 5);
    BOOST_TEST(InstanceCounter::count() == 5);

    cb2.erase_end(2);

    BOOST_TEST(cb2.size() == 3);
    BOOST_TEST(InstanceCounter::count() == 3);

    circular_buffer<MyInteger> cb3(5);
    cb3.push_back(1);
    cb3.push_back(2);
    cb3.push_back(3);
    cb3.push_back(4);
    cb3.push_back(5);
    cb3.push_back(6);
    cb3.erase_end(2);

    BOOST_TEST(cb3.size() == 3);
    BOOST_TEST(cb3[0] == 2);
    BOOST_TEST(cb3[1] == 3);
    BOOST_TEST(cb3[2] == 4);


    circular_buffer<MyDefaultConstructible> cb4(5);
    cb4.push_back(1);
    cb4.push_back(2);
    cb4.push_back(3);
    cb4.push_back(4);
    cb4.push_back(5);
    cb4.push_back(6);

    circular_buffer<MyDefaultConstructible>::pointer p4 = &cb4[0];

    cb4.erase_end(5);
    BOOST_TEST(cb4.empty());
    CB_TEST_DEBUG_EXCLUDE(p4->m_n == 2);
    CB_TEST_DEBUG_EXCLUDE((p4 + 1)->m_n == 3);
    CB_TEST_DEBUG_EXCLUDE((p4 + 2)->m_n == 4);
    CB_TEST_DEBUG_EXCLUDE((p4 + 3)->m_n == 5);
    CB_TEST_DEBUG_EXCLUDE((p4 - 1)->m_n == 6);

    cb4.push_back(10);
    cb4.push_back(11);
    BOOST_TEST(cb4.size() == 2);
    BOOST_TEST(cb4[0].m_n == 10);
    BOOST_TEST(cb4[1].m_n == 11);
}

void shrink_test() {
    circular_buffer<int> a(5), b(5);
    for (int i = 0; i < 7; ++i) {
        a.push_back(i);
        b.push_back(i);
    }
    // Both buffers are full and wrap around the end of the allocation.
    a.resize(2);
    b.rresize(1);
    BOOST_TEST(a.size() == 2);
    BOOST_TEST(a[0] == 2);
    BOOST_TEST(a[1] == 3);
    BOOST_TEST(b.size() == 1);
    BOOST_TEST(b[0] == 6);

    circular_buffer<InstanceCounter> c(5, InstanceCounter());
    c.push_back(InstanceCounter());
    c.resize(3);
    BOOST_TEST(InstanceCounter::count() == 3);
    c.rresize(0);
    BOOST_TEST(InstanceCounter::count() == 0);
}

#if !defined(BOOST_NO_CXX11_ALLOCATOR)
struct resize_allocator : std::allocator<int> {
    static int destroyed;
    void destroy(int* p) {
        ++destroyed;
        p->~value_type();
    }
};

int resize_allocator::destroyed = 0;

void shrink_allocator_test() {
    circular_buffer<int, resize_allocator> cb(5, 1);
    resize_allocator::destroyed = 0;
    cb.resize(3);
    BOOST_TEST(resize_allocator::destroyed == 2);
    cb.rresize(0);
    BOOST_TEST(resize_allocator::destroyed == 5);
}
#endif

void clear_test() {

    circular_buffer<int> cb1(5);
    cb1.push_back(1);
    cb1.push_back(2);
    cb1.push_back(3);
    cb1.push_back(4);
    cb1.push_back(5);
    cb1.push_back(6);

    circular_buffer<int>::pointer p = &cb1[0];

    cb1.clear();

    BOOST_TEST(cb1.empty());
    CB_TEST_DEBUG_EXCLUDE(*p == 2);
    CB_TEST_DEBUG_EXCLUDE(*(p + 1) == 3);
    CB_TEST_DEBUG_EXCLUDE(*(p + 2) == 4);
    CB_TEST_DEBUG_EXCLUDE(*(p + 3) == 5);
    CB_TEST_DEBUG_EXCLUDE(*(p - 1) == 6);

    circular_buffer<InstanceCounter> cb2(5, InstanceCounter());

    BOOST_TEST(cb2.size() == 5);
    BOOST_TEST(InstanceCounter::count() == 5);

    cb2.clear();

    BOOST_TEST(cb2.empty());
    BOOST_TEST(InstanceCounter::count() == 0);

    circular_buffer<MyInteger> cb3(5);
    cb3.push_back(1);
    cb3.push_back(2);
    cb3.push_back(3);
    cb3.push_back(4);
    cb3.push_back(5);
    cb3.push_back(6);
    cb3.clear();

    BOOST_TEST(cb3.empty());

    circular_buffer<MyDefaultConstructible> cb4(5);
    cb4.push_back(1);
    cb4.push_back(2);
    cb4.push_back(3);
    cb4.push_back(4);
    cb4.push_back(5);
    cb4.push_back(6);

    circular_buffer<MyDefaultConstructible>::pointer p4 = &cb4[0];

    cb4.clear();

    BOOST_TEST(cb4.empty());
    CB_TEST_DEBUG_EXCLUDE(p4->m_n == 2);
    CB_TEST_DEBUG_EXCLUDE((p4 + 1)->m_n == 3);
    CB_TEST_DEBUG_EXCLUDE((p4 + 2)->m_n == 4);
    CB_TEST_DEBUG_EXCLUDE((p4 + 3)->m_n == 5);
    CB_TEST_DEBUG_EXCLUDE((p4 - 1)->m_n == 6);
}

// An allocator with its own construct() and destroy(), which counts the calls.
int g_constructs = 0;
int g_destroys = 0;

template <class T>
class counting_allocator : public std::allocator<T> {
public:
    typedef T value_type;
    template <class U> struct rebind { typedef counting_allocator<U> other; };
    counting_allocator() {}
    template <class U> counting_allocator(const counting_allocator<U>&) {}
#if !defined(BOOST_NO_CXX11_ALLOCATOR) && !defined(BOOST_NO_CXX11_VARIADIC_TEMPLATES) && \
    !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
    template <class U, class... Args>
    void construct(U* p, Args&&... args) {
        ++g_constructs;
        ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...);
    }
    template <class U>
    void destroy(U* p) {
        ++g_destroys;
        p->~U();
    }
#endif
};

// The same allocator, opted in to skipping destroy() for trivially destructible elements.
template <class T>
class opt_in_allocator : public counting_allocator<T> {
public:
    template <class U> struct rebind { typedef opt_in_allocator<U> other; };
    opt_in_allocator() {}
    template <class U> opt_in_allocator(const opt_in_allocator<U>&) {}
};

namespace boost {
template <class T>
struct circular_buffer_trivial_destroy<opt_in_allocator<T> > : true_type {};
} // namespace boost

// Only the default allocator, or an allocator that opts in, may skip destroy().
BOOST_STATIC_ASSERT(circular_buffer_trivial_destroy<std::allocator<int> >::value);
BOOST_STATIC_ASSERT(circular_buffer_trivial_destroy<circular_buffer_default_allocator<int>::type>::value);
BOOST_STATIC_ASSERT(!circular_buffer_trivial_destroy<counting_allocator<int> >::value);
BOOST_STATIC_ASSERT(circular_buffer_trivial_destroy<opt_in_allocator<int> >::value);

// Count the allocator's destroy() calls for erase_begin(), erase_end(), resize(), rresize(), clear() and the
// destructor. When
// "skipped" is true they take the constant-time path, which does not call destroy(), except in debug mode, which
// always destroys each element.
template <class T, class Alloc>
void check_allocator_destroy(bool skipped) {
    const bool fast = skipped && !BOOST_CB_ENABLE_DEBUG;
    g_constructs = g_destroys = 0;
    {
        circular_buffer<T, Alloc> cb(8);
        for (int i = 0; i < 8; ++i)
            cb.push_back(T(i));
        BOOST_TEST_EQ(g_constructs, 8);

        int before = g_destroys;
        cb.erase_begin(2);
        BOOST_TEST_EQ(g_destroys - before, fast ? 0 : 2);

        before = g_destroys;
        cb.erase_end(1);
        BOOST_TEST_EQ(g_destroys - before, fast ? 0 : 1);

        before = g_destroys;
        cb.resize(4);
        BOOST_TEST_EQ(g_destroys - before, fast ? 0 : 1);

        before = g_destroys;
        cb.rresize(3);
        BOOST_TEST_EQ(g_destroys - before, fast ? 0 : 1);

        before = g_destroys;
        cb.pop_front(); // Always destroys the element.
        BOOST_TEST_EQ(g_destroys - before, 1);

        before = g_destroys;
        cb.clear();
        BOOST_TEST_EQ(g_destroys - before, fast ? 0 : 2);

        for (int i = 0; i < 3; ++i)
            cb.push_back(T(i));
    }
    BOOST_TEST_EQ(g_destroys, fast ? 1 : g_constructs); // Destructor: 3 more, unless skipped.
}

// Every element constructed through the allocator is destroyed through it.
template <class T, class Alloc>
void check_space_optimized_allocator_destroy() {
    g_constructs = g_destroys = 0;
    {
        circular_buffer_space_optimized<T, Alloc> cb(8);
        for (int i = 0; i < 12; ++i)
            cb.push_back(T(i));
        cb.erase(cb.begin(), cb.begin() + 2);
        cb.erase(cb.end() - 1, cb.end());
        cb.clear();
        for (int i = 0; i < 3; ++i)
            cb.push_back(T(i));
    }
    BOOST_TEST(g_constructs > 0);
    BOOST_TEST_EQ(g_constructs, g_destroys);
}

void allocator_destroy_test() {
#if !defined(BOOST_NO_CXX11_ALLOCATOR) && !defined(BOOST_NO_CXX11_VARIADIC_TEMPLATES) && \
    !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
    // A custom allocator sees every destroy, even for trivially destructible types.
    check_allocator_destroy<int, counting_allocator<int> >(false);
    check_allocator_destroy<MyDefaultConstructible, counting_allocator<MyDefaultConstructible> >(false);
    check_space_optimized_allocator_destroy<int, counting_allocator<int> >();
    check_space_optimized_allocator_destroy<MyDefaultConstructible, counting_allocator<MyDefaultConstructible> >();

    // An opted-in allocator skips destroy() for trivially destructible types only.
    check_allocator_destroy<int, opt_in_allocator<int> >(true);
    check_allocator_destroy<MyDefaultConstructible, opt_in_allocator<MyDefaultConstructible> >(true);
    check_allocator_destroy<MyInteger, opt_in_allocator<MyInteger> >(false);
#endif
}

// test main
int main()
{
    erase_begin_test();
    erase_end_test();
    shrink_test();
#if !defined(BOOST_NO_CXX11_ALLOCATOR)
    shrink_allocator_test();
#endif
    clear_test();
    allocator_destroy_test();
    return boost::report_errors();
}

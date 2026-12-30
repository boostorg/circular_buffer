// Header file for the test of the circular buffer library.

// Copyright (c) 2003-2008 Jan Gaspar

// Use, modification, and distribution is subject to the Boost Software
// License, Version 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#if !defined(BOOST_CIRCULAR_BUFFER_TEST_HPP)
#define BOOST_CIRCULAR_BUFFER_TEST_HPP

#if defined(_MSC_VER) && _MSC_VER >= 1200
    #pragma once
#endif

#define BOOST_CB_TEST

#include <boost/circular_buffer.hpp>
#include <boost/core/lightweight_test.hpp>
#include <cstddef>
#include <iterator>
#include <memory>
#include <numeric>
#include <vector>
#if !defined(BOOST_NO_EXCEPTIONS)
    #include <exception>
#endif

// Integer (substitute for int) - more appropriate for testing
class MyInteger {
private:
    int* m_pValue;
    static int ms_exception_trigger;
    void check_exception() {
        if (ms_exception_trigger > 0) {
            if (--ms_exception_trigger == 0) {
                delete m_pValue;
                m_pValue = 0;
#if !defined(BOOST_NO_EXCEPTIONS)
                throw std::exception();
#endif
            }
        }
    }
public:
    MyInteger() : m_pValue(new int(0)) { check_exception(); }
    MyInteger(int i) : m_pValue(new int(i)) { check_exception(); }
    MyInteger(const MyInteger& src) : m_pValue(new int(src)) { check_exception(); }
    ~MyInteger() { delete m_pValue; }
    MyInteger& operator = (const MyInteger& src) {
        if (this == &src)
            return *this;
        check_exception();
        delete m_pValue;
        m_pValue = new int(src);
        return *this;
    }
    operator int () const { return *m_pValue; }
    static void set_exception_trigger(int n) { ms_exception_trigger = n; }
};

// Integer which counts its live instances, and records the destruction of an object that was never
// constructed or was already destroyed. Like MyInteger, every constructor and the assignment operator
// throw when the exception trigger counts down to zero.
class CheckedInteger {
public:
    CheckedInteger(int i = 0) : m_value(i) { constructed(); }
    CheckedInteger(const CheckedInteger& src) : m_value(src.m_value) { constructed(); }
    ~CheckedInteger() {
        if (m_magic == constructed_magic)
            --live();
        else
            ++bad_destructions();
        m_magic = destroyed_magic;
    }
    CheckedInteger& operator = (const CheckedInteger& src) {
        check_exception();
        m_value = src.m_value;
        return *this;
    }
    operator int () const { return m_value; }
    bool is_constructed() const { return m_magic == constructed_magic; }
    static void set_exception_trigger(int n) { trigger() = n; }
    static int& live() { static int n = 0; return n; }
    static int& bad_destructions() { static int n = 0; return n; }
private:
    enum { constructed_magic = 0x1C0FFEE, destroyed_magic = 0xDEAD };
    static int& trigger() { static int n = 0; return n; }
    static void check_exception() {
        if (trigger() > 0 && --trigger() == 0) {
#if !defined(BOOST_NO_EXCEPTIONS)
            throw std::exception();
#endif
        }
    }
    // Mark the object as constructed only once nothing can throw.
    void constructed() {
        check_exception();
        m_magic = constructed_magic;
        ++live();
    }
    int m_magic;
    int m_value;
};

// Total bytes allocated and not yet deallocated by all counting_allocators. Deallocating with a different
// size from the allocation also leaves it nonzero.
inline long& outstanding_allocation() { static long n = 0; return n; }

// Allocator which keeps outstanding_allocation() up to date.
template <class T>
class counting_allocator : public std::allocator<T> {
public:
    typedef T value_type;
    template <class U>
    struct rebind {
        typedef counting_allocator<U> other;
    };
    counting_allocator() {}
    template <class U>
    counting_allocator(const counting_allocator<U>&) {}
    T* allocate(std::size_t n) {
        T* p = std::allocator<T>::allocate(n);
        outstanding_allocation() += static_cast<long>(n * sizeof(T));
        return p;
    }
    void deallocate(T* p, std::size_t n) {
        outstanding_allocation() -= static_cast<long>(n * sizeof(T));
        std::allocator<T>::deallocate(p, n);
    }
};

// default constructible class
class MyDefaultConstructible
{
public:
    MyDefaultConstructible() : m_n(1) {}
    MyDefaultConstructible(int n) : m_n(n) {}
    int m_n;
};

// class counting instances of self
class InstanceCounter {
public:
    InstanceCounter() { increment(); }
    InstanceCounter(const InstanceCounter& y) { y.increment(); }
    InstanceCounter& operator=(const InstanceCounter& y) {
        decrement();
        y.increment();
        return *this;
    }
    ~InstanceCounter() { decrement(); }
    static int count() { return ms_count; }
private:
    void increment() const { ++ms_count; }
    void decrement() const { --ms_count; }
    static int ms_count;
};

// dummy class suitable for iterator referencing test
class Dummy {
public:
    enum DummyEnum {
        eVar,
        eFnc,
        eConst,
        eVirtual
    };
    Dummy() : m_n(eVar) {}
    virtual ~Dummy() {}
    DummyEnum fnc() { return eFnc; }
    DummyEnum const_fnc() const { return eConst; }
    virtual DummyEnum virtual_fnc() { return eVirtual; }
    DummyEnum m_n;
};

// simulator of an input iterator
struct MyInputIterator {
    typedef std::vector<int>::iterator vector_iterator;
    typedef std::input_iterator_tag iterator_category;
    typedef int value_type;
    typedef int* pointer;
    typedef int& reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    explicit MyInputIterator(const vector_iterator& it) : m_it(it) {}

    // Default assignment operator

    reference operator * () const { return *m_it; }
    pointer operator -> () const { return &(operator*()); }
    MyInputIterator& operator ++ () {
        ++m_it;
        return *this;
    }
    MyInputIterator operator ++ (int) {
        MyInputIterator tmp = *this;
        ++*this;
        return tmp;
    }
    bool operator == (const MyInputIterator& it) const { return m_it == it.m_it; }
    bool operator != (const MyInputIterator& it) const { return m_it != it.m_it; }
private:
    vector_iterator m_it;
};

#if defined(BOOST_NO_TEMPLATE_PARTIAL_SPECIALIZATION) && !defined(BOOST_MSVC_STD_ITERATOR)

inline std::input_iterator_tag iterator_category(const MyInputIterator&) {
    return std::input_iterator_tag();
}
inline int* value_type(const MyInputIterator&) { return 0; }
inline ptrdiff_t* distance_type(const MyInputIterator&) { return 0; }

#endif // #if defined(BOOST_NO_TEMPLATE_PARTIAL_SPECIALIZATION) && !defined(BOOST_MSVC_STD_ITERATOR)

using namespace boost;
using namespace std;

#endif // #if !defined(BOOST_CIRCULAR_BUFFER_TEST_HPP)

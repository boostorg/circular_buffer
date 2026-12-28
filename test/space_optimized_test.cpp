// Test of the space optimized adaptor of the circular buffer.

// Copyright (c) 2003-2008 Jan Gaspar

// Use, modification, and distribution is subject to the Boost Software
// License, Version 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

// Include the adaptor header first to check that it is self-contained.
#define BOOST_CB_TEST
#include <boost/circular_buffer/space_optimized.hpp>
#include "test.hpp"

#define CB_CONTAINER circular_buffer_space_optimized

#include "common.ipp"

typedef circular_buffer_space_optimized<MyInteger> cb_space_optimized;
typedef cb_space_optimized::capacity_type capacity_ctrl;

// min_capacity test (it is useful to use a debug tool)
void min_capacity_test() {

    vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.push_back(5);

    cb_space_optimized cb1(capacity_ctrl(10, 10));
    cb_space_optimized cb2(capacity_ctrl(10, 5), 1);
    cb_space_optimized cb3(capacity_ctrl(20, 10), v.begin(), v.end());

    BOOST_TEST(cb1.size() == 0);
    BOOST_TEST(cb1.capacity().capacity() == 10);
    BOOST_TEST(cb1.capacity().min_capacity() == 10);
    BOOST_TEST(cb2[0] == 1);
    BOOST_TEST(cb2.size() == 10);
    BOOST_TEST(cb2.capacity() == 10);
    BOOST_TEST(cb2.capacity().min_capacity() == 5);
    BOOST_TEST(cb3[0] == 1);
    BOOST_TEST(cb3.size() == 5);
    BOOST_TEST(cb3.capacity() == 20);
    BOOST_TEST(cb3.capacity().min_capacity() == 10);
    BOOST_TEST(cb1.capacity().min_capacity() <= cb1.internal_capacity());
    BOOST_TEST(cb2.capacity().min_capacity() <= cb2.internal_capacity());
    BOOST_TEST(cb3.capacity().min_capacity() <= cb3.internal_capacity());

    cb2.erase(cb2.begin() + 2, cb2.end());

    BOOST_TEST(cb2.size() == 2);
    BOOST_TEST(cb2.capacity().min_capacity() <= cb2.internal_capacity());

    cb2.clear();
    cb3.clear();

    BOOST_TEST(cb2.empty());
    BOOST_TEST(cb3.empty());
    BOOST_TEST(cb2.capacity().min_capacity() <= cb2.internal_capacity());
    BOOST_TEST(cb3.capacity().min_capacity() <= cb3.internal_capacity());
}

void capacity_control_test() {

    circular_buffer_space_optimized<int>::capacity_type c1 = 10;
    circular_buffer_space_optimized<int>::capacity_type c2 =
    circular_buffer_space_optimized<int>::capacity_type(20, 5);
    circular_buffer_space_optimized<int>::capacity_type c3 = c2;

    BOOST_TEST(c1.capacity() == 10);
    BOOST_TEST(c1.min_capacity() == 0);
    BOOST_TEST(c2.capacity() == 20);
    BOOST_TEST(c2.min_capacity() == 5);
    BOOST_TEST(c3.capacity() == 20);
    BOOST_TEST(c3.min_capacity() == 5);

    c1 = c2;

    BOOST_TEST(c1.capacity() == 20);
    BOOST_TEST(c1.min_capacity() == 5);
}

void set_capacity_exception_safety_test() {
#if !defined(BOOST_NO_EXCEPTIONS)
    const capacity_ctrl targets[] = { capacity_ctrl(20, 16), capacity_ctrl(3, 3) }; // grow, shrink

    for (int i = 0; i < 2; ++i) {
        for (int reversed = 0; reversed < 2; ++reversed) {
            cb_space_optimized cb(capacity_ctrl(10, 0));
            for (int j = 1; j <= 6; ++j)
                cb.push_back(j);

            MyInteger::set_exception_trigger(3); // the third copy throws
            if (reversed)
                BOOST_TEST_THROWS(cb.rset_capacity(targets[i]), std::exception);
            else
                BOOST_TEST_THROWS(cb.set_capacity(targets[i]), std::exception);
            MyInteger::set_exception_trigger(0);

            // Strong guarantee: nothing has changed.
            BOOST_TEST_EQ(cb.capacity().capacity(), 10u);
            BOOST_TEST_EQ(cb.capacity().min_capacity(), 0u);
            BOOST_TEST_EQ(cb.size(), 6u);
            BOOST_TEST_EQ(cb.front(), 1);
            BOOST_TEST_EQ(cb.back(), 6);

            // The container is still usable.
            cb.push_back(7);
            BOOST_TEST_EQ(cb.size(), 7u);
            BOOST_TEST_EQ(cb.reserve(), 3u);
        }
    }
#endif // #if !defined(BOOST_NO_EXCEPTIONS)
}

void specific_constructors_test() {

    cb_space_optimized cb1;
    BOOST_TEST(cb1.capacity() == 0);
    BOOST_TEST(cb1.capacity().min_capacity() == 0);
    BOOST_TEST(cb1.internal_capacity() == 0);
    BOOST_TEST(cb1.size() == 0);

    cb1.push_back(1);
    cb1.push_back(2);
    cb1.push_back(3);

    BOOST_TEST(cb1.size() == 0);
    BOOST_TEST(cb1.capacity() == 0);

    vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    cb_space_optimized cb2(v.begin(), v.end());

    BOOST_TEST(cb2.capacity() == 3);
    BOOST_TEST(cb2.capacity().min_capacity() == 0);
    BOOST_TEST(cb2.size() == 3);
}

void shrink_to_fit_test() {

    cb_space_optimized cb(1000);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);

    BOOST_TEST(cb.size() == 3);
    BOOST_TEST(cb.capacity() == 1000);

    size_t internal_capacity = cb.internal_capacity();
    cb_space_optimized(cb).swap(cb);

    BOOST_TEST(cb.size() == 3);
    BOOST_TEST(cb.capacity() == 1000);
    BOOST_TEST(internal_capacity >= cb.internal_capacity());
}

void iterator_invalidation_test() {

#if BOOST_CB_ENABLE_DEBUG

    cb_space_optimized cb1(10, 1);
    cb1.push_back(2);
    cb1.push_back(3);
    cb1.push_back(4);
    cb_space_optimized::iterator it1 = cb1.end();
    cb_space_optimized::const_iterator it2 = cb1.begin();
    cb_space_optimized::iterator it3 = cb1.begin() + 6;

    cb1.set_capacity(10);
    BOOST_TEST(it1.is_valid(&cb1));
    BOOST_TEST(!it2.is_valid(&cb1));
    BOOST_TEST(!it3.is_valid(&cb1));

    it1 = cb1.end();
    it2 = cb1.begin();
    it3 = cb1.begin() + 6;
    cb1.rset_capacity(10);
    BOOST_TEST(it1.is_valid(&cb1));
    BOOST_TEST(!it2.is_valid(&cb1));
    BOOST_TEST(!it3.is_valid(&cb1));

    it1 = cb1.end();
    it2 = cb1.begin();
    it3 = cb1.begin() + 6;
    cb1.resize(10);
    BOOST_TEST(it1.is_valid(&cb1));
    BOOST_TEST(!it2.is_valid(&cb1));
    BOOST_TEST(!it3.is_valid(&cb1));

    it1 = cb1.end();
    it2 = cb1.begin();
    it3 = cb1.begin() + 6;
    cb1.rresize(10);
    BOOST_TEST(it1.is_valid(&cb1));
    BOOST_TEST(!it2.is_valid(&cb1));
    BOOST_TEST(!it3.is_valid(&cb1));

    {
        cb_space_optimized cb2(10, 1);
        cb2.push_back(2);
        cb2.push_back(3);
        cb2.push_back(4);
        it1 = cb2.end();
        it2 = cb2.begin();
        it3 = cb2.begin() + 6;
    }
    BOOST_TEST(!it1.is_valid(&cb1));
    BOOST_TEST(!it2.is_valid(&cb1));
    BOOST_TEST(!it3.is_valid(&cb1));

#endif // #if BOOST_CB_ENABLE_DEBUG
}

// test main
int main()
{
    run_common_tests();
    min_capacity_test();
    capacity_control_test();
    set_capacity_exception_safety_test();
    specific_constructors_test();
    shrink_to_fit_test();
    iterator_invalidation_test();
    return boost::report_errors();
}

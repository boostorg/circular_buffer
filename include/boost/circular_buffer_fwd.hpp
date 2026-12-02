// Forward declaration of the circular buffer and its adaptor.

// Copyright (c) 2003-2008 Jan Gaspar

// Use, modification, and distribution is subject to the Boost Software
// License, Version 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

//  See www.boost.org/libs/circular_buffer for documentation.

#if !defined(BOOST_CIRCULAR_BUFFER_FWD_HPP)
#define BOOST_CIRCULAR_BUFFER_FWD_HPP

#if defined(_MSC_VER)
    #pragma once
#endif

#include <boost/config.hpp>
#include <boost/type_traits/integral_constant.hpp>
#include <boost/type_traits/is_same.hpp>
#if !defined(BOOST_NO_STD_ALLOCATOR)
    #include <memory>
#else
    #include <vector>
#endif

namespace boost {

#if !defined(BOOST_NO_STD_ALLOCATOR)
    #define BOOST_CB_DEFAULT_ALLOCATOR(T) std::allocator<T>
#else
    #define BOOST_CB_DEFAULT_ALLOCATOR(T) BOOST_DEDUCED_TYPENAME std::vector<T>::allocator_type
#endif

//! The default allocator of <code>circular_buffer</code> and <code>circular_buffer_space_optimized</code>.
template <class T>
struct circular_buffer_default_allocator {
    //! The allocator used for elements of type <code>T</code> when none is specified.
    typedef BOOST_CB_DEFAULT_ALLOCATOR(T) type;
};

#undef BOOST_CB_DEFAULT_ALLOCATOR

//! Whether elements with a trivial destructor can be erased without calling the allocator's <code>destroy()</code>.
/*!
    When this is <code>true</code> and the stored type has a trivial destructor, <code>erase_begin()</code>,
    <code>erase_end()</code>, <code>clear()</code> and the destructor of <code>circular_buffer</code> run in constant
    time and do not call <code>destroy()</code> on the allocator for the erased elements. Otherwise each element is
    destroyed through the allocator and these operations are linear.

    It is <code>true</code> only for the default allocator, whose <code>destroy()</code> does nothing more than call
    the destructor. Specialize it to derive from <code>boost::true_type</code> for an allocator that does not need
    <code>destroy()</code> calls for elements with a trivial destructor:
    \code
    namespace boost {
    template <class T>
    struct circular_buffer_trivial_destroy<MyAllocator<T> > : true_type {};
    }
    \endcode
*/
template <class Alloc>
struct circular_buffer_trivial_destroy
    : is_same<Alloc,
          BOOST_DEDUCED_TYPENAME circular_buffer_default_allocator<BOOST_DEDUCED_TYPENAME Alloc::value_type>::type> {};

template <class T, class Alloc = BOOST_DEDUCED_TYPENAME circular_buffer_default_allocator<T>::type>
class circular_buffer;

template <class T, class Alloc = BOOST_DEDUCED_TYPENAME circular_buffer_default_allocator<T>::type>
class circular_buffer_space_optimized;

} // namespace boost

#endif // #if !defined(BOOST_CIRCULAR_BUFFER_FWD_HPP)

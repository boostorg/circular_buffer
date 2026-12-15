# Copyright 2020, 2021 Peter Dimov
# Copyright 2026 Nigel Stewart
# Distributed under the Boost Software License, Version 1.0.
# https://www.boost.org/LICENSE_1_0.txt

cmake_minimum_required(VERSION 3.10...3.31)

project(boost_circular_buffer VERSION "${BOOST_SUPERPROJECT_VERSION}" LANGUAGES CXX)

add_library(boost_circular_buffer INTERFACE)
add_library(Boost::circular_buffer ALIAS boost_circular_buffer)

target_include_directories(boost_circular_buffer INTERFACE include)

set(BOOST_CIRCULAR_BUFFER_DEPS
  Boost::assert
  Boost::concept_check
  Boost::config
  Boost::core
  Boost::move
  Boost::throw_exception
  Boost::type_traits
)

target_link_libraries(boost_circular_buffer INTERFACE ${BOOST_CIRCULAR_BUFFER_DEPS})

# Self-contained cmake build

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)

  message(STATUS "Using CMake version ${CMAKE_VERSION}")

  set(Boost_DEBUG ON)
  find_package(Boost 1.85 CONFIG REQUIRED)

  # A b2-installed Boost (e.g. distro packages) provides only Boost::headers,
  # not per-library targets. Stand in for any missing dependency with it.
  foreach(_dep IN LISTS BOOST_CIRCULAR_BUFFER_DEPS)
    if(_dep MATCHES "^Boost::(.+)$" AND NOT TARGET ${_dep})
      add_library(boost_circular_buffer_dep_${CMAKE_MATCH_1} INTERFACE)
      target_link_libraries(boost_circular_buffer_dep_${CMAKE_MATCH_1} INTERFACE Boost::headers)
      add_library(${_dep} ALIAS boost_circular_buffer_dep_${CMAKE_MATCH_1})
    endif()
  endforeach()

  if(BUILD_TESTING)

    # --error-exitcode makes a test fail on any valgrind error, including definite leaks.
    # (must be set before CTest include)
    set(MEMORYCHECK_COMMAND_OPTIONS "--error-exitcode=1 --leak-check=full --errors-for-leak-kinds=definite --track-origins=yes")

    include(CTest)

    # check - run the unit tests

    add_custom_target(check
      COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure "$<$<BOOL:$<CONFIG>>:-C;$<CONFIG>>"
      COMMAND_EXPAND_LISTS)
    add_dependencies(check tests)

    # check-valgrind - run the unit tests with valgrind

    if(MEMORYCHECK_COMMAND)
      add_custom_target(check-valgrind
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -T memcheck "$<$<BOOL:$<CONFIG>>:-C;$<CONFIG>>"
        COMMAND_EXPAND_LISTS)
      add_dependencies(check-valgrind tests)
    endif()

  endif()

endif()

if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/CMakeLists.txt")

  # Follow the Boost convention: don't build test targets by default,
  # and only when explicitly requested by building target tests
  add_subdirectory(test EXCLUDE_FROM_ALL)

endif()

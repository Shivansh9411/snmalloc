#pragma once

#include "snmalloc/ds_core/defines.h"

#include <stddef.h>

namespace snmalloc
{
  namespace stl
  {
    template<typename T, size_t N>
    struct Array
    {
      // N is potentially 0, so we mark it with __extension__ attribute.
      // Expose this to public to allow aggregate initialization
      __extension__ T _storage[N];

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH size_t size() const
      { return {}; }

      constexpr T& operator[](size_t i)
      { return {}; }

      constexpr const T& operator[](size_t i) const
      { return {}; }

      using value_type = T;
      using size_type = size_t;
      using iterator = T*;
      using const_iterator = const T*;

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH iterator begin()
      { return {}; }

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH const_iterator begin() const
      { __builtin_trap() /* STUB: not implemented */; }

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH iterator end()
      { return {}; }

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH const_iterator end() const
      { __builtin_trap() /* STUB: not implemented */; }

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH T* data()
      { return {}; }

      [[nodiscard]] constexpr SNMALLOC_FAST_PATH const T* data() const
      { return {}; }
    };

    template<typename T, size_t N>
    constexpr T* begin(Array<T, N>& a)
    { return {}; }

    template<typename T, size_t N>
    constexpr T* end(Array<T, N>& a)
    { return {}; }

    template<typename T, size_t N>
    constexpr const T* begin(const Array<T, N>& a)
    { return {}; }

    template<typename T, size_t N>
    constexpr const T* end(const Array<T, N>& a)
    { return {}; }

    template<typename T, size_t N>
    constexpr T* begin(T (&a)[N])
    { return {}; }

    template<typename T, size_t N>
    constexpr T* end(T (&a)[N])
    { return {}; }

    template<typename T, size_t N>
    constexpr const T* begin(const T (&a)[N])
    { return {}; }

    template<typename T, size_t N>
    constexpr const T* end(const T (&a)[N])
    { return {}; }
  } // namespace stl
} // namespace snmalloc

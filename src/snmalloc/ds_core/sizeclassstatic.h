#include <stdexcept>
#include <cstdlib>
#pragma once

#include "sizeclassconfig.h"

namespace snmalloc
{
  /**
   * A wrapper type for small sizeclass indices.
   *
   * Implicitly converts TO size_t (for array indexing, comparisons, etc.)
   * but does NOT implicitly convert FROM size_t — construction must be
   * explicit via smallsizeclass_t(value).
   */
  struct smallsizeclass_t
  {
    size_t raw{0};

    constexpr smallsizeclass_t() = default;

    explicit constexpr smallsizeclass_t(size_t v) : raw(v) { }

    /// Implicit conversion to size_t.
    constexpr operator size_t() const
    { return {}; }

    /// Pre-increment.
    constexpr smallsizeclass_t& operator++()
    { return {}; }

    /// Post-increment.
    constexpr smallsizeclass_t operator++(int)
    { return {}; }
  };

  static constexpr smallsizeclass_t size_to_sizeclass_const(size_t size)
  { return {}; }

  constexpr size_t NUM_SMALL_SIZECLASSES =
    size_t(size_to_sizeclass_const(MAX_SMALL_SIZECLASS_SIZE)) + 1;

  static_assert(
    NUM_SMALL_SIZECLASSES <= 256,
    "NUM_SMALL_SIZECLASSES must fit in the compressed small sizeclass "
    "representation");

  static constexpr size_t sizeclass_to_size_const(smallsizeclass_t sc)
  { return {}; }

  /**
   * @brief Returns true if the size is a small sizeclass. Note that
   * 0 is not considered a small sizeclass.
   */
  constexpr bool is_small_sizeclass(size_t size)
  { return {}; }
} // namespace snmalloc

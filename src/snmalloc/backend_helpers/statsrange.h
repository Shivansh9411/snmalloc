#include <stdexcept>
#include <cstdlib>
#pragma once

#include "empty_range.h"
#include "range_helpers.h"
#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  /**
   * Used to measure memory usage.
   */
  struct StatsRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public ContainsParent<ParentRange>
    {
      using ContainsParent<ParentRange>::parent;

      static inline stl::Atomic<size_t> current_usage{};
      static inline stl::Atomic<size_t> peak_usage{};

    public:
      static constexpr bool Aligned = ParentRange::Aligned;

      static constexpr bool ConcurrencySafe = ParentRange::ConcurrencySafe;

      using ChunkBounds = typename ParentRange::ChunkBounds;

      constexpr Type() = default;

      CapPtr<void, ChunkBounds> alloc_range(size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}

      void dealloc_range(CapPtr<void, ChunkBounds> base, size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}

      size_t get_current_usage()
      {
    __builtin_trap() /* STUB: not implemented */;
}

      size_t get_peak_usage()
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };
  };

  template<typename StatsR1, typename StatsR2>
  class StatsCombiner
  {
    StatsR1 r1{};
    StatsR2 r2{};

  public:
    size_t get_current_usage()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    size_t get_peak_usage()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

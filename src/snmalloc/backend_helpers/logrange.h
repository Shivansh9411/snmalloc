#include <stdexcept>
#include <cstdlib>
#pragma once

#include "empty_range.h"
#include "range_helpers.h"

namespace snmalloc
{
  /**
   * RangeName is an integer to specify which range is being logged. Strings can
   * be used as template parameters.
   *
   * ParentRange is what the range is logging calls to.
   */
  template<size_t RangeName>
  struct LogRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public ContainsParent<ParentRange>
    {
      using ContainsParent<ParentRange>::parent;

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
    };
  };
} // namespace snmalloc

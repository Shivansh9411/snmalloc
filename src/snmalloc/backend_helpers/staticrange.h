#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds/ds.h"
#include "empty_range.h"

namespace snmalloc
{
  /**
   * Makes the supplied ParentRange into a global variable.
   */
  struct StaticRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public StaticParent<ParentRange>
    {
      using StaticParent<ParentRange>::parent;

    public:
      static constexpr bool Aligned = ParentRange::Aligned;

      static_assert(
        ParentRange::ConcurrencySafe,
        "StaticRange requires a concurrency safe parent.");

      static constexpr bool ConcurrencySafe = true;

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

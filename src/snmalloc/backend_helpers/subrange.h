#include <stdexcept>
#include <cstdlib>
#pragma once
#include "../mem/mem.h"
#include "empty_range.h"

namespace snmalloc
{
  /**
   * Creates an area inside a large allocation that is larger by
   * 2^RATIO_BITS.  Will not return a the block at the start or
   * the end of the large allocation.
   */
  template<typename PAL, size_t RATIO_BITS>
  struct SubRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public ContainsParent<ParentRange>
    {
      using ContainsParent<ParentRange>::parent;

    public:
      constexpr Type() = default;

      static constexpr bool Aligned = ParentRange::Aligned;

      static constexpr bool ConcurrencySafe = ParentRange::ConcurrencySafe;

      using ChunkBounds = typename ParentRange::ChunkBounds;

      CapPtr<void, ChunkBounds> alloc_range(size_t sub_size)
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };
  };
} // namespace snmalloc

#include <stdexcept>
#include <cstdlib>
#pragma once
#include "../pal/pal.h"

namespace snmalloc
{
  template<SNMALLOC_CONCEPT(IsPAL) PAL>
  class PalRange
  {
  public:
    static constexpr bool Aligned = pal_supports<AlignedAllocation, PAL>;

    // Note we have always assumed the Pals to provide a concurrency safe
    // API.  If in the future this changes, then this would
    // need to be changed.
    static constexpr bool ConcurrencySafe = true;

    using ChunkBounds = capptr::bounds::Arena;

    constexpr PalRange() = default;

    capptr::Arena<void> alloc_range(size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

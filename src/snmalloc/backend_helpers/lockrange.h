#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds/ds.h"
#include "empty_range.h"

namespace snmalloc
{
  /**
   * Protect the ParentRange with a spin lock.
   *
   * Accesses via the ancestor() mechanism will bypass the lock and so
   * should be used only where the resulting data races are acceptable.
   */
  struct LockRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public ContainsParent<ParentRange>
    {
      using ContainsParent<ParentRange>::parent;

      /**
       * This is infrequently used code, a spin lock simplifies the code
       * considerably, and should never be on the fast path.
       */
      CombiningLock spin_lock{};

    public:
      static constexpr bool Aligned = ParentRange::Aligned;

      using ChunkBounds = typename ParentRange::ChunkBounds;

      static constexpr bool ConcurrencySafe = true;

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

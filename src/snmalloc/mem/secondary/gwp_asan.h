#include <stdexcept>
#include <cstdlib>
#pragma once

#include "gwp_asan/guarded_pool_allocator.h"
#include "snmalloc/ds/sizeclasstable.h"
#include "snmalloc/ds_core/defines.h"
#if defined(SNMALLOC_BACKTRACE_HEADER)
#  include SNMALLOC_BACKTRACE_HEADER
#endif

namespace snmalloc
{
  class GwpAsanSecondaryAllocator
  {
    static inline gwp_asan::GuardedPoolAllocator singleton;
    static inline size_t max_allocation_size;

  public:
    static constexpr inline bool pass_through = false;

    static void initialize() noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    // Use thunk to avoid extra computation when allocation decision can be made
    // before size and alignment are computed.
    template<class SizeAlign>
    SNMALLOC_FAST_PATH static void* allocate(SizeAlign&& getter)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_FAST_PATH
    static void deallocate(void* pointer)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_FAST_PATH
    static size_t alloc_size(const void* pointer)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

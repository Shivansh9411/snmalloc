#include <stdexcept>
#include <cstdlib>
#pragma once

#include "snmalloc/ds_core/defines.h"
#include "snmalloc/mitigations/mitigations.h"

#include <stddef.h>

namespace snmalloc
{
  class DefaultSecondaryAllocator
  {
  public:
    // This flag is used to turn off checks on fast paths if the secondary
    // allocator does not own the memory at all.
    static constexpr inline bool pass_through = true;

    SNMALLOC_FAST_PATH
    static void initialize() {
    __builtin_trap() /* STUB: not implemented */;
}

    template<class SizeAlign>
    SNMALLOC_FAST_PATH static void* allocate(SizeAlign&&)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_FAST_PATH
    static void deallocate(void* pointer)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_FAST_PATH
    static size_t alloc_size(const void*)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

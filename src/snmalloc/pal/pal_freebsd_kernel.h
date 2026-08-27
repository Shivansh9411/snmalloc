#pragma once

#include "../ds_core/ds_core.h"

#if defined(FreeBSD_KERNEL)
extern "C"
{
#  include <sys/vmem.h>
#  include <vm/vm.h>
#  include <vm/vm_extern.h>
#  include <vm/vm_kern.h>
#  include <vm/vm_object.h>
#  include <vm/vm_param.h>
}

namespace snmalloc
{
  class PALFreeBSDKernel
  {
    vm_offset_t get_vm_offset(uint_ptr_t p)
    { __builtin_trap() /* STUB: not implemented */; }

  public:
    /**
     * Bitmap of PalFeatures flags indicating the optional features that this
     * PAL supports.
     */
    static constexpr uint64_t pal_features = AlignedAllocation;

    /**
     * Report a message to console, followed by a newline.
     */
    static void message(const char* const str) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] void error(const char* const str)
    { __builtin_trap() /* STUB: not implemented */; }

    /// Notify platform that we will not be using these pages
    static void notify_not_using(void* p, size_t size)
    { __builtin_trap() /* STUB: not implemented */; }

    /// Notify platform that we will be using these pages
    template<ZeroMem zero_mem>
    static bool notify_using(void* p, size_t size)
    { __builtin_trap() /* STUB: not implemented */; }

    /// OS specific function for zeroing memory
    template<bool page_aligned = false>
    static void zero(void* p, size_t size)
    { __builtin_trap() /* STUB: not implemented */; }

    template<bool state_using>
    static void* reserve_aligned(size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }
  };
}
#endif

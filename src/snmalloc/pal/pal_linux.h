#include <stdexcept>
#include <cstdlib>
#pragma once

#if defined(__linux__)
#  include "../ds_core/ds_core.h"
#  include "pal_posix.h"
#  include "snmalloc/stl/array.h"

#  include <string.h>
#  include <sys/mman.h>
#  include <sys/prctl.h>
#  include <syscall.h>
// __has_include does not reliably determine if we actually have linux/random.h
// available
#  if defined(SNMALLOC_HAS_LINUX_RANDOM_H)
#    include <linux/random.h>
#  endif

#  if defined(SNMALLOC_HAS_LINUX_FUTEX_H)
#    include <linux/futex.h>
#  endif

#  include <stdio.h>

namespace snmalloc
{
  class PALLinux : public PALPOSIX<PALLinux>
  {
  public:
    /**
     * Bitmap of PalFeatures flags indicating the optional features that this
     * PAL supports.
     *
     * We always make sure that linux has entropy support.
     */
    static constexpr uint64_t pal_features = PALPOSIX::pal_features | Entropy |
      CoreDump
#  ifdef SNMALLOC_HAS_LINUX_FUTEX_H
      | WaitOnAddress
#  endif
      ;

    static constexpr size_t page_size =
      Aal::aal_name == PowerPC ? 0x10000 : PALPOSIX::page_size;

    /**
     * Linux requires an explicit no-reserve flag in `mmap` to guarantee lazy
     * commit if /proc/sys/vm/overcommit_memory is set to `heuristic` (0).
     *
     *   https://www.kernel.org/doc/html/latest/vm/overcommit-accounting.html
     */
    static constexpr int default_mmap_flags = MAP_NORESERVE;

    /**
     * MADV_FREE is only available since Linux 4.5.
     *
     * Fallback to MADV_DONTNEED on older kernels
     */
    static constexpr int madvise_free_flags =
#  if defined(MADV_FREE)
      MADV_FREE
#  else
      MADV_DONTNEED
#  endif
      ;

    static void* reserve(size_t size) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * OS specific function for zeroing memory.
     *
     * Linux implements an unusual interpretation of `MADV_DONTNEED`, which
     * immediately resets the pages to the zero state (rather than marking them
     * as sensible ones to swap out in high memory pressure).  We use this to
     * clear the underlying memory range.
     */
    template<bool page_aligned = false>
    static void zero(void* p, size_t size) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static void notify_not_using(void* p, size_t size) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Notify platform that these pages should be included in a core dump.
     */
    static void notify_do_dump(void* p, size_t size) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Notify platform that these pages should not be included in a core dump.
     */
    static void notify_do_not_dump(void* p, size_t size) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static uint64_t get_entropy64()
    {
    __builtin_trap() /* STUB: not implemented */;
}

#  ifdef SNMALLOC_HAS_LINUX_FUTEX_H
    using WaitingWord = int;

    template<class T>
    static void wait_on_address(stl::Atomic<T>& addr, T expected)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<class T>
    static void notify_one_on_address(stl::Atomic<T>& addr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<class T>
    static void notify_all_on_address(stl::Atomic<T>& addr)
    {
    __builtin_trap() /* STUB: not implemented */;
}
#  endif
  };
} // namespace snmalloc
#endif

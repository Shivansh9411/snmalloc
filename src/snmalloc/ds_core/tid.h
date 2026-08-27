#include <stdexcept>
#include <cstdlib>
#pragma once

#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  /**
   * @brief Get the an id for the current thread.
   *
   * @return the thread id, this should never be the default of
   * ThreadIdentity. Callers can assume it is a non-default value.
   *
   * Note, this is only for debug.  We should not assume that this is unique.
   */
  inline size_t debug_get_tid() noexcept
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc
#include <stdexcept>
#include <cstdlib>
#pragma once

#include "mitigations.h"

namespace snmalloc
{
  /*
   * Many of these tests come with an "or is null" branch that they'd need to
   * add if we did them up front.  Instead, defer them until we're past the
   * point where we know, from the pagemap, or by explicitly testing, that the
   * pointer under test is not nullptr.
   */
  SNMALLOC_FAST_PATH_INLINE void dealloc_cheri_checks(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc
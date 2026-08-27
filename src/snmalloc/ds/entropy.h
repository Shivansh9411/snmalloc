#include <stdexcept>
#include <cstdlib>
#pragma once

#ifndef SNMALLOC_PLATFORM_HAS_GETENTROPY
#  include <random>
#endif

namespace snmalloc
{
  template<typename PAL>
  stl::enable_if_t<pal_supports<Entropy, PAL>, uint64_t> get_entropy64()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<typename PAL>
  stl::enable_if_t<!pal_supports<Entropy, PAL>, uint64_t> get_entropy64()
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc

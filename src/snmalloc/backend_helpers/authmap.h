#include <stdexcept>
#include <cstdlib>
#pragma once

#include "commonconfig.h"
#include "pagemapregisterrange.h"

namespace snmalloc
{
  /**
   * A dummy authmap that simply passes pointers through. For use on
   * non-StrictProvenance architectures.
   */
  struct DummyAuthmap
  {
    static SNMALLOC_FAST_PATH void init() {
    __builtin_trap() /* STUB: not implemented */;
}

    static SNMALLOC_FAST_PATH bool register_range(capptr::Arena<void>, size_t)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<bool potentially_out_of_range = false>
    static SNMALLOC_FAST_PATH capptr::Arena<void> amplify(capptr::Alloc<void> c)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Wrap a concrete Pagemap to store Arena pointers, and use these when
   * amplifying a pointer.
   */
  template<typename ConcreteMap>
  struct BasicAuthmap
  {
    static_assert(
      stl::is_same_v<capptr::Arena<void>, typename ConcreteMap::EntryType>,
      "BasicAuthmap's ConcreteMap must have capptr::Arena<void> element type!");

  private:
    SNMALLOC_REQUIRE_CONSTINIT
    static inline ConcreteMap concreteAuthmap;

  public:
    static SNMALLOC_FAST_PATH void init()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static SNMALLOC_FAST_PATH bool
    register_range(capptr::Arena<void> base, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<bool potentially_out_of_range = false>
    static SNMALLOC_FAST_PATH capptr::Arena<void> amplify(capptr::Alloc<void> c)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Pick between the two above implementations based on StrictProvenance
   */
  template<typename CA>
  using DefaultAuthmap = stl::conditional_t<
    aal_supports<StrictProvenance>,
    BasicAuthmap<CA>,
    DummyAuthmap>;

} // namespace snmalloc

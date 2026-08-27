#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds_core/ds_core.h"
#include "aba.h"

namespace snmalloc
{
  template<class T, Construction c = RequiresInit>
  class MPMCStack
  {
    using ABAT = ABA<T, c>;

  private:
    alignas(CACHELINE_SIZE) ABAT stack;

#ifdef SNMALLOC_THREAD_SANITIZER_ENABLED
    __attribute__((no_sanitize("thread"))) static T*
    racy_read(stl::Atomic<T*>& ptr)
    {
      // reinterpret_cast is required as TSAN still instruments
      // stl::Atomic operations, even if you disable TSAN on
      // the function.
      return *reinterpret_cast<T**>(&ptr);
    }
#else
    static T* racy_read(stl::Atomic<T*>& ptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}
#endif

  public:
    constexpr MPMCStack() = default;

    void push(T* item)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    void push(T* first, T* last)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    T* pop()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    T* pop_all()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

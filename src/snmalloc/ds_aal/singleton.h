#include <stdexcept>
#include <cstdlib>
#pragma once

#include "prevent_fork.h"
#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  /*
   * In some use cases we need to run before any of the C++ runtime has been
   * initialised.  This singleton class is designed to not depend on the
   * runtime.
   */
  template<class Object, void init(Object*) noexcept>
  class Singleton
  {
    enum class State
    {
      Uninitialised,
      Initialising,
      Initialised
    };

    inline static stl::Atomic<State> initialised{State::Uninitialised};
    inline static Object obj;

  public:
    /**
     * If argument is non-null, then it is assigned the value
     * true, if this is the first call to get.
     * At most one call will be first.
     */
    inline SNMALLOC_SLOW_PATH static Object& get(bool* first = nullptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

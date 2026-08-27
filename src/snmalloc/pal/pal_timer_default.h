#include <stdexcept>
#include <cstdlib>

#pragma once

#include "pal_consts.h"
#include "pal_ds.h"

namespace snmalloc
{
  template<typename PalTime>
  class PalTimerDefaultImpl
  {
    inline static PalTimer timers{};

  public:
    static uint64_t time_in_ms()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static void register_timer(PalTimerObject* timer)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds_core/ds_core.h"

#include <stdint.h>

namespace snmalloc
{
  /**
   * This class will attempt to call the PAL every 50ms to check the time.
   * If the caller of check_tick, does so more frequently, it will attempt
   * to back-off to only query the time, every n calls to check_tick, where
   * `n` adapts to the current frequency of calling.
   *
   * The aim is to reduce the time spent querying the time as this might be
   * an expensive operation if time has been virtualised.
   */
  template<typename PAL>
  class Ticker
  {
    /**
     * Calls to check_tick required before the time is next queried
     */
    uint64_t count_down = 1;

    /**
     * Number of ticks next time we check the time.
     * That is,
     *    counted - count_down
     * Is how many ticks, since last_epoch_ms was updated.
     */
    uint64_t counted = 1;

    /**
     * Last time we queried the clock.
     */
    uint64_t last_query_ms = 0;

    /**
     * Slow path that actually queries clock and sets up
     * how many calls for the next time we hit the slow path.
     */
    template<typename T = void*>
    SNMALLOC_SLOW_PATH T check_tick_slow(T p = nullptr) noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    template<typename T = void*>
    SNMALLOC_FAST_PATH T check_tick(T p = nullptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

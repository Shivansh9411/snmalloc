#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds_core/ds_core.h"
#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  template<typename T>
  class PalList
  {
    /**
     * List of callbacks to notify
     */
    stl::Atomic<T*> elements{nullptr};

    static_assert(
      stl::is_same_v<decltype(T::pal_next), stl::Atomic<T*>>,
      "Required pal_next type.");

  public:
    /**
     * Add an element to the list
     */
    void add(T* element)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Applies function to all the elements of the list
     */
    template<typename F>
    void apply_all(F func)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * This struct is used to represent callbacks for notification from the
   * platform. It contains a next pointer as client is responsible for
   * allocation as we cannot assume an allocator at this point.
   */
  struct PalNotificationObject
  {
    stl::Atomic<PalNotificationObject*> pal_next = nullptr;

    void (*pal_notify)(PalNotificationObject* self);

    PalNotificationObject(void (*pal_notify)(PalNotificationObject* self))
    : pal_notify(pal_notify)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /***
   * Wrapper for managing notifications for PAL events
   */
  class PalNotifier
  {
    /**
     * List of callbacks to notify
     */
    PalList<PalNotificationObject> callbacks;

  public:
    /**
     * Register a callback object to be notified
     *
     * The object should never be deallocated by the client after calling
     * this.
     */
    void register_notification(PalNotificationObject* callback)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Calls the pal_notify of all the registered objects.
     */
    void notify_all()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  class PalTimerObject
  {
    friend class PalTimer;
    template<typename T>
    friend class PalList;

    stl::Atomic<PalTimerObject*> pal_next{nullptr};

    void (*pal_notify)(PalTimerObject* self);

    uint64_t last_run = 0;
    uint64_t repeat;

  public:
    PalTimerObject(void (*pal_notify)(PalTimerObject* self), uint64_t repeat)
    : pal_notify(pal_notify), repeat(repeat)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Simple mechanism for handling timers.
   *
   * Note: This is really designed for a very small number of timers,
   * and this design should be changed if that is no longer the case.
   */
  class PalTimer
  {
    /**
     * List of callbacks to notify
     */
    PalList<PalTimerObject> timers;

  public:
    /**
     * Register a callback to be called every repeat milliseconds.
     */
    void register_timer(PalTimerObject* timer)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    void check(uint64_t time_ms)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

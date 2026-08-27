#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds/ds.h"
#include "pooled.h"

namespace snmalloc
{
  /**
   * Pool of a particular type of object.
   *
   * This pool will never return objects to the OS.  It maintains a list of all
   * objects ever allocated that can be iterated (not concurrency safe).  Pooled
   * types can be acquired from the pool, and released back to the pool. This is
   * concurrency safe.
   *
   * This is used to bootstrap the allocation of allocators.
   */
  template<class T>
  class PoolState
  {
    template<
      typename TT,
      SNMALLOC_CONCEPT(Constructable<TT>) Construct,
      PoolState<TT>& get_state()>
    friend class Pool;

  private:
    // Queue of elements in not currently in use
    // Must hold lock to modify
    capptr::Alloc<T> front{nullptr};
    capptr::Alloc<T> back{nullptr};

    FlagWord lock{};
    capptr::Alloc<T> list{nullptr};

  public:
    constexpr PoolState() = default;
  };

  /**
   * Helper class used to instantiate a global PoolState.
   *
   * SingletonPoolState::pool is the default provider for the PoolState within
   * the Pool class.
   */
  template<typename T>
  class SingletonPoolState
  {
    static void make_pool(PoolState<T>*) noexcept {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    /**
     * Returns a reference for the global PoolState for the given type.
     * Also forces the initialization of the backend state, if needed.
     */
    SNMALLOC_FAST_PATH static PoolState<T>& pool()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * @brief Default construct helper for the pool. Just uses `new`.  This can't
   * be used by the allocator pool as it has not created memory yet.
   *
   * @tparam T
   */
  template<typename T>
  class DefaultConstruct
  {
  public:
    static capptr::Alloc<T> make()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Wrapper class to access a pool of a particular type of object.
   *
   * The third template argument is a method to retrieve the actual PoolState.
   *
   * For the pool of allocators, refer to the AllocPool alias defined in
   * corealloc.h.
   *
   * For a pool of another type, it is recommended to leave the
   * third template argument with its default value. The SingletonPoolState
   * class is used as a helper to provide a default PoolState management for
   * this use case.
   */
  template<
    typename T,
    SNMALLOC_CONCEPT(Constructable<T>) ConstructT = DefaultConstruct<T>,
    PoolState<T>& get_state() = SingletonPoolState<T>::pool>
  class Pool
  {
  public:
    static T* acquire()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return to the pool an object previously retrieved by `acquire`
     *
     * Do not return objects from `extract`.
     */
    static void release(T* p)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static T* extract(T* p = nullptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return to the pool a list of object previously retrieved by `extract`
     *
     * Do not return objects from `acquire`.
     */
    static void restore(T* first, T* last)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return to the pool a list of object previously retrieved by `extract`
     *
     * Do not return objects from `acquire`.
     */
    static void restore_front(T* first, T* last)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static T* iterate(T* p = nullptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Put the stack in a consistent order.  This is helpful for systematic
     * testing based systems. It is not thread safe, and the caller should
     * ensure no other thread can be performing a `sort` concurrently with this
     * call.
     */
    static void sort()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

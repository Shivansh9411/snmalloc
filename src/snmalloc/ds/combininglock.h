#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../aal/aal.h"
#include "../pal/pal.h"
#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  class CombiningLockNode;

  struct CombiningLock
  {
    // Fast path lock incase there is no contention.
    stl::Atomic<bool> flag{false};

    // MCS queue of work items
    stl::Atomic<CombiningLockNode*> last{nullptr};

    void release()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * @brief Combinations of MCS queue lock with Flat Combining
   *
   * Each element in the queue has a pointer to a work item.
   * This means when under contention the thread holding the lock
   * can perform the work.
   *
   * As the work items are arbitrary lambdas there are no simplifications
   * for combining related work items.  I.e. original Flat Combining paper
   * might sort a collection of inserts, and perform them in a single traversal.
   *
   * Note that, we should perhaps add a Futex/WakeOnAddress mode to improve
   * performance in the contended case, rather than spinning.
   */
  class CombiningLockNode
  {
    template<typename Pal>
    static constexpr bool use_wait_on_address =
      pal_supports<PalFeatures::WaitOnAddress, Pal> &&
      SNMALLOC_USE_WAIT_ON_ADDRESS;

    template<bool HasWaitOnAddress, typename Pal>
    struct WaitWordTypeSelect;

    template<typename Pal>
    struct WaitWordTypeSelect<true, Pal>
    {
      using type = typename Pal::WaitingWord;
    };

    template<typename Pal>
    struct WaitWordTypeSelect<false, Pal>
    {
      using type = int;
    };

    using WaitingWordType =
      typename WaitWordTypeSelect<use_wait_on_address<DefaultPal>, DefaultPal>::
        type;

    template<typename F>
    friend class CombiningLockNodeTempl;

    enum class LockStatus : WaitingWordType
    {
      // The work for this node has not been completed.
      WAITING,

      // The work for this thread has been completed, and it is not the
      // last element in the queue.
      DONE,

      // The work for this thread has not been completed, and it is the
      // head of the queue.
      HEAD,

      // The waiter is currently sleeping.
      SLEEPING
    };

    // Status of the queue, set by the thread at the head of the queue,
    // When it makes the thread for this node either the head of the queue
    // or completes its work.
    stl::Atomic<LockStatus> status{LockStatus::WAITING};

    // Used to store the queue
    stl::Atomic<CombiningLockNode*> next{nullptr};

    // Stores the C++ lambda associated with this node in the queue.
    void (*f_raw)(CombiningLockNode*);

    constexpr CombiningLockNode(void (*f)(CombiningLockNode*)) : f_raw(f) {
    
}

    void set_status(LockStatus s)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<typename Pal = DefaultPal>
    static void wake(CombiningLockNode* node, LockStatus message)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<typename Pal = DefaultPal>
    void wait()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_SLOW_PATH void attach_slow(CombiningLock& lock)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  template<typename F>
  class CombiningLockNodeTempl : CombiningLockNode
  {
    template<typename FF>
    friend void with(CombiningLock&, FF&&);

    // This holds the closure for the lambda
    F f;

    CombiningLockNodeTempl(CombiningLock& lock, F&& f_)
    : CombiningLockNode([](CombiningLockNode* self) {
        CombiningLockNodeTempl* self_templ =
          reinterpret_cast<CombiningLockNodeTempl*>(self);
        self_templ->f();
      }),
      f(stl::forward<F>(f_))
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Lock primitive. This takes a reference to a Lock, and a thunk to
   * call when the lock is available.  The thunk should be independent of
   * the current thread as the thunk may be executed by a different thread.
   */
  template<typename F>
  inline void with(CombiningLock& lock, F&& f)
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc

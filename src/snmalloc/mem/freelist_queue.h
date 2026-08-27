#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds/ds.h"
#include "freelist.h"
#include "snmalloc/stl/atomic.h"

namespace snmalloc
{
  /**
   * A FreeListMPSCQ is a chain of freed objects exposed as a MPSC append-only
   * atomic queue that uses one xchg per append.
   *
   * The internal pointers are considered QueuePtr-s to support deployment
   * scenarios in which the MPSCQ itself is exposed to the client.  This is
   * excessively paranoid in the common case that these metadata are as "hard"
   * for the client to reach as the Pagemap, which we trust to store not just
   * Tame CapPtr<>s but raw C++ pointers.
   *
   * Where necessary, methods expose two domesticator callbacks at the
   * interface and are careful to use one for the front and back values and the
   * other for pointers read from the queue itself.  That's not ideal, but it
   * lets the client condition its behavior appropriately and prevents us from
   * accidentally following either of these pointers in generic code.
   * Specifically,
   *
   *   * `domesticate_head` is used for the MPSCQ pointers used to reach into
   *     the chain of objects
   *
   *   * `domesticate_queue` is used to traverse links in that chain (and in
   *     fact, we traverse only the first).
   *
   * In the case that the MPSCQ is not easily accessible to the client,
   * `domesticate_head` can just be a type coersion, and `domesticate_queue`
   * should perform actual validation.  If the MPSCQ is exposed to the
   * allocator client, both Domesticators should perform validation.
   */
  template<FreeListKey& Key, address_t Key_tweak = NO_KEY_TWEAK>
  struct alignas(REMOTE_MIN_ALIGN) FreeListMPSCQ
  {
    // Store the message queue on a separate cacheline. It is mutable data that
    // is read by other threads.
    alignas(CACHELINE_SIZE) freelist::AtomicQueuePtr back{nullptr};
    // Store the two ends on different cache lines as access by different
    // threads.
    alignas(CACHELINE_SIZE) freelist::AtomicQueuePtr front{nullptr};

    constexpr FreeListMPSCQ() = default;

    void invariant()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    void init()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    freelist::QueuePtr destroy()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<typename Domesticator_queue, typename Cb>
    void destroy_and_iterate(Domesticator_queue domesticate, Cb cb)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    inline bool can_dequeue()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Pushes a list of messages to the queue. Each message from first to
     * last should be linked together through their next pointers.
     *
     * The Domesticator here is used only on pointers read from the head.  See
     * the commentary on the class.
     */
    template<typename Domesticator_head>
    void enqueue(
      freelist::HeadPtr first,
      freelist::HeadPtr last,
      Domesticator_head domesticate_head)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Destructively iterate the queue.  Each queue element is removed and fed
     * to the callback in turn.  The callback may return false to stop iteration
     * early (but must have processed the element it was given!).
     *
     * Takes a domestication callback for each of "pointers read from head" and
     * "pointers read from queue".  See the commentary on the class.
     */
    template<
      typename Domesticator_head,
      typename Domesticator_queue,
      typename Cb>
    void dequeue(
      Domesticator_head domesticate_head,
      Domesticator_queue domesticate_queue,
      Cb cb)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

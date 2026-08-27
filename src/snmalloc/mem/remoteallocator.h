#include <stdexcept>
#include <cstdlib>
#pragma once

#include "freelist_queue.h"
#include "snmalloc/stl/new.h"

namespace snmalloc
{
  class RemoteMessageAssertions;

  /**
   * Entries on a remote message queue.  Logically, this is a pair of freelist
   * linkages, together with some metadata:
   *
   * - a cyclic list ("ring") of free objects (atypically for rings, there is
   *   no sentinel node here: the message itself is a free object),
   *
   * - the length of that ring
   *
   * - the linkage for the message queue itself
   *
   * In practice, there is a fair bit more going on here: the ring of free
   * objects is not entirely encoded as a freelist.  While traversing the
   * successor pointers in objects on the ring will eventually lead back to
   * this RemoteMessage object, the successor pointer from this object is
   * encoded as a relative displacement.  This is guaranteed to be physically
   * smaller than a full pointer (because slabs are smaller than the whole
   * address space).  This gives us enough room to pack in the length of the
   * ring, without needing to grow the structure.
   */
  class BatchedRemoteMessage
  {
    friend class BatchedRemoteMessageAssertions;

    freelist::Object::T<> free_ring;
    freelist::Object::T<> message_link;

    static_assert(
      sizeof(free_ring.next_object) >= sizeof(void*),
      "BatchedRemoteMessage bitpacking needs sizeof(void*) in next_object");

  public:
    static auto emplace_in_alloc(capptr::Alloc<void> alloc)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static auto mk_from_freelist_builder(
      freelist::Builder<false, true>& flb,
      const FreeListKey& key,
      address_t key_tweak)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static freelist::HeadPtr
    to_message_link(capptr::Alloc<BatchedRemoteMessage> m)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static capptr::Alloc<BatchedRemoteMessage>
    from_message_link(freelist::HeadPtr chainPtr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<SNMALLOC_CONCEPT(IsConfigLazy) Config, typename Domesticator_queue>
    SNMALLOC_FAST_PATH static stl::Pair<freelist::HeadPtr, uint16_t>
    open_free_ring(
      capptr::Alloc<BatchedRemoteMessage> m,
      size_t objsize,
      const FreeListKey& key,
      address_t key_tweak,
      Domesticator_queue domesticate)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<SNMALLOC_CONCEPT(IsConfigLazy) Config, typename Domesticator_queue>
    static uint16_t ring_size(
      capptr::Alloc<BatchedRemoteMessage> m,
      const FreeListKey& key,
      address_t key_tweak,
      Domesticator_queue domesticate)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  class BatchedRemoteMessageAssertions
  {
    static_assert(
      (DEALLOC_BATCH_RINGS == 0) ||
      (sizeof(BatchedRemoteMessage) <= MIN_ALLOC_SIZE));
    static_assert(offsetof(BatchedRemoteMessage, free_ring) == 0);

    static_assert(
      (DEALLOC_BATCH_RINGS == 0) ||
        (MAX_SLAB_SPAN_BITS + MAX_CAPACITY_BITS < 8 * sizeof(void*)),
      "Ring bit-stuffing trick can't reach far enough to enclose a slab");
  };

  /** The type of a remote message when we are not batching messages onto
   * rings.
   *
   * Relative to BatchRemoteMessage, this type is smaller, as it contains only
   * a single linkage, to the next message.  (And possibly a backref, if
   * mitigations(freelist_backward_edge) is enabled.)
   */
  class SingletonRemoteMessage
  {
    friend class SingletonRemoteMessageAssertions;

    freelist::Object::T<> message_link;

  public:
    static auto emplace_in_alloc(capptr::Alloc<void> alloc)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static freelist::HeadPtr
    to_message_link(capptr::Alloc<SingletonRemoteMessage> m)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static capptr::Alloc<SingletonRemoteMessage>
    from_message_link(freelist::HeadPtr chainPtr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<SNMALLOC_CONCEPT(IsConfigLazy) Config, typename Domesticator_queue>
    SNMALLOC_FAST_PATH static stl::Pair<freelist::HeadPtr, uint16_t>
    open_free_ring(
      capptr::Alloc<SingletonRemoteMessage> m,
      size_t,
      const FreeListKey&,
      address_t,
      Domesticator_queue)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<SNMALLOC_CONCEPT(IsConfigLazy) Config, typename Domesticator_queue>
    static uint16_t ring_size(
      capptr::Alloc<SingletonRemoteMessage>,
      const FreeListKey&,
      address_t,
      Domesticator_queue)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  class SingletonRemoteMessageAssertions
  {
    static_assert(sizeof(SingletonRemoteMessage) <= MIN_ALLOC_SIZE);
    static_assert(
      sizeof(SingletonRemoteMessage) == sizeof(freelist::Object::T<>));
    static_assert(offsetof(SingletonRemoteMessage, message_link) == 0);
  };

  using RemoteMessage = stl::conditional_t<
    (DEALLOC_BATCH_RINGS > 0),
    BatchedRemoteMessage,
    SingletonRemoteMessage>;

  static_assert(sizeof(RemoteMessage) <= MIN_ALLOC_SIZE);

  /**
   * A RemoteAllocator is the message queue of freed objects.  It builds on the
   * FreeListMPSCQ but encapsulates knowledge that the objects are actually
   * RemoteMessage-s and not just any freelist::object::T<>s.
   *
   * RemoteAllocator-s may be exposed to client tampering.  As a result,
   * pointer domestication may be necessary.  See the documentation for
   * FreeListMPSCQ for details.
   */
  struct RemoteAllocator
  {
    /**
     * Global key for all remote lists.
     *
     * Note that we use a single key for all remote free lists and queues.
     * This is so that we do not have to recode next pointers when sending
     * segments, and look up specific keys based on destination.  This is
     * potentially more performant, but could make it easier to guess the key.
     */
    inline static FreeListKey key_global{0xdeadbeef, 0xbeefdead, 0xdeadbeef};

    FreeListMPSCQ<key_global> list;

    using alloc_id_t = address_t;

    constexpr RemoteAllocator() = default;

    void invariant()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    void init()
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
      capptr::Alloc<RemoteMessage> first,
      capptr::Alloc<RemoteMessage> last,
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

    alloc_id_t trunc_id()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

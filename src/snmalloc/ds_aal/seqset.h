#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../aal/aal.h"
#include "../ds_core/ds_core.h"
#include "snmalloc/stl/type_traits.h"
#include "snmalloc/stl/utility.h"

#include <stdint.h>

namespace snmalloc
{
  /**
   * Simple sequential set of T.
   *
   * Implemented as a doubly linked cyclic list.
   * Linked using the T::node field.
   *
   * Can be used in either Fifo or Lifo mode, which is
   * specified by template parameter to `pop`.
   */
  template<typename T>
  class SeqSet
  {
  public:
    /**
     * The doubly linked Node.
     */
    class Node
    {
      Node* next;
      Node* prev;

      friend class SeqSet;

      constexpr Node(Node* next, Node* prev) : next(next), prev(prev) {
    
}

    public:
      /// Default constructor, creates an invalid node.
      constexpr Node() : Node(nullptr, nullptr) {
    
}

      void invariant()
      {
    __builtin_trap() /* STUB: not implemented */;
}

      void remove()
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };

  private:
    // Cyclic doubly linked list (initially empty)
    Node head{&head, &head};

    /**
     * Returns the containing object.
     */
    T* containing(Node* n)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Gets the doubly linked node for the object.
     */
    Node* get_node(T* t)
    {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    /**
     * Empty queue
     */
    constexpr SeqSet() = default;

    /**
     * Check for empty
     */
    SNMALLOC_FAST_PATH bool is_empty()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Remove an element from the queue
     *
     * Assumes queue is non-empty
     */
    SNMALLOC_FAST_PATH T* pop_front()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Remove an element from the queue
     *
     * Assumes queue is non-empty
     */
    SNMALLOC_FAST_PATH T* pop_back()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<bool is_fifo>
    SNMALLOC_FAST_PATH T* pop()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Applies `f` to all the elements in the set.
     *
     * `f` is allowed to remove the element from the set.
     */
    template<typename Fn>
    SNMALLOC_FAST_PATH void iterate(Fn&& f)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Add an element to the queue.
     */
    SNMALLOC_FAST_PATH void insert(T* item)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Peek at next element in the set.
     */
    SNMALLOC_FAST_PATH const T* peek()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../pal/pal.h"
#include "empty_range.h"
#include "range_helpers.h"

namespace snmalloc
{
  /**
   * struct for representing the redblack nodes
   * directly inside the meta data.
   */
  template<SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  struct FreeChunk
  {
    CapPtr<FreeChunk, bounds> left;
    CapPtr<FreeChunk, bounds> right;
  };

  /**
   * Class for using the allocations own space to store in the RBTree.
   */
  template<SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  class BuddyInplaceRep
  {
  public:
    using Handle = CapPtr<FreeChunk<bounds>, bounds>*;
    using Contents = CapPtr<FreeChunk<bounds>, bounds>;

    static constexpr Contents null = nullptr;
    static constexpr Contents root = nullptr;

    static constexpr address_t MASK = 1;

    static void set(Handle ptr, Contents r)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static Contents get(Handle ptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static Handle ref(bool direction, Contents r)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static bool is_red(Contents k)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static void set_red(Contents k, bool new_is_red)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static Contents offset(Contents k, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static Contents buddy(Contents k, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static Contents align_down(Contents k, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static bool compare(Contents k1, Contents k2)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static bool equal(Contents k1, Contents k2)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static address_t printable(Contents k)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return the holder in some format suitable for printing by snmalloc's
     * debug log mechanism.  Used only when used in tracing mode, not normal
     * debug or release builds. Raw pointers are printable already, so this is
     * the identity function.
     */
    static Handle printable(Handle k)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return a name for use in tracing mode.  Unused in any other context.
     */
    static const char* name()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static bool can_consolidate(Contents k, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  struct SmallBuddyRange
  {
    template<typename ParentRange = EmptyRange<>>
    class Type : public ContainsParent<ParentRange>
    {
    public:
      using ChunkBounds = typename ParentRange::ChunkBounds;

    private:
      using ContainsParent<ParentRange>::parent;

      static constexpr size_t MIN_BITS =
        bits::next_pow2_bits_const(sizeof(FreeChunk<ChunkBounds>));

      Buddy<BuddyInplaceRep<ChunkBounds>, MIN_BITS, MIN_CHUNK_BITS> buddy_small;

      /**
       * Add a range of memory to the address space.
       * Divides blocks into power of two sizes with natural alignment
       */
      void add_range(CapPtr<void, ChunkBounds> base, size_t length)
      {
    __builtin_trap() /* STUB: not implemented */;
}

      CapPtr<void, ChunkBounds> refill(size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}

    public:
      static constexpr bool Aligned = true;
      static_assert(ParentRange::Aligned, "ParentRange must be aligned");

      static constexpr bool ConcurrencySafe = false;

      constexpr Type() = default;

      CapPtr<void, ChunkBounds> alloc_range(size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}

      CapPtr<void, ChunkBounds> alloc_range_with_leftover(size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}

      void dealloc_range(CapPtr<void, ChunkBounds> base, size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };
  };
} // namespace snmalloc

#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds/ds.h"
#include "../pal/pal.h"
#include "snmalloc/stl/type_traits.h"

#include <stdint.h>

namespace snmalloc
{
  struct FreeListKey
  {
    address_t key1;
    address_t key2;
    address_t key_next;

    constexpr FreeListKey(uint64_t key1, uint64_t key2, uint64_t key_next)
    : key1(static_cast<address_t>(key1)),
      key2(static_cast<address_t>(key2)),
      key_next(static_cast<address_t>(key_next))
    {
    
}
  };

  class LocalEntropy
  {
    uint64_t bit_source{0};
    uint64_t local_key{0};
    uint64_t local_counter{0};
    uint64_t fresh_bits{0};
    uint64_t count{0};

  public:
    constexpr LocalEntropy() = default;

    template<typename PAL>
    void init()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Returns a bit.
     *
     * The bit returned is cycled every 64 calls.
     * This is a very cheap source of some randomness.
     * Returns the bottom bit.
     */
    uint32_t next_bit()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * A key for the free lists for this thread.
     */
    void make_free_list_key(FreeListKey& key)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Source of random 64bit values
     *
     * Has a 2^64 period.
     *
     * Applies a Feistel cipher to a counter
     */
    uint64_t get_next()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Refresh `next_bit` source of bits.
     *
     * This loads new entropy into the `next_bit` values.
     */
    void refresh_bits()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Pseudo random bit source.
     *
     * Does not cycle as frequently as `next_bit`.
     */
    uint16_t next_fresh_bits(size_t n)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /***
     * Approximation of a uniform distribution
     *
     * Biases high numbers. A proper uniform distribution
     * was too expensive.  This maps a uniform distribution
     * over the next power of two (2^m), and for numbers that
     * are drawn larger then n-1, they are mapped onto uniform
     * top range of n.
     */
    uint16_t sample(uint16_t n)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

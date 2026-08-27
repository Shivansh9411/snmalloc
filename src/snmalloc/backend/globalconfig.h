#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../backend_helpers/backend_helpers.h"
#include "backend.h"
#include "meta_protected_range.h"
#include "snmalloc/mem/secondary/default.h"
#include "standard_range.h"

namespace snmalloc
{
  /**
   * The default configuration for a global snmalloc.  It contains all the
   * datastructures to manage the memory from the OS.  It had several internal
   * public types for various aspects of the code.
   * The most notable are:
   *
   *   Backend - Manages the memory coming from the platform.
   *   LocalState - the per-thread/per-allocator state that may perform local
   *     caching of reserved memory. This also specifies the various Range types
   *     used to manage the memory.
   *
   * The Configuration sets up a Pagemap for the backend to use, and the state
   * required to build new allocators (GlobalPoolState).
   */
  template<
    typename ClientMetaDataProvider = NoClientMetaDataProvider,
    typename SecondaryAllocator_ = DefaultSecondaryAllocator>
  class StandardConfigClientMeta final : public CommonConfig
  {
    using GlobalPoolState = PoolState<Allocator<
      StandardConfigClientMeta<ClientMetaDataProvider, SecondaryAllocator_>>>;

  public:
    using Pal = DefaultPal;
    using PagemapEntry = DefaultPagemapEntry<ClientMetaDataProvider>;
    using ClientMeta = ClientMetaDataProvider;
    using SecondaryAllocator = SecondaryAllocator_;

  private:
    using ConcretePagemap =
      FlatPagemap<MIN_CHUNK_BITS, PagemapEntry, Pal, false>;

    using Pagemap = BasicPagemap<Pal, ConcretePagemap, PagemapEntry, false>;

    using ConcreteAuthmap =
      FlatPagemap<MinBaseSizeBits<Pal>(), capptr::Arena<void>, Pal, false>;

    using Authmap = DefaultAuthmap<ConcreteAuthmap>;

    /**
     * This specifies where this configurations sources memory from and the
     * pagemap (and authmap) that maintain metadata about underlying OS
     * allocations.
     * @{
     */

    using Base = Pipe<
      PalRange<Pal>,
      PagemapRegisterRange<Pagemap>,
      PagemapRegisterRange<Authmap>>;

    /**
     * @}
     */
  public:
    /**
     * Use one of the default range configurations
     */
    using LocalState = stl::conditional_t<
      mitigations(metadata_protection),
      MetaProtectedRangeLocalState<Pal, Pagemap, Base>,
      StandardLocalState<Pal, Pagemap, Base>>;

    /**
     * Use the default backend.
     */
    using Backend =
      BackendAllocator<Pal, PagemapEntry, Pagemap, Authmap, LocalState>;

  private:
    SNMALLOC_REQUIRE_CONSTINIT
    inline static GlobalPoolState alloc_pool;

    /**
     * Specifies if the Configuration has been initialised.
     */
    SNMALLOC_REQUIRE_CONSTINIT
    inline static stl::Atomic<bool> initialised{false};

    /**
     * Used to prevent two threads attempting to initialise the configuration
     */
    SNMALLOC_REQUIRE_CONSTINIT
    inline static FlagWord initialisation_lock{};

    // Performs initialisation for this configuration
    // of allocators.
    SNMALLOC_SLOW_PATH static void ensure_init_slow()
    {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    /**
     * Provides the state to create new allocators.
     */
    static GlobalPoolState& pool()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static constexpr Flags Options{};

    // Performs initialisation for this configuration
    // of allocators.  Needs to be idempotent,
    // and concurrency safe.
    SNMALLOC_FAST_PATH static void ensure_init()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static bool is_initialised()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

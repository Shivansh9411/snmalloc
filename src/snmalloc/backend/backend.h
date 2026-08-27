#include <stdexcept>
#include <cstdlib>
#pragma once
#include "../backend_helpers/backend_helpers.h"

namespace snmalloc
{
  /**
   * This class implements the standard backend for handling allocations.
   * It is parameterised by its Pagemap management and
   * address space management (LocalState).
   */
  template<
    SNMALLOC_CONCEPT(IsPAL) PAL,
    typename PagemapEntry,
    typename Pagemap,
    typename Authmap,
    typename LocalState>
  class BackendAllocator
  {
    using GlobalMetaRange = typename LocalState::GlobalMetaRange;
    using Stats = typename LocalState::Stats;

  public:
    using Pal = PAL;
    using SlabMetadata = typename PagemapEntry::SlabMetadata;

  public:
    /**
     * Provide a block of meta-data with size and align.
     *
     * Backend allocator may use guard pages and separate area of
     * address space to protect this from corruption.
     *
     * The template argument is the type of the metadata being allocated.  This
     * allows the backend to allocate different types of metadata in different
     * places or with different policies.  The default implementation, here,
     * does not avail itself of this degree of freedom.
     */
    template<typename T>
    static capptr::Alloc<void>
    alloc_meta_data(LocalState* local_state, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Returns unused meta-data to the system.  This must have come from a call
     * to alloc_meta_data, but can be a sub-range of the original allocation.
     */
    static void dealloc_meta_data(
      LocalState& local_state, capptr::Alloc<void> p, size_t size)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Returns a chunk of memory with alignment and size of `size`, and a
     * block containing metadata about the slab.
     *
     * It additionally set the meta-data for this chunk of memory to
     * be
     *   (remote, sizeclass, slab_metadata)
     * where slab_metadata, is the second element of the pair return.
     */
    static stl::Pair<capptr::Chunk<void>, SlabMetadata*> alloc_chunk(
      LocalState& local_state,
      size_t size,
      uintptr_t ras,
      sizeclass_t sizeclass)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Deallocate a chunk of memory of size `size` and base `alloc`.
     * The `slab_metadata` is the meta-data block associated with this
     * chunk.  The backend can recalculate this, but as the callee will
     * already have it, we take it for possibly more optimal code.
     *
     * LocalState contains all the information about the various ranges
     * that are used by the backend to manage the address space.
     */
    static void dealloc_chunk(
      LocalState& local_state,
      SlabMetadata& slab_metadata,
      capptr::Alloc<void> alloc,
      size_t size,
      sizeclass_t sizeclass)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    SNMALLOC_FAST_PATH static capptr::Alloc<void>
    capptr_rederive_alloc(capptr::Alloc<void> a, size_t objsize)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    template<bool potentially_out_of_range = false>
    SNMALLOC_FAST_PATH static const PagemapEntry& get_metaentry(address_t p)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static size_t get_current_usage()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static size_t get_peak_usage()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

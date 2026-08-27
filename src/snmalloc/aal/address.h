#include <stdexcept>
#include <cstdlib>
#pragma once
#include "../ds_core/ds_core.h"

#include <stdint.h>

namespace snmalloc
{
  /**
   * The type used for an address.  On CHERI, this is not a provenance-carrying
   * value and so cannot be converted back to a pointer.
   */
  using address_t = Aal::address_t;

  /**
   * Perform arithmetic on a uintptr_t.
   */
  SNMALLOC_FAST_PATH_INLINE uintptr_t
  pointer_offset(uintptr_t base, size_t diff)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Perform pointer arithmetic and return the adjusted pointer.
   */
  template<typename U = void, typename T>
  SNMALLOC_FAST_PATH_INLINE U* pointer_offset(T* base, size_t diff)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(capptr::IsBound) bounds, typename T>
  SNMALLOC_FAST_PATH_INLINE CapPtr<void, bounds>
  pointer_offset(CapPtr<T, bounds> base, size_t diff)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Perform pointer arithmetic and return the adjusted pointer.
   */
  template<typename U = void, typename T>
  SNMALLOC_FAST_PATH_INLINE U* pointer_offset_signed(T* base, ptrdiff_t diff)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(capptr::IsBound) bounds, typename T>
  SNMALLOC_FAST_PATH_INLINE CapPtr<void, bounds>
  pointer_offset_signed(CapPtr<T, bounds> base, ptrdiff_t diff)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Cast from a pointer type to an address.
   */
  template<typename T>
  SNMALLOC_FAST_PATH_INLINE address_t address_cast(T* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /*
   * Provide address_cast methods for the provenance-hinting pointer wrapper
   * types as well.  While we'd prefer that these be methods on the wrapper
   * type, they have to be defined later, because the AAL both define address_t,
   * as per above, and uses the wrapper types in its own definition, e.g., of
   * capptr_bound.
   */
  template<typename T, SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  SNMALLOC_FAST_PATH_INLINE address_t address_cast(CapPtr<T, bounds> a)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_FAST_PATH_INLINE address_t address_cast(uintptr_t a)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Test if a pointer is aligned to a given size, which must be a power of
   * two.
   */
  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE bool is_aligned_block(address_t p, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE bool is_aligned_block(void* p, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Align a uintptr_t down to a statically specified granularity, which must be
   * a power of two.
   */
  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE uintptr_t pointer_align_down(uintptr_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Align a pointer down to a statically specified granularity, which must be a
   * power of two.
   */
  template<size_t alignment, typename T = void>
  SNMALLOC_FAST_PATH_INLINE T* pointer_align_down(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<
    size_t alignment,
    typename T,
    SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  SNMALLOC_FAST_PATH_INLINE CapPtr<T, bounds>
  pointer_align_down(CapPtr<void, bounds> p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE address_t address_align_down(address_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Align a pointer up to a statically specified granularity, which must be a
   * power of two.
   */
  template<size_t alignment, typename T = void>
  SNMALLOC_FAST_PATH_INLINE T* pointer_align_up(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<
    size_t alignment,
    typename T = void,
    SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  SNMALLOC_FAST_PATH_INLINE CapPtr<T, bounds>
  pointer_align_up(CapPtr<void, bounds> p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE address_t address_align_up(address_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Align a pointer down to a dynamically specified granularity, which must be
   * a power of two.
   */
  template<typename T = void>
  SNMALLOC_FAST_PATH_INLINE T* pointer_align_down(void* p, size_t alignment)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<typename T = void, SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  SNMALLOC_FAST_PATH_INLINE CapPtr<T, bounds>
  pointer_align_down(CapPtr<void, bounds> p, size_t alignment)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Align a pointer up to a dynamically specified granularity, which must
   * be a power of two.
   */
  template<typename T = void>
  SNMALLOC_FAST_PATH_INLINE T* pointer_align_up(void* p, size_t alignment)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<typename T = void, SNMALLOC_CONCEPT(capptr::IsBound) bounds>
  SNMALLOC_FAST_PATH_INLINE CapPtr<T, bounds>
  pointer_align_up(CapPtr<void, bounds> p, size_t alignment)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Compute the difference in pointers in units of char.  base is
   * expected to point to the base of some (sub)allocation into which cursor
   * points; would-be negative answers trip an assertion in debug builds.
   */
  SNMALLOC_FAST_PATH_INLINE size_t
  pointer_diff(const void* base, const void* cursor)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<
    typename T = void,
    typename U = void,
    SNMALLOC_CONCEPT(capptr::IsBound) Tbounds,
    SNMALLOC_CONCEPT(capptr::IsBound) Ubounds>
  SNMALLOC_FAST_PATH_INLINE size_t
  pointer_diff(CapPtr<T, Tbounds> base, CapPtr<U, Ubounds> cursor)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Compute the difference in pointers in units of char. This can be used
   * across allocations.
   */
  SNMALLOC_FAST_PATH_INLINE ptrdiff_t
  pointer_diff_signed(void* base, void* cursor)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<
    typename T = void,
    typename U = void,
    SNMALLOC_CONCEPT(capptr::IsBound) Tbounds,
    SNMALLOC_CONCEPT(capptr::IsBound) Ubounds>
  SNMALLOC_FAST_PATH_INLINE ptrdiff_t
  pointer_diff_signed(CapPtr<T, Tbounds> base, CapPtr<U, Ubounds> cursor)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Compute the degree to which an address is misaligned relative to some
   * putative alignment.
   */
  template<size_t alignment>
  SNMALLOC_FAST_PATH_INLINE size_t address_misalignment(address_t a)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Convert an address_t to a pointer.  The returned pointer should never be
   * followed. On CHERI following this pointer will result in a capability
   * violation.
   */
  template<typename T>
  SNMALLOC_FAST_PATH_INLINE T* useless_ptr_from_addr(address_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc

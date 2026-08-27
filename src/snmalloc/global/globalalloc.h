#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../mem/mem.h"
#include "threadalloc.h"

namespace snmalloc
{
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  inline static void cleanup_unused()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
    If you pass a pointer to a bool, then it returns whether all the
    allocators are empty. If you don't pass a pointer to a bool, then will
    raise an error all the allocators are not empty.
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  inline static void debug_check_empty(bool* result = nullptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  inline static void debug_in_use(size_t count)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Returns the number of remaining bytes in an object.
   *
   * auto p = (char*)malloc(size)
   * remaining_bytes(p + n) == size - n     provided n < size
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  size_t SNMALLOC_FAST_PATH_INLINE remaining_bytes(address_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  size_t SNMALLOC_FAST_PATH_INLINE remaining_bytes(const void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Returns the byte offset into an object.
   *
   * auto p = (char*)malloc(size)
   * index_in_object(p + n) == n     provided n < size
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  static inline size_t index_in_object(address_t p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  enum Boundary
  {
    /**
     * The location of the first byte of this allocation.
     */
    Start,
    /**
     * The location of the last byte of the allocation.
     */
    End,
    /**
     * The location one past the end of the allocation.  This is mostly useful
     * for bounds checking, where anything less than this value is safe.
     */
    OnePastEnd
  };

  /**
   * Returns the Start/End of an object allocated by this allocator
   *
   * It is valid to pass any pointer, if the object was not allocated
   * by this allocator, then it give the start and end as the whole of
   * the potential pointer space.
   */
  template<
    Boundary location = Start,
    SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  inline static void* external_pointer(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Get the client meta data for the snmalloc allocation covering this
   * pointer.
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  typename Config_::ClientMeta::DataRef get_client_meta_data(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Get the client meta data for the snmalloc allocation covering this
   * pointer.
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  stl::add_const_t<typename Config_::ClientMeta::DataRef>
  get_client_meta_data_const(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * @brief Checks that the supplied size of the allocation matches the size
   * snmalloc believes the allocation is.  Only performs the check if
   *     mitigations(sanity_checks)
   * is enabled.
   */
  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  SNMALLOC_FAST_PATH_INLINE void check_size(void* p, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  SNMALLOC_FAST_PATH_INLINE size_t alloc_size(const void* p_raw)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t size, typename Conts = Uninit, size_t align = 1>
  SNMALLOC_FAST_PATH_INLINE void* alloc()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<typename Conts = Uninit, size_t align = 1>
  SNMALLOC_FAST_PATH_INLINE void* alloc(size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Allocate a block for a known small sizeclass.
   * The sizeclass can be computed at compile time with size_to_sizeclass_const.
   */
  template<typename Conts = Uninit>
  SNMALLOC_FAST_PATH_INLINE void* alloc(smallsizeclass_t sizeclass)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<typename Conts = Uninit>
  SNMALLOC_FAST_PATH_INLINE void* alloc_aligned(size_t align, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void dealloc(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void dealloc(void* p, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t size>
  SNMALLOC_FAST_PATH_INLINE void dealloc(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void dealloc(void* p, size_t size, size_t align)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void debug_teardown()
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<SNMALLOC_CONCEPT(IsConfig) Config_ = Config>
  SNMALLOC_FAST_PATH_INLINE bool is_owned(void* p)
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc

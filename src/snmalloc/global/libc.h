#include <stdexcept>
#include <cstdlib>
#pragma once

#include "globalalloc.h"
#include "memcpy.h"

#include <errno.h>
#include <string.h>

namespace snmalloc::libc
{
  SNMALLOC_SLOW_PATH inline void* set_error(int err = ENOMEM)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_SLOW_PATH inline int set_error_and_return(int err = ENOMEM)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* __malloc_end_pointer(void* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* __malloc_start_pointer(void* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* __malloc_last_byte_pointer(void* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void* malloc(size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Allocate for a pre-computed small sizeclass.
   * Use is_small_sizeclass() + size_to_sizeclass_const() to get the class.
   */
  SNMALLOC_API void* malloc_small(smallsizeclass_t sizeclass)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Allocate zeroed memory for a pre-computed small sizeclass.
   */
  SNMALLOC_API void* malloc_small_zero(smallsizeclass_t sizeclass)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void free(void* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void free_sized(void* ptr, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void free_aligned_sized(void* ptr, size_t alignment, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void* calloc(size_t nmemb, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API void* realloc(void* ptr, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW size_t malloc_usable_size(const void* ptr)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* reallocarray(void* ptr, size_t nmemb, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW int reallocarr(void* ptr_, size_t nmemb, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* memalign(size_t alignment, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW void* aligned_alloc(size_t alignment, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  SNMALLOC_API_SLOW int
  posix_memalign(void** memptr, size_t alignment, size_t size)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Checked memcpy through the libc API surface.
   * @tparam Checked  check the destination is within a snmalloc allocation
   * @tparam ReadsChecked  also check the source
   */
  template<bool Checked, bool ReadsChecked = Checked>
  SNMALLOC_API void* memcpy(void* dst, const void* src, size_t len)
  {
    __builtin_trap() /* STUB: not implemented */;
}
} // namespace snmalloc::libc

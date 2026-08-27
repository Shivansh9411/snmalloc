#pragma once

#include "pal_noalloc.h"

#ifdef OPEN_ENCLAVE
extern "C" void* oe_memset_s(void* p, size_t p_size, int c, size_t size);
extern "C" int oe_random(void* data, size_t size);
extern "C" [[noreturn]] void oe_abort();

namespace snmalloc
{
  class OpenEnclaveErrorHandler
  {
  public:
    static void print_stack_trace() { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] static void error(const char* const str)
    { __builtin_trap() /* STUB: not implemented */; }

    static constexpr size_t address_bits = Aal::address_bits;
    static constexpr size_t page_size = Aal::smallest_page_size;
  };

  using OpenEnclaveBasePAL = PALNoAlloc<OpenEnclaveErrorHandler>;

  class PALOpenEnclave : public OpenEnclaveBasePAL
  {
  public:
    /**
     * Bitmap of PalFeatures flags indicating the optional features that this
     * PAL supports.
     */
    static constexpr uint64_t pal_features =
      OpenEnclaveBasePAL::pal_features | Entropy;

    template<bool page_aligned = false>
    static void zero(void* p, size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Source of Entropy
     */
    static uint64_t get_entropy64()
    { __builtin_trap() /* STUB: not implemented */; }
  };
}
#endif

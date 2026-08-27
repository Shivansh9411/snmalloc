#include <stdexcept>
#include <cstdlib>
#pragma once

#if __riscv_xlen == 64
#  define SNMALLOC_VA_BITS_64
#elif __riscv_xlen == 32
#  define SNMALLOC_VA_BITS_32
#endif

namespace snmalloc
{
  /**
   * RISC-V architecture layer, phrased as generically as possible.  Specific
   * implementations may need to adjust some of these.
   */
  class AAL_RISCV
  {
  public:
    static constexpr uint64_t aal_features = IntegerPointers;

    static constexpr size_t smallest_page_size = 0x1000;

    static constexpr AalName aal_name = RISCV;

    static inline uint64_t tick() noexcept
    {
    __builtin_trap() /* STUB: not implemented */;
}

    static void inline pause()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  using AAL_Arch = AAL_RISCV;
}

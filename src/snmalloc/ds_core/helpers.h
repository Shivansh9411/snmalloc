#include <stdexcept>
#include <cstdlib>
#pragma once

#include "bits.h"
#include "snmalloc/ds_core/defines.h"
#include "snmalloc/ds_core/tid.h"
#include "snmalloc/stl/array.h"
#include "snmalloc/stl/type_traits.h"
#include "snmalloc/stl/utility.h"

#include <stddef.h>

namespace snmalloc
{
  /**
   * Wrapper for wrapping values.
   *
   * Wraps on read. This allows code to trust the value is in range, even when
   * there is a memory corruption.
   */
  template<size_t length, typename T>
  class Mod
  {
    static_assert(bits::is_pow2(length), "Must be a power of two.");

  private:
    T value = 0;

  public:
    operator T()
    {
    __builtin_trap() /* STUB: not implemented */;
}

    Mod& operator=(const T v)
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

#ifdef SNMALLOC_CHECK_CLIENT // TODO is this used/helpful?
  template<size_t length, typename T>
  class ModArray
  {
    /**
     * Align the elements, so that access is cheaper.
     */
    struct alignas(bits::next_pow2_const(sizeof(T))) TWrap
    {
      T v;
    };

    static constexpr size_t rlength = bits::next_pow2_const(length);
    stl::Array<TWrap, rlength> array;

  public:
    constexpr const T& operator[](const size_t i) const
    {
      return array[i & (rlength - 1)].v;
    }

    constexpr T& operator[](const size_t i)
    {
      return array[i & (rlength - 1)].v;
    }
  };
#else
  template<size_t length, typename T>
  using ModArray = stl::Array<T, length>;
#endif

  /**
   * Helper class to execute a specified function on destruction.
   */
  template<typename F>
  class OnDestruct
  {
    F f;

  public:
    OnDestruct(F f) : f(f) {
    __builtin_trap() /* STUB: not implemented */;
}

    ~OnDestruct()
    {
      f();
    }
  };

  /**
   * Helper class for building fatal errors.  Used by `report_fatal_error` to
   * build an on-stack buffer containing the formatted string.
   */
  template<size_t BufferSize>
  class MessageBuilder
  {
    /**
     * The buffer that is used to store the formatted output.
     */
    stl::Array<char, BufferSize> buffer;

    /**
     * Space in the buffer, excluding a trailing null terminator.
     */
    static constexpr size_t SafeLength = BufferSize - 1;

    /**
     * The insert position within `buffer`.
     */
    size_t insert = 0;

    /**
     * Append a single character into the buffer.  This is the single primitive
     * operation permitted on the buffer and performs bounds checks to ensure
     * that there is space for the character and for a null terminator.
     */
    void append_char(char c)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append a string to the buffer.
     */
    template<size_t N>
    void append(const char (&s)[N])
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /*
     * TODO: This is not quite the right thing we want to check, but it
     * suffices on all currently-supported platforms and CHERI.  We'd rather
     * compare UINTPTR_WIDTH and ULLONG_WIDTH, I think, but those don't
     * exist until C's FP Ext 1 TS (merged into C2x).
     */
#ifdef __CHERI_PURE_CAPABILITY__
    /**
     * Append an intptr_t to the buffer as a hex string
     */
    void append(intptr_t v)
    {
      append(reinterpret_cast<void*>(v));
    }

    /**
     * Append a uintptr_t to the buffer as a hex string
     */
    void append(uintptr_t v)
    {
      append(reinterpret_cast<void*>(v));
    }
#endif

    /**
     * Append a nullptr
     */
    void append(decltype(nullptr))
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append a raw pointer to the buffer as a hex string.
     */
    void append(void* ptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append a literal pointer.
     */
    void append(const char* ptr)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append a signed integer to the buffer, as a decimal string.
     */
    void append(long long s)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append a size to the buffer, as a hex string.
     */
    void append(unsigned long long s)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Overload to force `long` to be promoted to `long long`.
     */
    void append(long x)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Overload to force `unsigned long` to be promoted to `unsigned long long`.
     */
    void append(unsigned long x)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Overload to force `int` to be promoted to `long long`.
     */
    void append(int x)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Overload to force `unsigned int` to be promoted to `unsigned long long`.
     */
    void append(unsigned int x)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Append with format string and arguments. Compiler
     * is able to optimize the recursion into loops.
     */
    template<typename Head, typename... Tail>
    SNMALLOC_FAST_PATH_INLINE void
    append(const char* fmt, Head&& head, Tail&&... tail)
    {
    __builtin_trap() /* STUB: not implemented */;
}

  public:
    /**
     * Constructor.  Takes a format string and the arguments to output.
     */
    template<typename... Args>
    SNMALLOC_FAST_PATH MessageBuilder(const char* fmt, Args&&... args)
    {
    __builtin_trap() /* STUB: not implemented */;
}

    /**
     * Return the error buffer.
     */
    const char* get_message()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Report a fatal error via a PAL-specific error reporting mechanism.  This
   * takes a format string and a set of arguments.  The format string indicates
   * the remaining arguments with "{}".  This could be extended later to
   * support indexing fairly easily, if we ever want to localise these error
   * messages.
   *
   * The following are supported as arguments:
   *
   *  - Characters (`char`), printed verbatim.
   *  - Strings Literals (`const char*` or `const char[]`), printed verbatim.
   *  - Raw pointers (void*), printed as hex strings.
   *  - Integers (convertible to `size_t`), printed as hex strings.
   *
   *  These types should be sufficient for allocator-related error messages.
   */
  template<size_t BufferSize, typename... Args>
  [[noreturn]] inline void report_fatal_error(Args... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  template<size_t BufferSize, typename... Args>
  inline void message(Args... args)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Convenience type that has no fields / methods.
   */
  struct Empty
  {};

} // namespace snmalloc

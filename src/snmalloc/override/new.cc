#include <stdexcept>
#include <cstdlib>
#include "override.h"
#include "snmalloc/snmalloc.h"

#include <new>

#ifdef _WIN32
#  ifdef __clang__
#    define EXCEPTSPEC noexcept
#  else
#    define EXCEPTSPEC
#  endif
#else
#  ifdef _GLIBCXX_USE_NOEXCEPT
#    define EXCEPTSPEC _GLIBCXX_USE_NOEXCEPT
#  elif defined(_NOEXCEPT)
#    define EXCEPTSPEC _NOEXCEPT
#  else
#    define EXCEPTSPEC
#  endif
#endif

// only define these if we are not using the vendored STL
#ifndef SNMALLOC_USE_SELF_VENDORED_STL

namespace snmalloc
{
  namespace handler
  {
    class Base
    {
    public:
      static void*
      success(void* p, size_t size, bool secondary_allocator = false)
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };

    class Throw : public Base
    {
    public:
      static void* failure(size_t size)
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };

    class NoThrow : public Base
    {
    public:
      static void* failure(size_t size) noexcept
      {
    __builtin_trap() /* STUB: not implemented */;
}
    };
  }
} // namespace snmalloc

SNMALLOC_EXPORT void* operator new(size_t size)
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void* operator new[](size_t size)
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void* operator new(size_t size, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void*
operator new[](size_t size, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete(void* p) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete(void* p, size_t size) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete(void* p, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete[](void* p) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete[](void* p, size_t size) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete[](void* p, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void* operator new(size_t size, std::align_val_t val)
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void* operator new[](size_t size, std::align_val_t val)
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void*
operator new(size_t size, std::align_val_t val, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void* operator new[](
  size_t size, std::align_val_t val, const std::nothrow_t&) noexcept
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete(void* p, std::align_val_t) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void operator delete[](void* p, std::align_val_t) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void
operator delete(void* p, size_t size, std::align_val_t val) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}

SNMALLOC_EXPORT void
operator delete[](void* p, size_t size, std::align_val_t val) EXCEPTSPEC
{
    __builtin_trap() /* STUB: not implemented */;
}
#endif

#pragma once

#include "../aal/aal.h"
#include "../ds_aal/ds_aal.h"
#include "pal_timer_default.h"

#ifdef _WIN32
#  ifndef _MSC_VER
#    include <errno.h>
#  endif
#  include <cstdio>
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  pragma comment(lib, "bcrypt.lib")
#  include <bcrypt.h>
// VirtualAlloc2 is exposed in RS5 headers.
#  ifdef NTDDI_WIN10_RS5
#    if (NTDDI_VERSION >= NTDDI_WIN10_RS5) && \
      (WINVER >= _WIN32_WINNT_WIN10) && !defined(USE_SYSTEMATIC_TESTING)
#      define PLATFORM_HAS_VIRTUALALLOC2
#      define PLATFORM_HAS_WAITONADDRESS
#      pragma comment(lib, "mincore.lib")
#      pragma comment(lib, "synchronization.lib")
#    endif
#  endif

/**
 * In order to properly cleanup our pagemap reservation,
 * we need to make sure we do it is done after all other
 * allocations have been freed.
 *
 * One way to guarantee that the reservations get released
 * at the absolute end of the program is to force them to
 * be initialized first. Statics and globals get destroyed
 * in FILO order of when they were initialized. The pragma
 * init_seg makes sure the statics and globals in this
 * file are handled first, and thus will be the last to
 * be destroyed when the program exits or the DLL is
 * unloaded.
 */
#  pragma warning(disable : 4075)
#  pragma init_seg(".CRT$XCB")

namespace snmalloc
{
  class PALWindows : public PalTimerDefaultImpl<PALWindows>
  {
    /**
     * A flag indicating that we have tried to register for low-memory
     * notifications.
     */
    static inline stl::Atomic<bool> registered_for_notifications;
    static inline HANDLE lowMemoryObject;

    /**
     * List of callbacks for low-memory notification
     */
    static inline PalNotifier low_memory_callbacks;

    /**
     * Callback, used when the system delivers a low-memory notification.  This
     * calls all the handlers registered with the PAL.
     */
    static void CALLBACK low_memory(_In_ PVOID, _In_ BOOLEAN)
    { __builtin_trap() /* STUB: not implemented */; }

    // A list of reserved ranges, used to handle lazy commit on readonly pages.
    // We currently only need one, so haven't implemented a backup if the
    // initial 16 is insufficient.
    inline static stl::Array<stl::Pair<address_t, size_t>, 16> reserved_ranges;

    // Lock for the reserved ranges.
    inline static FlagWord reserved_ranges_lock{};

    // Exception handler for handling lazy commit on readonly pages.
    static LONG NTAPI
    HandleReadonlyLazyCommit(struct _EXCEPTION_POINTERS* ExceptionInfo)
    { __builtin_trap() /* STUB: not implemented */; }

    static void initialise_for_singleton(size_t*) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    // Ensure the exception handler is registered.
    static void initialise_readonly_av() noexcept
    { __builtin_trap() /* STUB: not implemented */; }

  public:
    /**
     * Bitmap of PalFeatures flags indicating the optional features that this
     * PAL supports.  This PAL supports low-memory notifications.
     */
    static constexpr uint64_t pal_features = LowMemoryNotification | Entropy |
      Time | LazyCommit
#  if defined(PLATFORM_HAS_VIRTUALALLOC2) && !defined(USE_SYSTEMATIC_TESTING)
      | AlignedAllocation
#  endif
#  if defined(PLATFORM_HAS_WAITONADDRESS)
      | WaitOnAddress
#  endif
      ;

    static SNMALLOC_CONSTINIT_STATIC size_t minimum_alloc_size = 0x10000;

    static constexpr size_t page_size = 0x1000;

    /**
     * Windows always inherits its underlying architecture's full address range.
     */
    static constexpr size_t address_bits = Aal::address_bits;

    /**
     * Check whether the low memory state is still in effect.  This is an
     * expensive operation and should not be on any fast paths.
     */
    static bool expensive_low_memory_check()
    { __builtin_trap() /* STUB: not implemented */; }

    /**
     * Register callback object for low-memory notifications.
     * Client is responsible for allocation, and ensuring the object is live
     * for the duration of the program.
     */
    static void
    register_for_low_memory_callback(PalNotificationObject* callback)
    { __builtin_trap() /* STUB: not implemented */; }

    static void message(const char* const str)
    { __builtin_trap() /* STUB: not implemented */; }

    [[noreturn]] static void error(const char* const str)
    { __builtin_trap() /* STUB: not implemented */; }

    /// Notify platform that we will not be using these pages
    static void notify_not_using(void* p, size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    /// Notify platform that we will be using these pages
    template<ZeroMem zero_mem>
    static bool notify_using(void* p, size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    static bool notify_using_readonly(void* p, size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

    /// OS specific function for zeroing memory
    template<bool page_aligned = false>
    static void zero(void* p, size_t size) noexcept
    { __builtin_trap() /* STUB: not implemented */; }

#  ifdef PLATFORM_HAS_VIRTUALALLOC2
    template<bool state_using>
    static void* reserve_aligned(size_t size) noexcept;
#  endif

    static void* reserve(size_t size) noexcept;

    /**
     * Source of Entropy
     */
    static uint64_t get_entropy64()
    { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t performance_counter_frequency()
    { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t internal_time_in_ms()
    { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t tick()
    { __builtin_trap() /* STUB: not implemented */; }

#  ifdef PLATFORM_HAS_WAITONADDRESS
    using WaitingWord = char;

    template<class T>
    static void wait_on_address(stl::Atomic<T>& addr, T expected)
    { __builtin_trap() /* STUB: not implemented */; }

    template<class T>
    static void notify_one_on_address(stl::Atomic<T>& addr)
    { __builtin_trap() /* STUB: not implemented */; }

    template<class T>
    static void notify_all_on_address(stl::Atomic<T>& addr)
    { __builtin_trap() /* STUB: not implemented */; }
#  endif
  };

  /**
   * This VirtualVector class is an implementation of
   * a vector, but does not use new/malloc or any other
   * STL containers. We cannot use these after
   * init_seg(".CRT$XCB") usage, because the CRT
   * might not be fully initialized yet. The segments
   * compiler, lib, user cannot be used because of
   * CRT internals like std::locale facets
   */
  class VirtualVector
  {
    void** data = nullptr;
    size_t size = 0;
    size_t committed_elements = 0;
    size_t reserved_elements = 0;

    static constexpr size_t MinCommit =
      snmalloc::PALWindows::page_size / sizeof(void*);
    static constexpr size_t MinReserve =
      16 * snmalloc::PALWindows::page_size / sizeof(void*);

    // Lock for the reserved ranges.
    inline static snmalloc::FlagWord push_back_lock{};

  public:
    VirtualVector(
      size_t reserve_elems = MinReserve, size_t initial_commit = MinCommit)
    { __builtin_trap() /* STUB: not implemented */; }

    ~VirtualVector()
    { __builtin_trap() /* STUB: not implemented */; }

    void push_back(void* value)
    { __builtin_trap() /* STUB: not implemented */; }

  private:
    // Simple max function (avoiding <algorithm>)
    static size_t max_size_t(size_t a, size_t b)
    { __builtin_trap() /* STUB: not implemented */; }

    void ensure_capacity()
    { __builtin_trap() /* STUB: not implemented */; }

    void reserve_and_commit(size_t reserve_elems, size_t commit_elems)
    { __builtin_trap() /* STUB: not implemented */; }

    void commit_more(size_t new_commit_elements)
    { __builtin_trap() /* STUB: not implemented */; }

    void grow_reserved()
    { __builtin_trap() /* STUB: not implemented */; }

  public:
    void*& operator[](size_t index)
    { __builtin_trap() /* STUB: not implemented */; }

    const void* operator[](size_t index) const
    { __builtin_trap() /* STUB: not implemented */; }

    size_t get_size() const
    { __builtin_trap() /* STUB: not implemented */; }

    size_t get_capacity() const
    { __builtin_trap() /* STUB: not implemented */; }

    void** begin()
    { __builtin_trap() /* STUB: not implemented */; }

    void** end()
    { __builtin_trap() /* STUB: not implemented */; }

    const void* const* begin() const
    { __builtin_trap() /* STUB: not implemented */; }

    const void* const* end() const
    { __builtin_trap() /* STUB: not implemented */; }
  };

  /**
   * This will be destroyed last of all of the
   * statics and globals due to init_seg
   */
  static inline VirtualVector reservations;

#  ifdef PLATFORM_HAS_VIRTUALALLOC2
  template<bool state_using>
  void* PALWindows::reserve_aligned(size_t size) noexcept
  { __builtin_trap() /* STUB: not implemented */; }
#  endif

  inline void* PALWindows::reserve(size_t size) noexcept
  { __builtin_trap() /* STUB: not implemented */; }

}
#endif

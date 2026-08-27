#include <stdexcept>
#include <cstdlib>
#pragma once

#include "../ds_core/ds_core.h"

namespace snmalloc
{
  template<size_t MIN_BITS, SNMALLOC_CONCEPT(capptr::IsBound) B, typename F>
  void range_to_pow_2_blocks(CapPtr<void, B> base, size_t length, F f)
  {
    __builtin_trap() /* STUB: not implemented */;
}

  /**
   * Forward definition to allow multiple template specialisations.
   *
   * This struct is used to recursively compose ranges.
   */
  template<typename... Args>
  struct PipeImpl;

  /**
   * Base case of one range that needs nothing.
   */
  template<typename Only>
  struct PipeImpl<Only>
  {
    using result = Only;
  };

  /**
   * Recursive case of applying a base range as an argument to the
   * next, and then using that as the new base range.
   */
  template<typename First, typename Fun, typename... Rest>
  struct PipeImpl<First, Fun, Rest...>
  {
  public:
    using result =
      typename PipeImpl<typename Fun::template Type<First>, Rest...>::result;
  };

  /**
   * Nice type so the caller doesn't need to call result explicitly.
   */
  template<typename... Args>
  using Pipe = typename PipeImpl<Args...>::result;

  /**
   * Helper class for allowing a range to be navigated to find an
   * ancestor of a specific type. The parent is an instance field.
   */
  template<typename Parent>
  class ContainsParent
  {
  protected:
    Parent parent{};

  public:
    /**
     * Returns the outermost Ancestor with the correct type.
     *
     * Fails to compile if no such ancestor exists.
     */
    template<typename Anc>
    Anc* ancestor()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Helper class for allowing a range to be navigated to find an
   * ancestor of a specific type. The parent is a static field.
   */
  template<typename Parent>
  class StaticParent
  {
  protected:
    SNMALLOC_REQUIRE_CONSTINIT inline static Parent parent{};

  public:
    /**
     * Returns the outermost Ancestor with the correct type.
     *
     * Fails to compile if no such ancestor exists.
     */
    template<typename Anc>
    Anc* ancestor()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };

  /**
   * Helper class for allowing a range to be navigated to find an
   * ancestor of a specific type. The parent is a pointer to a range;
   * this allows the parent to be shared.
   */
  template<typename Parent>
  class RefParent
  {
  protected:
    Parent* parent{};

  public:
    /**
     * Returns the outermost Ancestor with the correct type.
     *
     * Fails to compile if no such ancestor exists.
     */
    template<typename Anc>
    Anc* ancestor()
    {
    __builtin_trap() /* STUB: not implemented */;
}
  };
} // namespace snmalloc

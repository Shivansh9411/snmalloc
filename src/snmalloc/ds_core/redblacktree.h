#pragma once

#include "snmalloc/stl/array.h"

#include <stddef.h>
#include <stdint.h>

namespace snmalloc
{
#ifdef __cpp_concepts
  /**
   * The representation must define two types.  `Contents` defines some
   * identifier that can be mapped to a node as a value type.  `Handle` defines
   * a reference to the storage, which can be used to update it.
   *
   * Conceptually, `Contents` is a node ID and `Handle` is a pointer to a node
   * ID.
   */
  template<typename Rep>
  concept RBRepTypes = requires() {
                         typename Rep::Handle;
                         typename Rep::Contents;
                       };

  /**
   * The representation must define operations on the holder and contents
   * types.  It must be able to 'dereference' a holder with `get`, assign to it
   * with `set`, set and query the red/black colour of a node with `set_red` and
   * `is_red`.
   *
   * The `ref` method provides uniform access to the children of a node,
   * returning a holder pointing to either the left or right child, depending on
   * the direction parameter.
   *
   * The backend must also provide two constant values.
   * `Rep::null` defines a value that, if returned from `get`, indicates a null
   * value. `Rep::root` defines a value that, if constructed directly, indicates
   * a null value and can therefore be used as the initial raw bit pattern of
   * the root node.
   */
  template<typename Rep>
  concept RBRepMethods =
    requires(typename Rep::Handle hp, typename Rep::Contents k, bool b) {
      {
        Rep::get(hp)
        } -> ConceptSame<typename Rep::Contents>;
      {
        Rep::set(hp, k)
        } -> ConceptSame<void>;
      {
        Rep::is_red(k)
        } -> ConceptSame<bool>;
      {
        Rep::set_red(k, b)
        } -> ConceptSame<void>;
      {
        Rep::ref(b, k)
        } -> ConceptSame<typename Rep::Handle>;
      {
        Rep::null
        } -> ConceptSameModRef<const typename Rep::Contents>;
      {
        typename Rep::Handle{const_cast<
          stl::remove_const_t<stl::remove_reference_t<decltype(Rep::root)>>*>(
          &Rep::root)}
        } -> ConceptSame<typename Rep::Handle>;
    };

  template<typename Rep>
  concept RBRep = //
    RBRepTypes<Rep> //
    && RBRepMethods<Rep> //
    &&
    ConceptSame<decltype(Rep::null), stl::add_const_t<typename Rep::Contents>>;
#endif

  /**
   * Contains a self balancing binary tree.
   *
   * The template parameter Rep provides the representation of the nodes as a
   * collection of functions and types that are requires.  See the associated
   * test for an example.
   *
   * run_checks enables invariant checking on the tree. Enabled in Debug.
   * TRACE prints all the sets of the rebalancing operations. Only enabled by
   * the test when debugging a specific failure.
   */
  template<
    SNMALLOC_CONCEPT(RBRep) Rep,
    bool run_checks = Debug,
    bool TRACE = false>
  class RBTree
  {
    using H = typename Rep::Handle;
    using K = typename Rep::Contents;

    // Container that behaves like a C++ Ref type to enable assignment
    // to treat left, right and root uniformly.
    class ChildRef
    {
      H ptr;

    public:
      constexpr ChildRef() = default;

      ChildRef(H p) : ptr(p) { __builtin_trap() /* STUB: not implemented */; }

      ChildRef(const ChildRef& other) = default;

      operator K()
      { __builtin_trap() /* STUB: not implemented */; }

      ChildRef& operator=(const ChildRef& other) = default;

      ChildRef& operator=(const K t)
      { __builtin_trap() /* STUB: not implemented */; }

      /**
       * Comparison operators.  Note that these are nominal comparisons:
       * they compare the identities of the references rather than the values
       * referenced.
       * comparison of the values held in these child references.
       * @{
       */
      bool operator==(const ChildRef t) const
      { __builtin_trap() /* STUB: not implemented */; }

      bool operator!=(const ChildRef t) const
      { __builtin_trap() /* STUB: not implemented */; }

      ///@}

      bool is_null()
      { __builtin_trap() /* STUB: not implemented */; }

      /**
       * Return the reference in some printable format defined by the
       * representation.
       */
      auto printable()
      { __builtin_trap() /* STUB: not implemented */; }
    };

    // Root field of the tree
    typename stl::remove_const_t<stl::remove_reference_t<decltype(Rep::root)>>
      root{Rep::root};

    static ChildRef get_dir(bool direction, K k)
    { __builtin_trap() /* STUB: not implemented */; }

    ChildRef get_root()
    { __builtin_trap() /* STUB: not implemented */; }

    void invariant()
    { __builtin_trap() /* STUB: not implemented */; }

    /*
     * Verify structural invariants.  Returns the black depth of the `curr`ent
     * node.
     */
    int invariant(K curr, K lower = Rep::null, K upper = Rep::null)
    { __builtin_trap() /* STUB: not implemented */; }

    struct RBStep
    {
      ChildRef node;
      bool dir;

      // Default constructor needed for Array<RBStep, 128>.
      constexpr RBStep() = default;

      // Remove copy constructors to avoid accidentally copying and mutating the
      // path.
      RBStep(const RBStep& other) = delete;
      RBStep& operator=(const RBStep& other) = delete;

      /**
       * Update the step to point to a new node and direction.
       */
      void set(ChildRef r, bool direction)
      { __builtin_trap() /* STUB: not implemented */; }

      /**
       * Update the step to point to a new node and direction.
       */
      void set(typename Rep::Handle r, bool direction)
      { __builtin_trap() /* STUB: not implemented */; }
    };

  public:
    // Internal representation of a path in the tree.
    // Exposed to allow for some composite operations to be defined
    // externally.
    class RBPath
    {
      friend class RBTree;

      stl::Array<RBStep, 128> path;
      size_t length = 0;

      RBPath(typename Rep::Handle root)
      { __builtin_trap() /* STUB: not implemented */; }

      ChildRef ith(size_t n)
      { __builtin_trap() /* STUB: not implemented */; }

      bool ith_dir(size_t n)
      { __builtin_trap() /* STUB: not implemented */; }

      ChildRef curr()
      { __builtin_trap() /* STUB: not implemented */; }

      bool curr_dir()
      { __builtin_trap() /* STUB: not implemented */; }

      ChildRef parent()
      { __builtin_trap() /* STUB: not implemented */; }

      bool parent_dir()
      { __builtin_trap() /* STUB: not implemented */; }

      ChildRef grand_parent()
      { __builtin_trap() /* STUB: not implemented */; }

      // Extend path in `direction`.
      // If `direction` contains `Rep::null`, do not extend the path.
      // Returns false if path is not extended.
      bool move(bool direction)
      { __builtin_trap() /* STUB: not implemented */; }

      // Extend path in `direction`.
      // If `direction` contains zero, do not extend the path.
      // Returns false if path is extended with null.
      bool move_inc_null(bool direction)
      { __builtin_trap() /* STUB: not implemented */; }

      // Remove top element from the path.
      void pop()
      { __builtin_trap() /* STUB: not implemented */; }

      // If a path is changed in place, then some references can be stale.
      // This rewalks the updated path, and corrects any internal references.
      // `expected` is used to run the update, or if `false` used to check
      // that no update is required.
      void fixup(bool expected = true)
      { __builtin_trap() /* STUB: not implemented */; }

      void print()
      { __builtin_trap() /* STUB: not implemented */; }
    };

  private:
    void debug_log(const char* msg, RBPath& path)
    { __builtin_trap() /* STUB: not implemented */; }

    void debug_log(const char* msg, RBPath& path, ChildRef base)
    { __builtin_trap() /* STUB: not implemented */; }

  public:
    constexpr RBTree() = default;

    void print()
    { __builtin_trap() /* STUB: not implemented */; }

    void print(ChildRef curr, const char* indent = "", size_t depth = 0)
    { __builtin_trap() /* STUB: not implemented */; }

    bool find(RBPath& path, K value)
    { __builtin_trap() /* STUB: not implemented */; }

    bool remove_path(RBPath& path)
    { __builtin_trap() /* STUB: not implemented */; }

    // Insert an element at the given path.
    void insert_path(RBPath& path, K value)
    { __builtin_trap() /* STUB: not implemented */; }

    bool is_empty()
    { __builtin_trap() /* STUB: not implemented */; }

    K remove_min()
    { __builtin_trap() /* STUB: not implemented */; }

    bool remove_elem(K value)
    { __builtin_trap() /* STUB: not implemented */; }

    bool insert_elem(K value)
    { __builtin_trap() /* STUB: not implemented */; }

    RBPath get_root_path()
    { __builtin_trap() /* STUB: not implemented */; }
  };
} // namespace snmalloc

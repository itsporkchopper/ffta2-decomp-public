# Memory and list identifier proposals, pass 1

Prepared against `/Users/jocole/misc-repos/ffta2-decomp-naming`, after its first 115 global renames were applied. Sources were only read; the patch is not applied. Scope is all 14 current `src/main/Mem_*.c` and `src/main/List_*.c` files. There are 43 proposals affecting 13 files, including the source-local allocation helper. This is a limited pass and does not complete names for all repository functions or variables.

## Evidence discipline

Exoskeleton SCAN: the parent task authorizes a reviewable naming patch, while actual source definitions establish the starting identifiers. Initial assumptions needing verification were whether list parameters denote heads or nodes, whether signed allocator inputs encode direction, whether the two heap-entry words denote region start and heap handle, and whether unused parameters/fields admit a semantic name. Initial confidence was medium pending reading the definitions and allocation/list callers.

Exoskeleton VERIFY: link updates and stored return values confirm head/node roles. `func_0201aefc` and its two callees confirm signed alignment controls front/tail allocation; wrappers establish absolute byte size and sign-derived direction. `func_0201eed8` confirms the first heap-entry word is the region base and the second is the created heap handle. The third allocator parameter is unused, so no allocation-tag interpretation is proposed. Unused list/foreign fields remain unresolved. These findings justify only the names listed in the mapping, with high confidence for their stated limited meanings.

## Per-file scope and evidence

| Source | Proposed scopes | Evidence |
|---|---|---|
| List_Append.c | parameters a→head, b→node; local t→tail | Lines 8–21 walk from a to last next link, attach b, and return a. `func_0207b8dc.c` stores return value into one of its list heads. |
| List_Count.c | parameter n→node; local c→count | Lines 7–16 follow node.next until NULL and increment returned count. `func_020c9f64.c` stores the count in its owning object. |
| List_FindByKey.c | parameters n→node, v→key; field N.fc→key | Lines 11–20 compare fc to supplied value. `func_0203d0f0.c` builds composite keys, stores them in fc, and looks them up through this routine. `func_02103b04.c` supplies a node id to the same comparison. |
| List_Prepend.c | parameters a→head, b→node | Lines 8–15 set node.next to old head, old head.prev to node, and return node. `func_020c9f64.c` writes this return to a->head. |
| List_Remove.c | parameters a→head, b→node; local p→prev | Lines 8–24 save removed node.prev, conditionally advance head, reconnect neighbors, clear removed links, and return head. |
| Mem_AllocByCategory.c | outer parameters n→signedSize, i→category; local t→heapId; helper ab→allocSignedFromHeap; helper parameters k→heapId, n→signedSize; helper locals f→fromFront, m→size | Lines 7–14 inline helper takes absolute size, derives front flag from sign, and allocates. Lines 15–44 map the category through gAllocCategoryHeapIds and choose heap or pool based on gAllocMode. `func_0202bcc0.c` uses its return as an allocated object of the supplied size. Numeric category and mode meanings remain unspecified. |
| Mem_AllocFromHeap.c | parameters a→heapId, b→size, c→unusedParameter, d→fromFront; locals k→signedAlignment, e→heapEntry; E.a→baseAddress, E.b→heapHandle | Lines 10–25 retrieve heap entry, reject nonpositive size, use a fixed 32-byte signed alignment, and call `func_0201aefc`. That helper rounds size and dispatches nonnegative alignment to `func_0201ac70` (head-to-tail free-block search) or negative alignment to `func_0201ad24` (tail-to-head search). `func_0201eed8.c` assigns the entry base and created heap handle. |
| Mem_AllocHeap5.c | parameter a→signedSize; locals f→fromFront, m→size | Lines 5–12 compute absolute size and sign-derived direction for heap 5. |
| Mem_AllocHeap5Tail.c | parameter a→size | Lines 29–35 normalize negative size and call heap 5 with fromFront=0. Foreign unused S declaration is preserved. |
| Mem_AllocSigned.c | parameters a→heapId, n→signedSize; locals f→fromFront, m→size | Lines 5–12 forward heap id and absolute size, choosing front for nonnegative input. |
| Mem_Free.c | parameter x→ptr | Lines 6–12 guard NULL and forward pointer to heap-free helper. `func_0201af2c.c` computes allocation header as p−0x10, removes allocated block, and returns range to free list. |
| Mem_FreeAny.c | parameter n→ptr; local r→freed | Lines 4–16 test four pool frees before fallback. `func_021144c8.c` calls `func_020865d0.c`, whose matched body returns 0 when pointer not found and 1 after freeing the allocated range. |
| Mem_FreeThunk.c | none | The matched void forwarding thunk has no declared parameters or locals. Its ABI/prototype is preserved. |
| Mem_GetHeapEntry.c | parameter n→heapId; E.a→baseAddress, E.b→heapHandle | Lines 8–14 clamp id to 16 and index gHeapTable. `func_0201eed8.c` writes E.a as region base and E.b as the result of creating a heap over that region. |

## Scope collisions and unresolved names

- Never replace an identifier across all files or even an entire source without respecting scope. Types N and E are repeated file-local typedefs and have unrelated definitions elsewhere.
- In `Mem_AllocFromHeap.c`, parameter b means size, but E.b means heapHandle. Its field accesses must become `heapEntry->heapHandle`, not `heapEntry->size`. E.a is baseAddress while parameter a is heapId.
- In `Mem_AllocByCategory.c`, the inline helper's n and the outer function's n are distinct parameters; both happen to denote signedSize. Helper k and outer t each denote heapId. Mapping function `Mem_AllocByCategory::ab` refers exclusively to that inline helper's definition. The mapping row for old `ab` denotes a source-local function name, not a ROM symbol or ordinary local variable.
- In `List_FindByKey.c`, member key and parameter key are distinct C namespaces; the comparison is deliberately `node->key == key`.
- Names in extern parameter declarations belong to other function declarations and are left unchanged. Their definition sources are outside the patch. No typedef, type tag, or macro names are changed.
- `List_FindByKey.c` N.f8 remains unresolved; the helper never reads it. Many callers track a reference-like count there, but this generic list routine does not establish a universal meaning.
- `Mem_AllocHeap5Tail.c` includes unused S fields (h94, a98 through abc, n, f4/f5/f6). None is accessed by this function, so no semantics are assigned from their offsets. Follow actual references to data_0212903c to investigate separately.
- The unused third argument to `Mem_AllocFromHeap` is renamed only to unusedParameter. Constants 4, 6, and 7 supplied by different wrappers do not establish what it originally represented.
- Known meaningful next/prev links are preserved, as are all pad declarations, signedness, qualifiers, declaration order, pragmas, and control flow. In particular `Mem_Free`'s intentionally unusual argumentless heap-lookup declaration is preserved.

## Review artifacts and checks

`locals_heap_map.tsv` lists every proposal. `locals_heap_base_hashes.tsv` captures SHA-256 hashes of all 14 source snapshots, including unchanged `Mem_FreeThunk.c`. `locals_heap.patch` is a unified patch with paths relative to the naming worktree.

The patch was reconstructed against its captured base without writing sources; all removed/context lines were compared to current source. All 14 SHA-256 hashes remained equal after artifact creation. A lexical comparison verified identical token count and that only C identifier tokens change; all whitespace, literals, punctuators, types, declaration order, and expressions remain in place. The ambiguous b parameter/member accesses were separately inspected and corrected before delivery. Modified-source MATCH checks and the full ROM gate are for the parent integrator after application.

Exoskeleton completion: four initial assumption groups resolved by source reads; unresolved generic/foreign fields were explicitly excluded. No unresolved interpretation is encoded as a semantic rename.

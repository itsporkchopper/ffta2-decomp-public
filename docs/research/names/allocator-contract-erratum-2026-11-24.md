# Allocator contract erratum

The Script12 allocation notes copied into `evidence-2026-11-24-sdk-overlay-efx.md`, paragraph at line 79, described the literal third operand 4 as alignment for callbacks `func_ov004_02132fc0`, `func_ov004_02132fe0` and `func_ov004_02133008`. That interpretation is withdrawn.

The registered `Mem_AllocFromHeap(heapId, size, unusedParameter, fromFront)` ignores the third input. If allocation is reached, fourth input zero requests signed alignment -0x20; nonzero requests +0x20. The actual `NNS_FndAllocFromExpHeapEx` routes negative alignment to the tail and nonnegative alignment to the head. The primary and read callbacks use fourth input zero; the work callback uses zero for a negative incoming size and one otherwise. A zero result does not establish a single failure cause.

`Mem_AllocSigned(heapId, signedSize)` has two parameters and forwards ignored literal 6 to that third operand. The actual signed alignment parameter belongs to `NNS_FndAllocFromExpHeapEx`. Earlier `locals_heap_map.tsv` already correctly names the ignored parameter `unusedParameter`.

Existing function/parameter names and valid canonical reasons remain supported. Historical ledger rows, the original Script12 research report and its production evidence copy are preserved byte-for-byte. The companion JSON records exact old statements, source hashes, original ARM words and affected symbols. This additive note changes no C source, type, control flow, ABI or configuration.

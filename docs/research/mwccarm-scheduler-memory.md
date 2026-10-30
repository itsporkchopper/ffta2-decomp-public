# Scheduler memory edges and source distinctions

Original sp1p5 SHA1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
Private reconstructions: `../mwccarm-decomp/src/scheduler-memory`, tests and
notes under `scheduler-memory` and `scheduler-memory-sources`.

## Which instructions get a memory edge?

`4fefe0` handles register dependencies. Memory read/write lists are handled by
`4ff0e0`/`4ff140`, which call Alias overlap `559ba0 -> 559a20` on PCode+1c.
The scheduler receives earlier alias analysis results; it does not compare
assembly base registers, offsets or access widths directly.

The constructor scans a block backward. A read queries later writes. A write
queries later reads, then later writes. Positive overlap adds a forward
program-order edge. Ordinary read/read has no alias query or memory edge.
Other register and barrier constraints can still order two loads. Read routing
uses flags `&0x20002`; otherwise write routing uses `&0x40004`. A write with
`0x40000` also enters the read list, as observed for calls.

Alias inputs are valid non-null records: kind 0 is a whole Object, kind 1 a
part, kind 2 a set. Null is unsupported, not proof of independence.

| Pair | Overlap after the virtual-object exception |
| --- | --- |
| whole / whole | Same Alias pointer |
| whole / part | Same Object pointer |
| part / part | Same Object and overlapping signed ranges |
| whole or part / set | Alias index belongs to the closed set |
| set / set | Same set or intersecting closed bitsets |

Part comparisons preserve native 32-bit wrapping end addition and signed
comparisons. Equal starts overlap even at zero width; adjacent positive-size
ranges do not. Before this table, distinct non-set Objects can overlap when
both indices are in the worst-case set and at least one Object has the native
virtual-object type sentinel. Two ordinary globals do not trigger that exception
merely by belonging to the worst-case set. Set closure is an explicit input;
this model does not independently reconstruct escape/alias construction.

## Narrow spill Objects and the worst-case set

Ordinary ARM scalar spills use word load/store PCodes (`526c90`/`526d40`),
even when their retained Object has a byte or halfword type. `500ef0` obtains
the access width from `5010d0`, then separately calls alias constructor
`559450` and writes its result to PCode+1c. In the four scalar controls below,
the requested width is four and the Object-relative displacement is zero; the
final SP slot offset is a separate quantity.

For a finite ordinary Object, `559450` checks the signed, wrapping sum
`displacement + width` against the Object type's size. A larger extent adds
the whole Object alias to the canonical worst-case set and returns that set.
A four-byte access at Object-relative displacement zero to a retained one- or
two-byte Object therefore loses its precise alias. Stack allocation still reserves at least four bytes: the narrow
type can be widened temporarily for allocation and restored afterward. The
alias fallback does not mean the physical spill slot is too small.

Source type alone does not determine which Object owns a spill. Four neutral
controls cross two byte-origin locals with the callee's parameter types:

| Local types | Parameter types | Actual spill owners | Positive memory queries in the post-allocation entry block |
| --- | --- | --- | --- |
| u32 | u32 | Original word Objects | 0 |
| u32 | u8 | Newly allocated anonymous word Objects | 0 |
| u8 | u32 | Existing word temporary Objects | 0 |
| u8 | u8 | Original byte Objects, restored after word-slot allocation | 9 |

All four use the same meaningful live state and reserve twenty frame bytes.
Only the last case has the four observed extent fallbacks: stores and reloads
of the two original byte Objects. Its nine positive entry-block queries produce
six new memory edges and three duplicates. One new edge orders the two spill
stores despite their distinct slots; the other new edges involve key/seed reads.
The spill reloads are in the loop body, so this fixture does not show a direct
entry-store-to-body-reload edge across blocks.

Two aliases equal to the canonical worst-case set necessarily overlap; a set
versus a precise whole/part alias still requires closed-set membership. The same
rule orders a store/load pair when queried in one block. Ordinary read/read
pairs still have no memory query. A promoted or anonymous word spill does not
trigger this narrow-extent rule at displacement zero. These are actual
Object/type and alias bindings, without a claim to reconstruct the frontend
creation history of every temporary.

## Memory edges are only one reason an instruction waits

Flag `0x80` orders those marked instructions through separate zero-latency
edges, even for disjoint volatile reads. Numeric flag classes `0x200/400/800`
have three additional ordering lists; flags `&0x100108` impose fences involving
later nodes. No unverified source meaning is assigned to those numeric classes.
Calls can have both alias edges and independent fences.

`4feec0` inserts edges. A memory overlap requests use-latency=true, anti=false;
with supported null target callbacks, latency comes from the producer node.
**A duplicate keeps the first edge unchanged**, including its latency. A later
memory attempt cannot strengthen an earlier zero-latency register anti-edge.
Distinguish an overlap query, an edge attempt and an actual inserted edge.

For diagnosis, retain predecessor/successor PCode identity, alias kinds and
Objects or intersecting set members, insertion caller, latency and duplicate
origin. For an unchanged read/write pair in the same block and list routes,
removing its ordinary memory edge requires changing the overlap decision.
Register, volatile or fence edges may remain.
Different registers alone do not prove different memory; physically disjoint
fields can still carry the same unknown-memory set.

## Checked real examples

Offsets describe the compiled draft object. The source study maps final linked
PCode to that object's instructions, not to renamed ROM alignment registers.

| Draft / pair | Native cause and useful consequence |
| --- | --- |
| `0203dde0 +280/+288` byte/halfword stores | Same worst-case set creates write/write edge despite disjoint byte ranges. Swapping valid nonvolatile stores worsens score 4 to 10; no remedy claimed. |
| `0205b37c +b4/+b8` halfword loads | Zero-latency register WAR: the second load overwrites the first's address register. Alias changes do not remove it. |
| `0204af24 +84/+90` loads | Same destination creates register WAW; intervening SUB adds WAR. This is not a read/read alias edge. |
| `0208f100 +98/+a0` address/dereference | Register RAW: the first produces the second's address. |
| `020b3684 +4c/+50` store/load | Unknown-pointer aliases overlap despite different base registers. No no-alias contract was proven. |
| `0210ecf4 +5c/+60` cross-global store/load | Both aliases are worst-case; the declaration-view control below removes this edge. |
| `020a42d0 +1a0,+1a8/+1ac` GPU stores/load | Genuine conservative memory edges. Existing volatile GPU write ordering must be retained. |

In `0210ecf4`, changing both existing global extern views to incomplete arrays
and using `[0].field` improves 28 to 17 at exact size `0x1dc`. It adds no bound
or object extent and retains addresses, widths, signed conversions, values,
calls and parameter ABI. Aliases become distinct whole Objects and the
cross-global edge disappears; same-object store/reload ordering remains.
Changing just one view leaves the other worst-case set containing that Object,
so both single-view controls stay at 28.

This is a declaration-view mechanism control. Original cross-TU declaration
types are unknown; it is neither a MATCH nor a landing recommendation. The
earlier alias study explains how finite complete-type bounds can lose precision,
but this experiment does not trace that first construction transition in this
function. Do not infer a universal doubled-offset formula or invent bounds.
Private control SHA256:
`97f0a18a3a0d86c858e704c007046f79c1e5b5c5eee4ca1b0ab163361bd1fa3d`.

## Validation and model boundary

Parent reproduced 13 whole-ELF-neutral invocations: one 14-function synthetic
TU and twelve source controls. Replay covers 493 scheduler blocks, 3,971 alias
queries, 3,648 memory attempts, 14,103 total attempts, 2,742 duplicates and
5,965 flags/list barrier attempts. Seven unit tests pass, including 4,096
separately compiled C/Python predicate vectors; strict C11 checks pass.
The vectors test reconstructed decisions, not additional compiler invocations.

The twelve direct source controls also reproduce researcher code/relocation
identities. Complete ELF files differ across output directories in debug records;
observer neutrality separately compares full ELF at identical output paths.
Parent results: private `evidence/scheduler-memory-parent-verification.json`.

Independent audit authenticated the evidence and stripped 31,307 recorded
query/state/result and predicted-edge records; all 493 predicted DAGs stayed
unchanged and matched native output. Fifty-seven positive-latency memory
requests duplicated existing zero-latency edges and correctly left them zero.
Runtime queries cover all nine alias-kind pairs. Signed-wrap/zero-width extremes
and the virtual-object exception are native-code/C/Python checks; no captured
query took that exception.

Inputs include alias records/closed membership, PCode flags, target node timing
and ordered native register-edge attempts. Memory queries/routing and flags/list
barrier attempts are predicted independently. Generic insertion replays all
attempts; register-edge and fallback-anchor construction remain outside this
model. Non-null target edge callbacks are rejected. This does not claim a full
source alias analyzer, target timing model or complete scheduler DAG builder.

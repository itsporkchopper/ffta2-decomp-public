# Matching guide

How to turn one original function into C that compiles to identical bytes.

## Loop

```
python3 tools/match.py brief FUNC     # first: score, diff kind and its sections below, earlier attempts, board posts, flagged calls, siblings
python3 tools/match.py lines FUNC     # source lines whose code differs from the ROM
python3 tools/match.py regs FUNC      # variables in a different register than the ROM uses
python3 tools/match.py align FUNC     # ROM-only / ours-only instructions once registers are ignored
python3 tools/match.py info FUNC      # module, address, size, ARM/Thumb, source path
python3 tools/match.py asm FUNC       # original disassembly
python3 tools/match.py args FUNC      # per call: registers the ROM sets up vs what the callee reads and the draft passes
# write src/<module>/<FUNC>.c (Thumb functions: src/<module>/<FUNC>.thumb.c)
python3 tools/match.py check FUNC     # compile with mwccarm and diff against the ROM
python3 tools/search.py FUNC          # pragma/type/order/declaration search; best variant in build/search/FUNC/best.c
python3 tools/match.py add FUNC       # only after check prints MATCH
```

`check` compares every byte; at relocation sites it requires the same target
address. A `!` marks differing instructions in the side-by-side diff.

Rules:
- One function per file. The file defines exactly that function, with the
  exact symbol name from `config/usa/arm9/**/symbols.txt`.
- Never edit `config/` by hand, and never run `ninja`, `configure.py` or
  `dsd`. Only `match.py add` registers files. The integrator runs the full
  build.
- `#include "types.h"` (u8/u16/u32/s8/s16/s32/BOOL/fx32...). Declare every
  callee and data symbol you use as `extern` at the top of your file, using
  the names from `symbols.txt` (`func_XXXXXXXX`, `func_ovNNN_XXXXXXXX`,
  `data_XXXXXXXX`, or SDK names). Do not define data in your file:
  constant tables and strings stay where they are and you reference them by
  name (`extern const char data_0211abcd[];`).
- No game text, dialogue or asset bytes in source files.
- Plain C (C89-ish with mwcc extensions). No C++.

## Compiler

Metrowerks CodeWarrior for NITRO 2.0sp1p5 (`mwccarm`), flags in
`tools/configure.py`: `-O4,p -enum int -char signed -str noreuse -proc arm946e
-fp soft -inline noauto -interworking`. A function can be built with
another version through `tools/compiler_overrides.txt` (`FUNC VERSION`).
Across all matched functions, sp1p5 and sp1p6 differ on only two:
func_01ff8300 (ITCM) needs sp1p5 or older, func_0206e8f8 needs sp1p6 or
newer. So try `MWCC=2.0/sp1p6 python3 tools/match.py check FUNC` on a stuck
function, and add an override only when it matches there and not under
sp1p5.

## mwccarm idioms seen in this ROM

- `ldr ip, =func; bx ip` at the end = tail call (`return func(...)` or a call
  as the last statement of a void function).
- Arguments that live across calls are copied to r4-r11 in order of first
  use; the order of local variable declarations and the order of statements
  changes which register each value gets. Reorder declarations/statements to
  fix register swaps.
- `ldr r1, [r4, r5, lsl #3]` = indexing an array of 8-byte structs: declare a
  struct of the right size instead of doing pointer arithmetic.
- `bic r2, r2, #1; orr r2, r2, #1` = writing a 1-bit bitfield or
  `(x & ~1) | 1`. Bitfields: `u32 flag : 1;` in a struct reproduce the
  bic/orr pairs; shifts `lsl #N; lsr #M` are bitfield or u16/u8 casts.
- `lsl r0, #0x10; lsr r0, #0x10` = truncation to u16 (argument or return
  type is u16); `asr` variant = s16. `and #0xff` = u8.
- `add r1, r0, #0x500; ldrh r2, [r1, #0x9a]` = field at offset 0x59a; the
  base+0x500 temp is mwcc's own choice, write the plain field access.
- Switch statements with dense cases become `addls pc, pc, rN, lsl #2`
  jump tables; sparse ones become compare chains.
- Division by a constant becomes `smull` with a magic number; write `/ N`.
- Fixed-point math (`smull` + `lsr #0xc` / `orr ... lsl #0x14`) is
  `(s64)a * b >> 12` (FX_Mul).
- Loops are emitted bottom-tested; a `for` loop with a known non-zero trip
  count may compile without the top check.
- `push {r3, lr}` with r3 unused = 8-byte stack alignment, normal.
- Functions returning a value in r0 after calls with `mov r0, #N` = `return N;`.

If an instruction sequence will not match after several honest attempts
(register allocation swaps that no reordering fixes, odd scheduling), stop
and list the function as unmatched with the remaining diff summarized in one
line. Do not use inline `asm` to force a match.

## Thumb

Thumb functions use `.thumb.c` files; `match.py` passes `-thumb`. The BIOS
call stubs at 0x02000000-0x02000800 are hand-written SDK assembly; skip them.

## Recipes by symptom

Distilled from docs/batch-log.md; grep it for a function or batch number
for the full note. Pragmas go before the function, never mid-body.
"propagation off" means `#pragma opt_propagation off`; likewise
lifetimes, common_subs, loop_invariants, strength_reduction.
Read from the compiler (mwccarm-rnd): propagation off stops copy,
constant, expression and range propagation, not folding; loop_invariants
off alone keeps the address preprocessing that strength reduction also
runs, so turn both off to stop it.

### Any near miss: first steps

- For a structurally wrong draft or a function written from scratch, read
  `build/ghidra/c/FUNC.c` first (the using-ghidra-pseudocode skill). Use
  its flow, calls, constants and offsets as evidence, then confirm them
  against the ROM and actual callees. Keep the project's types and symbol
  names; Ghidra signatures can omit live arguments.
- `grep FUNC docs/attempts.tsv` for what earlier agents tried.
- Look for a matched sibling with the same callees and copy its source
  (func_ov000_01ffedb4 matched as a copy of func_ov000_01fff070, batch
  460).
- `match.py args FUNC`: check each callee's real arg count (`<<` rows)
  before permuting (hidden args matched six in batch 425, four in 411).
  Confirm flagged reads against the callee's code: func_02009650 assigns
  r3 internally before every reachable read, so its r3 warning does not
  indicate a fourth argument (batch 601).
  Also inspect tail-call targets when no argument is flagged: the
  func_0205d828 ROM wrapper only changes r0 before `bx` to func_02041624,
  whose list search reads r1 as the key. The wrapper therefore forwards
  a second argument despite its matched draft's one-argument declaration
  (verified in batch 606). The tool now follows unconditional tails through
  an unchanged literal-loaded register to a known function; other tail
  forms still need manual inspection. Recursion is limited to three edges.
  Check predicated-write paths too: func_020a42d0 reads its incoming r3
  flag on a reachable branch even though the heuristic can miss it
  (verified in batch 609).
- `tools/search.py FUNC` runs the pragma-subset sweep (up to 3 of the
  five off, the draft's own set kept and replaced) with type, order and
  declaration searches under each set. Run it on the untouched draft and
  again on every alternative spelling: a spelling that scores worse alone
  can match after a search (batches 403, 405, 416, 419, 420, 426). Within
  a few diffs a sweep alone rarely helps (batch 313: 0 of 14); read the
  asm for the cause.
- Remove leftover `volatile`s one at a time (fixed four); removing an
  unused extern or local can flip a cmov or register (batch 417). Search
  narrow types per local, param and return, signedness exhaustively
  (batches 329, 405, 412).
- A lower score from a narrowed type needs ROM/callee/caller evidence.
  Reject a byte index when the ROM later uses its full value, even if a
  shift count is masked (func_02039838). A local assigned only a byte
  field can be u8: func_02051d68's t2 from b68c, together with moving the
  independent `m = t + v4 / 2` before the h+4 load, matched (batch 605).
- Report to the integrator, do not work around: "X is not a symbol" (name
  plus original `bl` target); a trailing `add sp; pop` or lone `bx lr`
  listed as its own symbol (`tools/find_fragments.py --merge`); a
  byte-identical draft with "original relocates to X, we don't".

### Wrong register at a call: hidden and pass-through args

- Follow ordinary nested `bl` calls as well as tail calls before deciding
  that an incoming register is dead. `func_020e8ab8` immediately calls
  `func_020e89b4`, which consumes the incoming r0; its old matched draft's
  no-argument declaration was not an ABI proof. In batch 817 the caller
  must explicitly forward `func_020d0c50(0x16)` into that wrapper, once and
  in the ROM's call order. Similarly, batch 810's `func_020866b4` leaves
  its loaded count in r3 after a comparison: `func_020835a4` forwards that
  fourth argument to the copy length in `func_02083470`. Check actual
  reaching values and downstream reads, not just the last few setup
  instructions or existing C prototypes.
- Task callback-context stores can need a typed pointer field: in
  func_ov005_02137bdc, the callback proves the context at offset8 is a
  pointer. Storing through `task->arg` instead of an integer-indexed word
  fixed the final argument-setup differences. The setter still takes its
  actual two arguments; no extra outgoing argument is needed (batch 662).
- A value in r0-r3 at a `bl` that the draft does not set is an argument.
  The formerly open "constant or global loaded into r1 where mwcc uses
  r0" was this in four functions (func_02084844(id), func_01ff92cc(buf),
  batch 403). Sources seen:
  - the param or an earlier arg still in r0/r1: a `void f(void)` whose
    first pool load lands in r1/r2 is `void f(s32 a) { g(a); ... }`
    (batch 338); r0 untouched since entry: `func_ov011_0213f0b8(self)`
    (batch 342).
  - a just-loaded value (`ldr r1,[r0,#36]; cmp r1; bl`, batch 337), the
    previous call's r0 (func_0201fea0(h), batch 401), or the tested value:
    `p = a->f; if (!p) return; g(p, ...)`; `if ((c = s[i]) != 0)` with
    `u8 c` (func_0204a954, batch 413).
  - a constant shared with a preceding `str` or `mov r0,#K`: `f(p, 1)`;
    a pointer shared with a preceding global store:
    `func_0200a640(data_0211ede0)` fixed 20 differences in
    func_02009e18 (batch 604);
    a hidden 0: `f(b, 0)` (func_020fa2ac, batch 424); a dead `mov r3,rX`:
    a hidden 4th arg; a pool register live at the `bl`: a pointer arg
    (batch 405); a bitfield word in r0: the struct by value (batch 404).
- r1/r2 left untouched: pass an uninitialised local
  (`u32 u; f(0, u, p, d);`) or call an unprototyped `extern void f();`.
  Different arg counts at different sites: `extern s32 f();`.
- Message handlers: r2 used while r1 looks dead means msg is live;
  declare callees and fn-pointer fields `(self, msg)`. Dispatcher thunks:
  `return f(self->p + A, self, (u8 *)self + B, msg)`.
- An unmodified r1 returned on the default path: an unused 2nd param.
  Unused 5th/6th stack args show as offsets 4 higher than expected: add
  dummy params. A hidden arg can fix scheduling far from the call
  (batch 406).

### Callee result left in r0; return values

- An `and #255` before storing a shifted channel byte can come from a
  separate full-width argument to a later call. In func_02087d20, keep
  s32 red/green/blue temporaries, copy them to the address-taken u8
  outputs, and pass the full temporaries to func_020859f0. Its three
  channel arguments were missing from the draft (batch 606).
  Conversion guards/consumer caveat: [rules](research/mwccarm-instruction-selection.md).
- `return func(...)`; a result still in r0 across trailing stores:
  `s32 r = f(v); store; return r;` (batch 331).
- A stale r0 on an early out (`popeq`, no `mov r0`): the function returns
  the pointer (`return o`), from a search loop not the index (batch 333).
- Struct returns: two s32 is `s64`; 16 bytes (`V4 f(O *, s32)`) and 64
  bytes (`M44 f(...)`) use a hidden r0 return pointer.

### Register swap between locals or params (lifetimes on)

- Start with `python3 tools/xray.py FUNC [SRC]`: the compiler's own
  allocation (patched mwccarm), each virtual register with its variable,
  our and the ROM's register, the coloring order and why, and what-if
  renumberings or dropped overlaps that fix the mismatches. Model
  (docs/research/mwcc-regalloc.md): simplify sweeps vregs in ascending
  number; within a sweep the higher number is colored earlier and gets
  the lower callee-saved register. Numbering: params, then `@N` temps (a
  local's later live ranges; colored earlier: those of the variable used
  first in the code, and within one variable the last range in code;
  `opt_lifetimes off` keeps a reused local whole; other @N temps remain),
  then cross-block locals in reverse
  declaration order (each one's first range in code order only), then
  codegen temps (incl. locals used within one block) in code order. A vreg
  with degree >= K (14) waits for a later sweep, i.e. is colored earlier.
  func_ov012_0213633c 13 -> 2: v had to drop overlaps to simplify first;
  func_020e40bc (banjo) matched by merging values into one local.
- A constant the ROM keeps in a later callee-saved register than a loop
  counter: the code generator's constant temp is numbered above every
  local. Hold it in a local under `#pragma opt_propagation off` (u8 for a
  byte store, else an extra `and`), and count the loop with a variable
  whose first live range is that loop (func_020fe260).
- A param the ROM colors first (lowest callee-saved register): its degree
  must reach K (14). Separate locals instead of reusing params, without
  `opt_lifetimes off`, then order the locals' declarations
  (func_020faea8).
- An instruction short where the ROM keeps a value in a callee-saved
  register (e.g. `ldrb r5,[r6,#1]` ... `mov r0,r5` around a call): the
  original reused an existing local instead of declaring a fresh one.
  Reuse the earlier local of the same type whose last use comes before
  (`nm = r6->b1;` instead of `u32 s; s = r6->b1;`); search.py's mutate
  mode tries these merges. Closed three size gaps in func_020e40bc
  (batch 939, far-big team pilot); func_020a88d8 180 -> 167.
- Replace raw byte offsets and integer list handles with a verified node
  layout and typed list-head pointers. In func_020ee5f0, the Q layout
  shared with func_020415ec/func_02041624, plus the exact two-argument
  func_020a18a4 declaration, matched the g/r allocation (batch 608).
- In a multiply loop, delaying the second input load until after the
  first product can rotate the temporary registers without changing
  instruction order. This matched func_02036640; no intervening store
  occurs between the old and new load positions (batch 605).
- A flat initializer's subobject cursor in ip instead of a callee-saved
  register can need nested block types and separate typed pointers. In
  func_ov004_021339e0, `match.py siblings` found
  func_ov006_02133be8: its 0x24/0x28 blocks and separate pointers matched
  after preserving the target's padding to fb0 (batch 602).
- Default colouring (no loops): the first-defined local gets the highest
  of r4-r10, params highest of all; compiler temps are coloured first.
- Assignment order, not declaration order, often decides: move a local's
  assignment point; `a = b = 0` vs `b = a = 0` swaps registers. A variable
  assigned twice splits into two webs: use a call result directly
  (`a->p = f(x, 0x10)->w14`).
- Reuse before permuting: the param as loop variable
  (`if (a == 0 || (a = a->f) == 0)`) or later temp (`id = f();`,
  batch 422). The reverse also occurs: a fresh loop counter (batch 438), a
  param copy declared last (`th = thr`, batch 413).
- When the ROM colours a local like a param, add an unused param and use
  it as that local (func_0202d890, batch 411).
  First verify every use has an explicit preceding assignment on every
  path, and that the original/generated prologues overwrite the incoming
  register without reading it. Batch 662 verified this for p8/k in r2/r3;
  adding a live, undefined incoming value is not an equivalent rewrite.
- Spellings that recoloured: `g = (u8 *)za;` merges za into g (batch 442);
  `nxt = cur; if (...) nxt = ...;` (batch 435);
  `t->f14 = c ? (void *)fnA : (void *)fnB;`; `void *p = &glob;
  ((G *)p)->f`; `u32 a = f(..) & 0xff;` at the declaration (batch 311);
  `s32 m = (u8)(x - 1)` (batch 417).
- Loops: two loops sharing one index register need one reused counter
  (batch 419); branch-local counters from the shared zero
  (`j2 = k; i2 = k;`) plus a declaration x pragma climb (batch 433).
- Rotated temps in a loop with the instruction order already right:
  func_02036590 matched with all reads done first, one u32 local per
  value in the order a=in.x, s=p.s, m=a*s, px=p.x, b=in.y,
  sx=px+(m>>12), c=b&mask, py=p.y, then the stores (mwccarm-rnd
  predicted that order from the allocator's captured graph).
  func_02036690 matched the same way: the ax load before the y
  multiply-accumulate, the b->x product repeated in each sum, the az
  load just before the z one, with propagation off.

### Register swap under opt_lifetimes off

- Split a pointer reused by sequential scan phases into one local per
  phase, keeping each reload at its original loop-condition label. This
  matched func_ov007_021380c8 (5 -> 0) and func_ov007_02138278 (3 -> 0)
  with unchanged struct layouts, memory accesses and loop bounds
  (batch 818).
- `search.py`'s wide mode tries these respellings (signed long and both
  full-range enums for each eligible s32 local, unsigned long for u32);
  from the plain-s32 drafts it rematched func_ov007_02136304 (4 -> 0)
  and func_01ff98bc (24 -> 0).
- A reused signed loop/threshold local can match as
  `enum { I_MIN = -2147483647, I_MAX = 2147483647 } i;` instead of s32.
  In func_ov007_02136304 this kept the later loads in r4: the verified
  full struct layout alone scored 4, then the enum matched with lifetimes
  and strength_reduction off. Signed long and register spellings stayed
  4 (batch 603).
- Clipping coordinate stores can need both natural x/y store order and
  an existing integer temporary declared as an enum with
  `MIN = (-2147483647 - 1), MAX = 2147483647`. This matched
  func_01ff98bc with enum t; func_01ffa5b4 also reuses enum a2n for the
  final x3/y3 loads. Both use lifetimes, strength_reduction and
  propagation off; natural order alone did not match (batch 604).
- Adding an unused local changes colouring under lifetimes off (one went
  4 -> 46), so dummy declarations are a search lever (batch 461).
- `#pragma opt_lifetimes off`: first-declared locals get the lowest
  callee-saved registers, register params after the locals (last param
  lowest) (batch 440). Hoist block-scoped temps to function level, then
  permute (batch 340).
- Big functions: lifetimes + propagation off, locals declared in the
  ROM's r4..r11 order. Params in low registers with locals in r4-r11
  (formerly open): copy params into locals declared in ROM order (exact
  0x600-byte match); a param in r4 ahead of locals: `s32 a = a0;`
  declared first, common_subs off too. State-machine switches: try
  lifetimes off (+ propagation off) on the whole file first (61 -> 0).
- A ROM register holding several values is one source variable: merge
  with casts (batch 432: 58 -> 0). Which variable a loop reuses matters
  more than declaration order (batch 429).
- A block temp (`{ s32 xx = base + i; ... }`) gets a scratch register.
- `*p++` in an expression pushes p to the highest register; `*p; p++;`
  restores declaration order (batch 434). `list[i++] = x` pushes i to the
  lowest; `list[i] = x; i++;` restores it (batch 444).

### Hoisted base or offset in the wrong register or place

- Write bases and offsets inline at each use, not as a named local:
  `a->f5fa4` not `p = a + 0x5000`; `self + 0x11008` not
  `k = self + 0x11000` (batch 334); `base + 0x4c0 + 0xc000` (batch 436:
  96 -> 4); then re-sweep pragmas (batch 405).
- To keep a base+const mwcc folds, assign it again at the call
  (`f(q = &o->q, ..)`, batch 414); an offset stays a separate add only when
  held in a variable under propagation off (batch 410).
- `add rX,base,#2; ldrb [rX,idx]` (formerly open, solved batch 354):
  propagation off plus `u8 *q = (u8 *)s + 2; q[i]`.
- `add rX,base,#0x11000; ldr [rX,#8]` needs struct padding to 0x11000, not
  a cast; `add r6,r5,#0x198; str [r6,#0x410]` is a nested struct
  (`&s->sub`); a missing pad gives `base+0x500` forms.
- `#pragma opt_common_subs off` recomputes `a+m` after calls;
  `#pragma opt_loop_invariants off` stops hoisting `e + x*4`. A named
  `u8 *b = (u8 *)&x;` just before a loop hoists above the guard.

### Loop-init and preheader order

- In func_020abb60's read-only slot search, inline the global base in
  `q = &((Slot *)*(u8 **)&data_0213050c)[k]` instead of assigning a named
  base before the loop. This matched with the draft's existing four
  optimization pragmas (batch 607).
- `mov rI,#0`, a hoisted `mov rX,#stride` or a base add in the wrong order
  (formerly open):
  - loop_invariants off with the global inline in the loop
    (`&data_0213050c->b[i]`, `i < data_X.f76c`; eight in batch 419), plus
    strength_reduction off (func_ov006_02132fc0, batch 340).
  - re-assign the loop base after the label (`body: d10 = d + 10;`) so it
    is hoisted after the counter copy (batch 444).
  - assign a hoisted base or constant after `i = 0;` (or in the body under
    propagation off) (batch 421).
  - split a truncation around the counter init:
    `t = a3; t <<= 16; t >>= 16; i = 0; z = i;` (batch 401);
    `x = a; y = b; i = 0; x &= 0xff; y &= 0xff;` (batch 406).
  - move `i = 1;` past a predicated `if (n == 0) n = 0x10;` (batch 412);
    an early `p = 1;` above `if (n == 0) return;` (batch 439).
- `if (flag) ...; i = 0; goto cond;` keeps mwcc from branching over the
  loop setup (batch 313). `u8 n; ... n++` stops folding the initial 0.

### Loop shape

- Every loop the ROM enters with `b cond`:
  `goto cond; body: ...; cond: if (...) goto body;`; with `continue`:
  `goto cond; body: ...; next: i++; cond: if (...) goto body;`; test first:
  `w: if (cond) { body; goto w; }`; mid-loop exit:
  `for (;;) { ...; if (x) break; ... }`.
- Tail `blt body; b exit`: a dead `p = 0;` before `goto exit`
  (batches 315, 401); a dummy `else { r = r; }` flips
  `beq top; b out` into `bne out; b top` (batch 343).
- Dead loops the ROM keeps: a volatile bound (`((volatile O *)o)->h14`)
  plus the goto form; a dead `if (i < n) return;` after it (batch 423).
- Test reloaded each iteration: `((volatile Tab *)t)->n`. A loop-invariant
  null test split into two loops: one loop with
  `if (l != 0) e = l->arr[i];` (batch 443).

### Mul- or lsl-indexed table loops

- Recompute an inner array field directly instead of using an outer
  element pointer: `arr[i].f10[j]` instead of `ep->f10[j]` matched
  func_02072af0's scratch rotation with strength_reduction, propagation
  and loop_invariants off (batch 606).
- A 2D cell array may need a flat element struct and direct field
  indexing. In func_0208e49c, the verified sibling layout
  `Cell { s16 x; u16 b0 : 1; }`, `o.v[j][i]` accesses, and
  strength_reduction off with loop_invariants off matched the scratch
  register rotation (batch 607).
- To keep the byte offset saved and the element pointer in a scratch
  register, spell a four-byte copy as `u32 off = (u32)i * 4; E *to =
  (E *)((u8 *)p + off); *to = to[1];` (or `to[-1]`). This matched both
  func_020f1f18 loops with strength_reduction off added to lifetimes and
  loop_invariants off. Its verified counts keep the offset bounded
  (batch 608).
- Keep `lsl #N` / `mul` indexing: `#pragma opt_strength_reduction off`
  plus the goto form (every such loop in ov012).
- Base/mul register swap (formerly open "base below mul", func_020237fc):
  repeated `tab[i].x` instead of a pointer (batch 331); the base inline,
  `*(u16 *)((u8 *)q + 0x66 + i * 0x38)`, with propagation off
  (batch 403); test `data.t[i].a` then `e = &data.t[i]`, lifetimes +
  propagation off (batch 410).
- A repeated `i*stride` mul being CSEd: `ents[(u32)i].f` (batch 444:
  76 -> 8). Raw offsets as a typed array (`E e[6]; e[i].busy`) under
  lifetimes + loop_invariants + strength_reduction off (batch 424).
- `i` in a lower register than the mul result (formerly open,
  func_02031c98): a zero local stored in the body and re-set to 0 in
  the loop test before each iteration, `if (i < 2) { z1 = 0; goto body;
  }`, as sibling func_02032bb8 does (batch 947).

### Instruction order (scheduling)

- `python3 tools/xray.py sched FUNC`: the compiler's own scheduling
  decisions against the ROM's order. It runs before register allocation
  (again after it for blocks changed since): per cycle it takes a due deadline, then more successors made ready,
  then greater height, then current program order. Before allocation only,
  rank breaks height ties and high pressure favors freeing registers. "Not ready yet" names the
  dependency (often a store that must follow a load in source order).
- A block is scheduled again after allocation only if a later pass added
  or deleted an instruction in it, typically a copy deleted because both
  sides got the same register. When sched says that pass gives the ROM's
  order, give the block such a copy (`f(8, o->b = 6, 1)` for `o->b = 6;
  f(8, 6, 1)`, func_ov011_0213f77c).

### Store order and duplicated stores

- Never duplicate MMIO writes for a lower score. A batch 611 search
  duplicated a `vu32` FIFO write because the old barrier recognized
  only literal `volatile`. Search now resolves local/shared-types typedef
  chains and fixes executable statements and initialized declarations
  when volatile markers occur. Safe uninitialized declaration searches
  remain; review every result, including results from older processes.
- A dead duplicate of the store that first creates a constant's register
  (`s.f0 = 1;` / `t.h = 1;` twice, or a repeated `s.w4 = 0;`), then the
  stores reordered (batches 407, 408, 424); order alone can score worse
  until the duplicate is added (batch 407).
- Chains set store and mov order: `o->a = o->b = x`;
  `a = b = c = d = e = f = 0`; split a chain when the ROM reloads one
  value from the stack. `V s = {0, 0, 0, 0};` beat explicit zero stores.
- Store then reload: `n->x = f(); r = n->x;`; `t = buf[i] = f()`
  (batch 434). Move a store above the call producing the next value.
- Duplicate a shared store into both arms of a diamond, or store in each
  switch arm instead of at the join (batch 426).
- Volatile: `((volatile T4 *)&t)->b[k]` on two byte stores (batch 424);
  `((volatile El *)e)->f29 = 0` stops adjacent bitfield-store merging.
- Search: shuffle or hill-climb the stores, allowing one duplicate, scored
  with `match.py score` plus a size penalty (batches 408, 433); never move
  a line across a call or label (batch 426).

### Load/store order across globals (aliasing)

- A constant load or store at byte b, width w of a global array or struct
  may alias when its declared size < 2b + w (the alias builder doubles
  the offset; also an address-taken stack struct, not direct stack
  accesses, masked indices or `T x[]`). search.py
  tries sizes on both sides of each threshold (mwccarm-rnd, func_020eae64).

- Two ordering constraints can need paired volatile accesses. In
  func_0210b2c0, a block-local row pointer loaded through `volatile A *`
  and the first table load through `const volatile u16 *` matched
  together; either alone did not. In func_0210e4cc, inline global-base
  f24 addressing plus volatile f1c/f20/f24 accesses fixed allocation
  and scheduling together (batch 609).
- In func_0206776c, splitting `r5 = field & 255` into `r5 = field;
  r5 &= 255;` retained the ROM base-pointer reloads and store schedule
  across six repeated u8 result blocks, with the existing five
  optimization pragmas off (batch 636).
- In func_02084284, make the result global store volatile, then load the
  byte count and target word through volatile accesses in that order
  before the final call. In func_0208817c, a volatile read of the local
  struct's fourth byte and of the global f48 word, with the f4 store
  delayed until after f20, matched the stack/global schedule (batch 606).
- Zero stores interleaved with another global's store: preserve the ROM's
  field order and try making both that global store and the final struct
  store volatile. In func_02084408, `f18`, `f14`, `data_0211c9a8`, `f4`
  matched with the last two stores volatile (batch 601).
- A neighbour array written as an offset of the previous symbol,
  `((u16 *)(data_02132bd8 + 10))[i]` instead of data_02132c00, kept the
  ROM's str-before-lsl order (two matches, batch 460).
- `extern const T tab[]` lets loads hoist above a preceding store;
  `extern T sym[]` indexed (`g[2]`) instead of a scalar or padded struct
  fixed pool order and loads above stores to another global
  (batches 419, 423).
  This also works for an anonymous struct: `data_02128014[]` with `[0]`
  accesses fixed the request-handle load/base ordering in func_02025cbc
  (batch 604).
- A struct-typed extern (`extern G data_X;` with `.h0`, not `extern s16`
  plus a cast) makes fields disjoint (batch 426); `y = data_X;` with
  `extern S4 data_X;` gives the paired ldrb/strb copy (batch 439).
- Neighbour symbols that are fields: data_0212f098 = data_0212f054+0x44,
  `((u32 *)((u8 *)&data_0212f054 + 0x44))[i]` (batch 418);
  `((E *)&data_0212f0dc[0].b)[i].a` (batch 437); data_0212ef62/63/64 as
  one `{u8 a; u8 b; u16 c;}` array (batch 417).
- Sort comparators loading `*a` by ldrh, `*b` by ldrb (func_020c0450
  family; formerly open, solved batch 405, again 420):
  `E *pa = &data_02131168->e[*a]; E *pb = &data_02131168->e[*b];`
  comparing `pa->X` with `pb->X`, file-level propagation off.
- Volatile reads: `volatile G *` stops reuse of a cached global pointer;
  `((void *volatile *)p)[0]` for `ldr r2,[r0]; cmp; ldrne r0,[r0]`;
  `((volatile T *)o)->flags` in a static inline BOOL helper.
- A callee result in a temp (`q = f(G); g(q, G + 0xac)`) stops caching the
  global in a callee-saved register. After a call: read the field into a
  local, store the call result, then the local, propagation off
  (batch 427).

### Literal pool entries

- Pool order is the source order of first reference: `G *g = &data_X;`
  before an early return; both addresses into locals first
  (`s = &data_A; pp = &data_B; a = s->f; *pp = q;`) with propagation and
  common_subs off (batch 331).
- Bare constant from the pool with no relocation (formerly open):
  `extern char abs_0000000b[];` (the exact word), pass
  `(s32)abs_0000000b` (src/main/func_0208aac4.c); `ldr r0,=0` is
  `(void *)abs_00000000`. A non-immediate may just be a literal
  (`u16 k; for (k = 0x195; k <= 0x1a6; k++)`, batch 417).
- Two pool entries for one symbol (formerly open, solved in
  func_020ab68c): the second through a neighbour plus offset
  (`data_0211d2b4 - 8`).
- Stop `sym+0x44` getting its own pool entry:
  `G *g = (G *)(u32)&data_X;` then `g->field`;
  `extern struct { u32 pad[8]; u32 n; } sym;`.

### Constants

- `add rB, r0, #0xaa0` once, then `add rX, rB, #0x1000` at every use:
  the source used one pointer with the combined offset
  (`q = f() + 0x1aa0;`), which is not an ARM immediate, so mwcc splits
  it. A draft that adds the second part at each use (`b + 0x1000`) gets
  the registers wrong; `(T)(f() + 0xaa0) + 0x1000` does not help either.
  search.py's mutate mode tries the fold (func_02098fec 8 -> 0,
  func_020bdd30 14 -> 6).
- Constants mwcc hoists itself (0, 0x1c; non-immediates such as 0x195
  built from one pool word) match only as plain literals without
  propagation off; then permute statements (batch 436: 305 -> 125).
- A constant the ROM keeps in a register needs a local under propagation
  off: `u32 one = 1;`, `u32 base = K;`,
  `{ s32 a3 = 3; f(p, 0xd, a3, 0xc, 1); }` (batch 343).
- Zero copies: `void *z` with `(u32)z`; `u32 z; z = 0;` before the first
  store under propagation off (batch 410). With file-level propagation
  off, pass a literal 0 at a call that grew (batch 316).
- Folding: propagation off stops `v = 0; ...; b->f = v` and `w - idx`
  folding; u32 locals stop `x += 0x80; x - 0x200` becoming one sub
  (batch 416). Split constants: `*p = -v; *p += 0xff; *p += 0x7f00;`;
  `w = id; w += 0x55; w += 0xfe00`.

### Conditional moves and bool selects

- A `moveq rX,#0` that must keep the variable's register: under
  propagation off, `v = (u8 *)(v && 0);` in the predicated then-arm
  (batch 460).
- A clamp of a call result stored to a field: `o->f = f(); o->f >>= 12;
  if (o->f > K)`, not a local (batch 459).
- Log theory: a straight-line `f = (x != C)` diamond is always ne-first;
  eq-first appears when the join has an extra predecessor (loop with
  break, outer if, switch with a default).
- eq-first `moveq #0; movne #1` (open until batch 316; confirmed in 333,
  407, 408, 427): `fl = g() == K ? 0 : (fl = 0, 1);` with file-level
  `#pragma opt_propagation off`. Covers the case-8 `cmp r0,#1` selects
  (func_ov011_0213c79c, batch 408). Between locals:
  `v = i == idx ? 0 : (v = 0, 1)`; into a bitfield:
  `{ u8 fl; fl = c == K ? 0 : (fl = 0, 1); t->a = fl; }` (batch 427).
- ne-first `movne #0; moveq #1`:
  `switch (x) { default: v = 0; break; case 0: v = 1; }` (batches 315,
  316); for a flag arg keep the other call result in its own local
  (batch 315).
- Bool returns: ne-first
  `switch (f()) { default: return 0; case 0: return 1; }`; eq-first
  `static inline BOOL z(a) { return f(a, 6) == 0; }` or
  `if (f() == 0) return 0; return 1;`.
- Inlined bool helpers followed by `cmp #0`: `tst; movne 1; moveq 0`:
  `static inline chk(id) { return (f(id, 8) & M) != 0; }` (a local flag
  does not work); `cmp; moveq #1; movne #0`:
  `static inline s32 f(P *p) { return ((volatile P *)p)->b1 == 2; }`;
  `movge #1; movlt #0`: `static inline BOOL f(void) { return call() >= 0; }`.
  A static inline called from another is not inlined:
  `#pragma always_inline on` or a macro (batch 444).
- Bool stores: `switch (v) { default: o->f = 1; break; case 0: o->f = 0; }`;
  `if (c == 0) f = 0; else f = 1;` gives `biceq; bicne; orrne`.
  Flag args `(b >> k & 1) ? 1 : 0` instead of `!= 0` (batch 329).
- abs sign flag for func_0201f134 (ROM `movmi #0` before `movpl #1`;
  formerly open across ~35 spellings and every compiler version):
  `m = n; f = n < 0 ? 0 : (m = n, 1); if (m < 0) m = -m;`, pass m and f
  (func_0201fe48, func_0201f6a8). Write every later use of n as m, with a
  separate `m = n` local; for a ROM re-test `cmp rN,#0; movge; rsblt`
  write `m >= 0 ? m : -m`. A store between movmi/movpl:
  `e->fc = f(); m = e->fc;` plus propagation off (batch 416). Check the
  real 4th arg first (batch 443).

### Branch layout, early returns, predication

- An outer `type == 8 || type == 12` guard can still retain an inner
  `else if (type == 12)` comparison in the ROM. Keep that explicit arm
  instead of reducing it to `else`: func_ov013_021362c4 matched with
  that test, a bottom-tested 16-callback loop, and declarations `t`
  before `r5`, `r11` before `src/r8/r9` under default pragmas (batch 610).
- A redundant nested test can retain otherwise removed trailing mode
  comparisons: `if (a->mode == 2) { if (a == 0) goto n; goto n; }`.
  Both inner paths have the same destination; this matched both dispatch
  blocks in func_02086e90 (batch 606).
- Early returns: `if (c) { body } else { return X; } return 0;`;
  `if (c) { ...; return 0; } return 1;`; `if (a || b) return;` avoids
  predicated returns; a duplicate epilogue: route through `goto end`
  (batch 354).
- Stop predication of a short else: invert the test, reorder the else-if
  chain or swap the arms (batch 329); `switch (x & 3) { case 1: ... }`
  stops a predicated `ldrbeq` (batch 343). bgt vs ble only: swap the arms
  and invert the condition.
- A ROM branch into another arm's trailing compare: shared code after the
  if/else (batch 440). A shared `bl; pop` tail: one call after the
  if/else with the differing arg in a local.

### Compare chains and compare operand order

- `cmp 4; cmpne 6; cmpne 5` (`||` and switch merge adjacent values into a
  range test): `if (v != 4 && v != 6 && v != 5) goto go; return 1; go:`;
  for `v == 0 || v == 5 || v == 6`:
  `if (s != 0) { if (s != 5) { if (s != 6) goto go; } } return; go:;`.
- `bne` to a separate return: `switch (c) { case 4: case 5: case 6:
  return 0; }` (batch 314); `switch (x) { case 0: case 7: ...; default:
  ... }` gives `cmp 0; cmpne 7; bne`.
- `cmp` operand order: read the field into a local first
  (`w = e->ids[j]; if (w == id)`); `(h = g->h106, h != idx)` gives
  `cmp r2,r6`, `(h = g->h106) != idx` `cmp r6,r2` (batch 429);
  pointer-typed locals (`void *s4`) flip `cmpne r0,r1`.

### Switch and jump-table shape

- A jump-table entry that targets another case's trailing `b end` (which
  mwcc normally threads straight to the end): `case 12: if (o == 0)
  break; break;` keeps the case block alive (func_ov012_02135218, batch
  461). An empty `if (x) {}` or a dead goto does not.
- `cmp r0,#2; beq A; cmp r0,#6; b end` is a switch with an empty
  `case 6: break;`. A table with more entries than used cases needs an
  explicit empty `case N: break;` at the top index.
- Empty cases branching straight to the pop: `return` in a non-void
  function, `break` in a void one; a void function ending in a switch
  needs `break` in every case.
- Case bodies in ROM address order, not table index order (script it for
  giant switches); reorder bodies, not tests (batch 353). An 8-byte size
  excess often means a redundant `default: return`. Fix the default
  target first (`case 0: case 1: case 2: default:`, batch 411).
- Split-pivot mismatch (formerly open; func_0206a5c4): explicit gotos in
  the ROM's compare order (`if (c > 12) goto A; if (c >= 12) goto L6;
  ...`), each leaf test a tiny `switch (c) { case K: goto L; }`, bodies in
  labelled blocks ending `goto Lend`.
- Switch expression: for `sub #0x36; sub #0x300` use the full constants as
  labels on the raw u16; 0x4000xxxx cases need a signed s32;
  `switch (nv & 0xff)` closed a 4-byte gap (batch 362).

### Narrow types, truncation, sign extension

- `u16 n = f()` truncates at once; the ROM often keeps `u32 n` and casts
  `(u16)n` at the use. Assign both branch results straight into the u16
  so one truncation sits at the join (batch 434).
- Params: `u8` params drop an `and #255` before bitfield stores; a u16
  param stops re-truncation before `strh`; u8/u16 params change stack-arg
  loads and prologue copies (batches 403, 425, 435). A param stored at
  entry and reloaded on first use is usually narrow (batch 413).
- Callee prototypes: an `s8` trailing param stops hoisting the
  sign-extension out of a loop; u32 instead of u16 removes a truncation at
  the call; when the ROM extends at the call, declare s32 and cast
  `(s16)x`. Copy matched siblings' u8/s8 prototypes (batch 404).
- `(u32)(u8)a` as an arg puts the `and #0xff` before the other arg setup
  (batch 403); a u8 temp for a 5th (stack) arg (batch 404).
- Shifts: `u32 t = (u16)(o->ec >> 1)` gives `lsl #15; lsr #16`;
  `(s16)(w >> 1)` on a u32 `lsl #15; asr #16`; `u32 s = (u16)(a << 1)`
  keeps `a<<17` (batch 421); `((u32)h << N) >> 31` gives lsr,
  `(u16 << N) >> 31` asr; `u32 ci = c & 1;` gives `and #1` (batch 355).

### Bitfields and flag words

- Bitfields are LSB-first. Getters with `lsl; asr #31` need `s32 f:1`;
  setters match with `u32 f:1`; mixed: read `s32 b:1`, set through a
  `u32 b0:1` struct cast, `*(u32 *)&fl |= N` for one orr/bic.
- A u32 bitfield `id:16` gives the double lsl/lsr; `u8 f:1` reads with
  ldrb; shift-only tests are `u8 lo:4; u8 f:3` structs. Whole-word
  `str 0`: `*(u32 *)((u8 *)o + off) = 0`. Plain u8 ops
  (`p->f &= ~3; p->f |= 1;`) beat 1-bit fields in some functions.

### Multiply, mla and fixed point

- FX matrix code: products in natural order (`x*m0 + y*m3 + z*m6` with
  `(s64)` casts and `>> 12`); a translation add needs `(s32)(...)` around
  the shifted s64 (else `adds`); a negation needs an s32 temp.
- Rounded FX multiply (`smull; adds #0x800; adc`) only through a helper:
  `static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }`
  Cross products: the macro form with
  `t = fxm(B); t = fxm(A) - t; o->x = t;` (batch 423).
- mla operands: in `x = p1; x = p2 + x;` p2 is the standalone `mul` and p1
  folds into the `mla`; write the ROM's mla operand first (batch 412).
  `#pragma opt_common_subs off` stops `smull` turning into `umull` + `mla`.
- Operand order: mwcc evaluates the right operand of `+` first; put calls
  in separate statements (`q = f(c); r = g();`); split `w = i + w` into
  `w2 = i + w`; accumulate into the other operand
  (`w += t; base += w / 10;`, batch 311).

### Runtime helpers and soft float

- Check soft-float comparator flags for NaNs. In
  ov003_0213a300, ROM `_fls`/`BLO` skips only strict less; unordered enters
  the body. `!(acc-last < 4096.0f)` preserves this; `>=` selects `_fgeq`
  and incorrectly skips unordered. Keep duplicate FP operations and their
  order; Draft59/+12 to48/exact (batch962).
- `_u32_div_f` at 02019f48 returns quotient in r0 and remainder in r1.
  When both are live, an `extern u64 _u32_div_f(u32, u32)` view captures
  the pair: low32 is quotient, high32 is remainder. Its zero-divisor
  path returns the original dividend and remainder0. In 0210ea44,
  retaining that behavior for a wrapped power of ten, byte counters,
  and explicit unsigned coordinate arithmetic reached unmatched4/+4;
  native modulo with a possibly zero divisor was rejected (batch813).
- Narrowing a proven modulo256 local counter can still change arithmetic
  promotions. Keep `f * (u32)n` when the ROM wraps full-word coordinate
  multiplication; `f * n` with a byte n can introduce signed overflow
  for full signed d/f inputs (0210ea44, batch813).
- For LSL8/ASR16 results whose low16 bits alone are packed, those bits
  are `((u32)v >> 8) & 0xffff`. Cast a u16 high half to u32 before
  shifting16; its ordinary int promotion can otherwise overflow.
  These full-domain spellings retained every MMIO write in the ov000
  vertex builders; 01ffb53c reached unmatched74/+8 (batch813).
- Check output-writing preconditions before assuming a getter initializes
  stack locals. 0208fac0 leaves its two halfword outputs untouched when
  data_0212eea8 is null or its header is below2. The original 01ffc3f8
  and 01ffcab4 callers still read those slots. Preserve that inherited
  path and record the active-cursor precondition; do not add zeros or
  claim unconditional definedness (batch813).
- Operators call helpers by name; calling one by its func_ name only
  reproduces plain add/sub/mul/div, and `sum = sum / cnt` gives a
  different register web than calling `_s32_div_f` (batch 333).
- `v *= 10.0f` puts v in r0 for `_fmul`, `v = c * v` the constant; one
  shared `_ffix`: `(s32)(c ? a : b)` with one cast. fdlibm code: plain
  double C with `HI(x)`/`LO(x)` macros. main 0x02017e1c-0x020197cc is the
  soft-float runtime (hand asm): skip.

### Stack layout and spills

- Slot order (StackFrame.c's assign_locals_to_memory, checked on ARM):
  passes by size, objects of at most 1, 2, 4, 8, ... 512 bytes, then the
  rest; each pass takes the locals list in order (declared locals
  last-declared first) from offset 0 up. So a smaller object sits lower
  and the later-declared of two same-size locals sits lower. Spill slots
  (registers that ran out) come first, one per spilled vreg in ascending
  vreg number: swap two spill slots by swapping the vregs' numbering.
  `python3 tools/xray.py slots FUNC` names each slot (variable, spilled
  vreg) and the ROM's offset for it.
- An extra or swapped spill slot can be a CSE temporary from a sign
  mismatch: func_020c52a0 passed `s32 m` to an extern declared with a
  `u32` parameter; declaring the extern as its callee defines it (`s32`),
  with `u8 *q` declared last, removed the temporary's slot and matched.
- A stack-slot swap can depend on narrow callee parameters and the
  local's declaration type together. In func_020663d0, y was already
  assigned `(u8)`; use the verified byte callee arguments, then declare
  `u32 x; u8 y; u32 v10, e, flag;` in that order. This removed redundant
  call truncation and matched the x/y stack slots (batch 606).
- Arrays of at most 64 bytes go lowest, in reverse declaration order;
  bigger arrays above. Spill-heavy functions match with locals declared
  in the ROM's slot order (first-declared highest).
- Fixed adjacent slots mwcc reorders: one local struct in slot order;
  other address-taken objects as separate locals in reverse memory order.
  Two u8 out-params: `u8 pr[2]` passed as `&pr[1], &pr[0]`.
- A local struct whose address is never taken is scalarised: spilled
  fields need separate declarations permuted for slot order (batch 437:
  147 -> 0).
- `#pragma opt_lifetimes off` puts spilled locals at the ROM's slots
  (`volatile` locals land wrong); spilled hoisted temps take slots in
  declaration order (batch 359); turn hoisted `a+K` bases into explicit
  locals, leaving one inline (batch 435).
- Stack traffic: a dead `str r0,[sp]` of a call result: `volatile` local
  plus a temp (`rr = f(); a0 = rr; o->f = rr;`); a stack param reloaded
  after a call: `*(volatile s16 *)&d`; reloaded only when needed:
  `m = *(volatile s32 *)&param;` before the loop (batch 434).

### Struct copies and by-value structs

- In func_ov004_0213d284, copying the verified two-halfword struct as
  `*dst = *src` loads both fields before either store; declare the copy
  counter before its cursor pointers to match the loop allocation. With
  the ROM switch-body order and loop-exit clamp store restored, adding
  loop_invariants off to lifetimes and strength_reduction off fixed the
  last mov-immediate/literal-load scheduling swaps (batch 661).
- For a swapped source/destination cursor in a small struct copy, declare
  the destination pointer before the source pointer in the branch, then
  write `*dst = *src`. This matched func_020ecbb0's 27-byte copy with
  propagation off; the reverse declaration order retained the swap
  (batch 608).
- 64-byte assignment gives 4x `ldm!/stm!`; 12 bytes ldm/stm; 8 bytes two
  ldr/str (as s64: ldm/stm); u16 pairs
  `typedef struct { u16 a, b; } Pt; *(Pt *)out = *(Pt *)in;`.
- By-value: `typedef struct { u32 h, a, b, c; } Hd; f(Hd s)` gives
  `push {r0-r3}` plus `ldr rX,[sp]`; a param whose address goes to a
  callee also gives `push {r0-r3}`. Variadic va_start:
  `ap = (char *)((u32)&fmt & ~3) + 4`.

### Addressing mode and load operand order

- In func_020c4364, rewriting `p[i * 2 + 1]` as `(p + i * 2)[1]`
  removed seven extra LSLs. Splitting the grid-base constant and searching
  declarations reached49/exact from114/+32 (batch959), with the same byte lvalues.
- Group integer offsets before adding the pointer: `p + ((x << 5) +
  (y << 2))`, rather than two pointer additions, restored the swizzle LSL
  in func_0205691c (36/-4 to34/exact, batch958).
- `*(u8 *)(idx + base)` vs `base[idx]` flips `ldrb rX, [a, b]` operands;
  a 2D extern array (`data[idx][i]`) fixed `[r6,r4]`; swapped add
  operands on a byte index: `((Row *)((u8 *)p + 0x208))[a].b[idx]`
  (batch 314).
- `E *p = &tab.e[i]` gives `add r2,r1,r3,lsl #4`; byte pairs
  `((u8 (*)[2])out)[k][0]`; `*(u16 *)((u8 *)map + ((i + K) << 1)) = v`
  stops `add base; strh [r,#imm]` (batch 428).

### SDK, MSL and GX source shapes

- In func_02032f64, `#pragma opt_dead_code off` retained the ROM's
  empty counting `for` loop; a goto form lost it. Typed header and
  neighbouring-slot views preserved full indexes and the original loads.
  The retained draft remains unmatched at aligned score 6 (batch 611).
- In func_02036454's byte blend, keep `iw` as a full u32 word and cast
  it to s32 at every product. Preserve signed sums and right shifts;
  a separate `u8 ab = b[3]` after the first alpha product, with
  propagation off, matched the final scratch allocation (batch 611).
- A transition from SMULL to UMULL can be signed64 operand lowering,
  not unsigned trig values. In func_ov000_01ffd76c, keep signed32 trig
  locals and the early32x32 rounded FX products, then introduce explicit
  signed64 copies in the ROM's sign-extension order for the remaining
  64x64 products. Propagation off matched the width transition; zero-
  extending negative trig samples was rejected (batch 600).
- main 0x02000000-0x02010000 is NitroSDK; write the known SDK shape
  (batch 409): MTX_Concat33/43 with reused `register x,y,z / xx,yy,zz`;
  OS_CreateThread's chained `head = tail = 0`; CP divider static inline
  helpers.
- Hardware: `*(vu32 *)0xADDR`; `stm` over hardware registers needs plain
  non-volatile u32 stores; DISPCNT/BGxCNT: a local
  `volatile DC *d = (volatile DC *)0x04000000;` per engine block.
- GX: `s16 h = hv >> 8; s16 l = lv >> 8; return (u16)l | ((u16)h << 16);`
  (batch 360); triples via `static inline tr(x,y,z)` (batch 416);
  TEXIMAGE `(addr>>3)|(fmt<<26)|(s<<20)|(t<<23)|K` (batch 434).
- Hand asm, label it at once: inline `clz`, mrs/msr, `stm ^`, CP15
  mcr/mrc, `cmp; blt A; b B; A: op; B: blt` chains, `swp`, MI_Cpu
  fill/copy, LZ/RL/Huff decoders, CP_SaveContext/RestoreContext.

## Still open

- ROM gives the earlier-defined local or param the lower callee-saved
  register, mwcc the reverse, or params sit below locals (batch 422's
  recipes solved three, xray two more in batch 954; run xray first):
  func_020f2ec0, func_ov012_0213633c, func_02036f48.
- Loop-init `mov rI,#0` before an lsl/orr where the recipes above fail:
  func_02056fb4 (batch 401's truncation split and batch 458's inline
  hoisted local solved others).
- A stack-param spill placed before/after other prologue copies (batches
  457, 948: narrow params and locals, search.py type mode; per-draft
  causes in research/mwccarm-spills.md): func_020c5758, func_020ea9b0,
  func_020743ac, func_0203dde0, func_020455fc, func_020a652c.
- Swapped spill slots for two locals: func_020c4f6c (batch 420).
- Large spill-heavy functions whose slots and callee-saved assignment
  differ throughout: func_020a6fd4, func_0207f324, func_02072ffc.

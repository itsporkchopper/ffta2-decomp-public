# Matching guide

## Loop

Commands: AGENTS.md's "Matching one function" and the tools'
docstrings. A `!` marks differing instructions in `check`'s diff.

Rules (with AGENTS.md's): plain C (C89-ish, mwcc extensions), `#include
"types.h"`; define no data: tables and strings stay where they are
(`extern const char data_0211abcd[];`).

## Compiler

Metrowerks CodeWarrior for NITRO 2.0sp1p5 (`mwccarm`), flags in
`tools/configure.py`: `-O4,p -enum int -char signed -str noreuse -proc arm946e
-fp soft -inline noauto -interworking`. Game code (main from 0x0201d9d0,
overlays) was built with loop rotation off, the SDK with it on
(research/game-build-flags.md). Levels 2 and 3 break 188 and 46 of 1717
game drafts: per function only, before any `opt_*` (they reset them).
`opt_*` pragmas are the normal tool. Overrides (AGENTS.md): func_0206e8f8
sp1p6, func_01ff8300 sp1p5 or older, SDK func_0201149c sp1p2; on a
stuck function try `MWCC=2.0/sp1p6` (SDK: also `2.0/sp1p2`).

## mwccarm idioms seen in this ROM

- `ldr ip, =func; bx ip` at the end = tail call (`return func(...)` or a call
  as the last statement of a void function).
- `ldr r1, [r4, r5, lsl #3]` = indexing an array of 8-byte structs: declare a
  struct of the right size instead of doing pointer arithmetic.
- `lsl #16; lsr #16` = u16 truncation (`asr`: s16), `and #0xff` = u8;
  other `lsl #N; lsr #M` pairs are bitfields.
- `smull` by a magic number is `/ N`; FX_Mul `(s64)a * b >> 12` is
  `smull` + `lsr #0xc`/`orr ... lsl #0x14`.
- `push {r3, lr}` with r3 unused = 8-byte stack alignment, normal.

## Recipes by symptom

Pragmas go before the function, never mid-body.
"propagation off" means `#pragma opt_propagation off`; likewise
lifetimes, common_subs, loop_invariants (LI), strength_reduction (SR).
Read from the compiler (mwccarm-rnd): propagation off stops copy,
constant, expression and range propagation, not folding; loop_invariants
off alone keeps the address preprocessing that strength reduction also
runs, so turn both off to stop it. Quoted section names are in
research/mwccarm-optimization-level.md.

### Any near miss: first steps

- Ghidra pseudocode first for a structurally wrong draft (AGENTS.md);
  its signatures can omit live arguments.
- Look for a matched sibling with the same callees and copy its source
  (func_ov000_01ffedb4 as a copy of func_ov000_01fff070, func_02102c24 of
  func_02102a88).
- `match.py args FUNC`: check each callee's real arg count (`<<` rows)
  before permuting. Confirm flags against the callee (func_02009650 sets
  r3 before every read: no 4th arg). Tails are followed through a
  literal-loaded register (three edges); check others by hand:
  func_0205d828 only changes r0 before `bx` to func_02041624, which reads
  r1, so it forwards a 2nd arg. Predicated paths can hide a read
  (func_020a42d0's r3).
- `tools/search.py FUNC`: run it on the draft and after every spelling
  change; a worse-scoring spelling can match after a search. Within a
  few diffs a sweep alone rarely helps; read the asm. `--modes roles`
  anneals locals' roles safely: func_020be910 matched; role splits then
  declaration order matched func_ov011_0213dec0.
- Remove leftover `volatile`s one at a time (fixed four); removing an
  unused extern or local can flip a cmov or register. Search narrow types
  per local, param and return, signedness exhaustively.
- A narrowed or sign-flipped type must preserve behaviour, even in a kept
  non-matching draft; a lower score is not evidence, the ROM, callees and
  callers are. Reject a byte index when the ROM later uses its full value,
  even if a shift count is masked (func_02039838). `(u16)x << 16` or more
  promotes to signed int and can overflow: write `(u32)x << 16`. Keep
  `f * (u32)n` where the ROM wraps a full-word product (func_0210ea44). A
  callee's matched narrow params do not prove a caller narrows
  (func_02036aac compares the full incoming registers). A local assigned
  only a byte field can be u8: func_02051d68's t2, with the independent
  `m = t + v4 / 2` moved before the h+4 load.
- Same bytes at -O4 and under every `opt_*` set, stop swapping:
  `x op= v` vs `x = x op v` on memory or a register local with a
  variable operand, `++x`/`x++`/`x += 1`; exceptions: "Op-assign or
  explicit form".
- Report to the integrator, do not work around: "X is not a symbol" (name
  plus original `bl` target); a trailing `add sp; pop` or lone `bx lr`
  listed as its own symbol (`tools/find_fragments.py --merge`); a
  byte-identical draft with "original relocates to X, we don't".

### Wrong register at a call: hidden and pass-through args

- Follow nested `bl` calls as well as tail calls before calling an
  incoming register dead: func_020e89b4 consumes r0, so func_020e8ab8
  forwards `func_020d0c50(0x16)` into it, once, in ROM call order;
  func_020835a4 forwards func_020866b4's r3 count to func_02083470's copy
  length. Check reaching values and downstream reads, not prototypes.
- A callback context can need a typed pointer field: storing through
  `task->arg`, not an integer-indexed word (func_ov005_02137bdc).
- A value in r0-r3 at a `bl` that the draft does not set is an argument
  (func_02084844(id), func_01ff92cc(buf)). Sources seen:
  - the param or an earlier arg still in r0/r1: a `void f(void)` whose
    first pool load lands in r1/r2 is `void f(s32 a) { g(a); ... }`;
    r0 untouched since entry: `func_ov011_0213f0b8(self)`.
  - a just-loaded value (`ldr r1,[r0,#36]; cmp r1; bl`), the previous
    call's r0 (func_0201fea0(h)), or the tested value:
    `p = a->f; if (!p) return; g(p, ...)`; `if ((c = s[i]) != 0)` with
    `u8 c` (func_0204a954). Pass tested fields to the verified callee:
    func_0207db8c (h14e, h0a), func_0210221c (o->f1c as func_020a22e8's
    offset), func_ov003_0213c898 (depth as func_02011e04's count r2),
    func_0205def4 (all four live values).
  - a constant shared with a preceding `str` or `mov r0,#K`: `f(p, 1)`;
    a pointer shared with a preceding global store:
    `func_0200a640(data_0211ede0)` (func_02009e18); a hidden 0:
    `f(b, 0)` (func_020fa2ac; func_ov013_0213320c's third arg); a dead
    `mov r3,rX`: a hidden 4th arg; a pool register live at the `bl`: a
    pointer arg; a bitfield word in r0: the struct by value.
- r1/r2 left untouched: pass an uninitialised local
  (`u32 u; f(0, u, p, d);`) or call an unprototyped `extern void f();`.
  Different arg counts at different sites: `extern s32 f();`.
- Message handlers: r2 used while r1 looks dead means msg is live;
  declare callees and fn-pointer fields `(self, msg)`. Dispatcher thunks:
  `return f(self->p + A, self, (u8 *)self + B, msg)`.
- An unmodified r1 returned on the default path: an unused 2nd param.
  Unused 5th/6th stack args show as offsets 4 higher than expected: add
  dummy params. A hidden arg can fix scheduling far from the call.

### Callee result left in r0; return values

- An `and #255` before storing a shifted channel byte can come from a
  separate full-width argument to a later call: func_02087d20 keeps s32
  r/g/b temporaries, copies them to the address-taken u8 outputs and
  passes the full temporaries to func_020859f0
  (research/mwccarm-instruction-selection.md).
- `return func(...)`; a result still in r0 across trailing stores:
  `s32 r = f(v); store; return r;`.
- A stale r0 on an early out (`popeq`, no `mov r0`): the function returns
  the pointer (`return o`), from a search loop not the index.
- Struct returns: two s32 is `s64`; 16 bytes (`V4 f(O *, s32)`) and 64
  bytes (`M44 f(...)`) use a hidden r0 return pointer.

### Register swap between locals or params (lifetimes on)

- Start with `python3 tools/xray.py FUNC [SRC]`: the compiler's own
  allocation, our and the ROM's register per vreg, why, and what-ifs
  (`xray.py whatif` for several at once). Its scores held for edits
  that only renumber (17 of 19 priced on the draft converted; leads
  from small fixtures alone 2 of 10), not for added code or pragmas. Model
  (docs/research/mwcc-regalloc.md): simplify sweeps vregs in ascending
  number; within a sweep the higher number is colored earlier and gets
  the lower callee-saved register; degree >= K (14) waits for a later
  sweep, i.e. is colored earlier. Numbering, low to high: params, `@N`
  webs (a local's later ranges), cross-block locals (first declared
  highest), codegen temps (incl. locals used within one block) in code
  order ("Vreg numbering and xray's what-ifs").
- A local xray shows as an `@N` temp coloured after every local: a
  conversion at a use makes it a compiler temp; without the conversion it
  is a real local whose declaration order counts. A u8 passed to a u32
  param: declare the callee param with the local's type (u8,
  func_020c4e50; s32, func_02108e84); a u32 compared with an s32, a signed
  compare of a u32: cnt s32, `tmp[(u32)i]` (func_020b7504, func_020fecf0).
  But func_020c7d1c's call result matched as u32 cast `(s32)` at its
  compare, func_020eae64's count as its own u32 declared after the index.
  Also @ temps: a local reused as a later counter (give that loop a
  new one, func_02077520); j in `list[j++] = v` (write `list[j] = v;
  j++;`, func_020f3be4); a counter in a low @N temp: `#pragma
  optimization_level 2`/3 first (second IR pass; func_020d1020), the type
  the body passes it as, `(unsigned long)n` in the compare, or a dead
  param as the counter; ROM merges it: cast the compare to that type.
- A constant or address the ROM keeps in a later callee-saved register
  than a loop counter: the code generator's temp is numbered above
  every local. Hold it in a local under propagation off (u8 for a
  byte store, else an extra `and`), and count the loop with a variable
  whose first live range is that loop (func_020fe260). Propagation on,
  an address: a pointer declared after the counter, set before the
  loop (`T *p = &g;`, func_ov003_0213be28 46 -> 36); an I/O address
  also re-set at the loop bottom, no code (func_020525e8 matched).
  Statement placement also renumbers it: following xray's hints,
  func_ov000_01ffaf78's `V12 *p = &z1; p->a = p->b = p->c = 0;` went
  after the a1 copy and before the b1 copy (propagation off, literal
  0s).
- A param the ROM colors first (lowest callee-saved register): its degree
  must reach K (14). Separate locals instead of reusing params, without
  `opt_lifetimes off`, then order the locals' declarations
  (func_020faea8).
- Eight values live across calls (r4-fp all used) stall simplify: the
  cheapest (tie: highest vreg) gets fp, the rest r4-sl by descending
  vreg. Permute declarations (first declared highest, a nested block
  lower), the ROM's fp value above the pick at a tie; `xray.py whatif
  --order` predicts (func_02065780 99 -> 75; "Colouring order and the
  8-clique rule").
- An instruction short where the ROM keeps a value in a callee-saved
  register (e.g. `ldrb r5,[r6,#1]` ... `mov r0,r5` around a call): the
  original reused an existing local instead of declaring a fresh one.
  Reuse the earlier local of the same type whose last use comes before
  (`nm = r6->b1;` instead of `u32 s; s = r6->b1;`); search.py's mutate
  mode tries these merges (func_020e40bc, func_020a88d8).
  Also: an outer double for a block-local one (func_0201524c); lifetimes
  off: a call result in a dead local (func_ov004_0213b554), a field in a
  multiply-assigned s32 (func_02050fd8, xray merge what-if).
- Raw byte offsets and integer list handles as a verified node layout
  and typed list-head pointers (func_020ee5f0, layout from
  func_020415ec/func_02041624, two-arg func_020a18a4).
- A flat initializer's cursor in ip, not callee-saved: nested block types
  and separate typed pointers (func_ov004_021339e0 from sibling
  func_ov006_02133be8).
- Default colouring (no loops): the first-defined local gets the highest
  of r4-r10, params highest of all; compiler temps are coloured first.
- Assignment order, not declaration order, often decides: move a local's
  assignment point; `a = b = 0` vs `b = a = 0` swaps registers. A variable
  assigned twice splits into two webs: use a call result directly
  (`a->p = f(x, 0x10)->w14`).
- A result and a load it reads in swapped registers: a result numbers
  before its operands, so read the operand into a local first,
  propagation off (func_ov004_0213a670's `s32 n = s->f10;`, 20 -> 17).
- Reuse before permuting: the param as loop variable
  (`if (a == 0 || (a = a->f) == 0)`) or later temp (`id = f();`). The
  reverse also occurs: a fresh loop counter, a param copy declared last
  (`th = thr`).
- When the ROM colours a local like a param, add an unused param and use
  it as that local (func_0202d890, func_02064f50, func_ov008_02134fe0).
  First verify every use is assigned first on every path and the
  prologue overwrites the incoming register unread (func_ov005_02137bdc);
  a live undefined incoming value is not an equivalent rewrite.
- Spellings that recoloured: `g = (u8 *)za;` merges za into g;
  `nxt = cur; if (...) nxt = ...;`;
  `t->f14 = c ? (void *)fnA : (void *)fnB;`; `void *p = &glob;
  ((G *)p)->f`; `u32 a = f(..) & 0xff;` at the declaration;
  `s32 m = (u8)(x - 1)`.
- Rotated loop temps: in a multiply loop, load the second input after
  the first product, no store between (func_02036640); order already right:
  stage each read in its own u32 local, all reads before the stores,
  propagation off, then vary the read order (func_02036590,
  func_02036690).

### Register swap under opt_lifetimes off

- Lifetimes off rarely acts without a reused variable (8 of 10 such
  drafts match without it); splitting by hand equals no pragma (3/3).
  It joins a variable's ranges: copies at calls (a param's entry
  `mov r6,r3`), frames, spills ("What lifetimes off adds").
- Split a pointer reused by sequential scan phases or loops into one local
  per phase, keeping each reload at its original loop-condition label
  (func_ov007_021380c8, func_ov007_02138278, func_ov000_01ffada4; a
  block-local `Rect *rr` per loop instead of a shared r, func_020544b4).
- The reverse: loops sharing ROM registers share locals (one counter,
  batch 419). Reuse all the first loop's locals in the second (fl1, cn1,
  pd1, func_ov008_02133234); one counter for both loops plus LI off
  (func_020fecf0); one s32 counter for every outer loop of both switch
  cases (func_02087060); one u8 i for all counters (func_020d29d4).
- A ROM register holding several values is one source variable: merge
  with casts. func_020e40bc: one s32 local per ROM register,
  declared after r6,q (a u32 with `(s32)` at the use split into a temp,
  96 -> 0); func_ov003_0213aa0c: gate/p as one `B *` (cast to `A *`), t as
  the flag and both loop counters. Which variable a loop reuses matters
  more than declaration order.
- Block locals: one live across a call acts as a function-level local
  (func_020264fc); switch cases with identical ROM
  registers share one set of function-level locals (func_0203761c); a
  loop cursor reuses a
  function-level local spanning the cases (func_020d3f10). A block local
  and a function-level local swapped: move the block local into the
  other's declaration slot and declare the other last
  (func_ov003_02138fec). A counter kept callee-saved where the ROM uses a
  scratch register: assign it after the call (func_ov003_02138ecc). A
  constant in ip instead of a local's register: assign the local in both
  if/else arms so its def is cross-block (func_020af900).
- A reused signed local or temp as
  `enum { I_MIN = -2147483647, I_MAX = 2147483647 } i;`
  (func_ov007_02136304) or with `MIN = (-2147483647 - 1)` plus natural
  x/y store order (func_01ff98bc; func_01ffa5b4 reusing enum a2n).
  search.py's wide mode tries both enums and `signed long` per s32
  local, `unsigned long` per u32.
- Lifetimes off: first-declared locals get the lowest
  callee-saved registers, register params after the locals (last param
  lowest). Hoist block-scoped temps to function level, then permute.
- Big functions: lifetimes + propagation off, locals declared in the
  ROM's r4..r11 order (func_02108e84). Params in low registers
  with locals in r4-r11: copy params into locals declared in ROM order
  (exact 0x600-byte match); a param in r4 ahead of locals: `s32 a = a0;`
  declared first, common_subs off too. State-machine switches: try
  lifetimes off (+ propagation off) on the whole file first.
- A block temp (`{ s32 xx = base + i; ... }`) gets a scratch register.
- `*p++`/`list[i++] = x` in an expression push p highest, i lowest;
  `*p; p++;`/`list[i] = x; i++;` restore declaration order.

### Hoisted base or offset in the wrong register or place

- Write bases and offsets inline at each use, not as a named local:
  `a->f5fa4` not `p = a + 0x5000`; `self + 0x11008` not
  `k = self + 0x11000`; `base + 0x4c0 + 0xc000`; then re-sweep
  pragmas. No pointer locals at all: `*(s32 *)(e + 4 + i * 0x30)`
  (func_ov003_02139924), `g->arr[i].x` (func_ov003_0213d348),
  `data.p + i*0x18 + off` (func_ov004_0213a4c8); the element address per
  if-arm (func_0210c2d0); an index inline at each use (func_0210fa20);
  the global itself, not a pointer local (func_02108e84);
  `(pts + idx - start)->x` (func_ov003_02138fec).
- To keep a base+const mwcc folds, assign it again at the call
  (`f(q = &o->q, ..)`); an offset stays a separate add only when held in
  a variable under propagation off.
- `add rX,base,#2; ldrb [rX,idx]`: propagation off plus
  `u8 *q = (u8 *)s + 2; q[i]`.
- `add rX,base,#0x11000; ldr [rX,#8]` needs struct padding to 0x11000, not
  a cast; `add r6,r5,#0x198; str [r6,#0x410]` is a nested struct
  (`&s->sub`); a missing pad gives `base+0x500` forms.
- `add rX,rB,#lo` before a loop, `ldrb`/`strb [rX,#0x100]` around an
  `add` step: `o->f++`/`+=` on the direct field at `optimization_level
  3` (func_02025338); other ops and widths: "A field offset split by
  one address-mode iteration".
- common_subs off recomputes `a+m` after calls; LI off stops
  hoisting `e + x*4`. A named
  `u8 *b = (u8 *)&x;` just before a loop hoists above the guard.

### Loop-init and preheader order

- Even with LI off the backend hoists invariant adds and constants to
  the end of the preheader, in first-use order. Write each base in the
  loop body as a pointer expression just before its use:
  `e = (E *)(self + K) + i` (func_020c84f4); dd at the top, e2 before its
  read, a literal 6 (func_ov007_0213f250); row/f bases, to follow
  `j = 0` (func_ov003_0213b054); the outer row pointer in the inner body
  (func_020c9f64); `E *b2 = o->e;` for a fresh add, not a copy
  (func_020e40bc); `s3 = self + 0x3c4;` for the other spill slot
  (func_020bdd30). Such temps are numbered after the locals
  (func_020c7448).
- A shift, address or constant the ROM keeps in an outermost loop
  that holds loops, hoisted by ours: backend LICM (not LI) skips such
  a loop at 33+ counted pcodes (not copies, constants or addresses).
  A top-tested latch `b` is one; bottom-tested, add a redundant
  byte-load extension, `v = p->b & 0xff;` with u8 v (removed later;
  `(u8)p->b` does nothing): func_020f2d3c matched.
- The global base inline, `q = &((Slot *)*(u8 **)&data_0213050c)[k]`
  (func_020abb60).
- `mov rI,#0`, a hoisted `mov rX,#stride` or a base add in the wrong order:
  - LI off with the global inline in the loop (`&data_0213050c->b[i]`,
    `i < data_X.f76c`), plus SR off
    (func_ov006_02132fc0); a hoisted copy `m = n` dropped, `i < n` tested
    directly, LI off (func_020f12a4).
  - re-assign the loop base after the label (`body: d10 = d + 10;`) so it
    is hoisted after the counter copy.
  - assign a hoisted base or constant after `i = 0;` (or in the body under
    propagation off).
  - split a truncation around the counter init:
    `t = a3; t <<= 16; t >>= 16; i = 0; z = i;`;
    `x = a; y = b; i = 0; x &= 0xff; y &= 0xff;`.
  - move `i = 1;` past a predicated `if (n == 0) n = 0x10;`; an early
    `p = 1;` above `if (n == 0) return;`; a flag the loop never writes set
    after the loop label (func_ov008_02134fe0).
  - lifetimes off: stack locals in one struct, bases copied to pointers
    declared before the scalars (func_02056fb4).
- `if (flag) ...; i = 0; goto cond;` keeps mwcc from branching over the
  loop setup. `u8 n; ... n++` stops folding the initial 0.

### Loop shape

- `b cond` entry, bottom test (game code): `for`/`while` under `#pragma
  opt_rotateloops off`, or the same-bytes `goto cond; body: ...; cond: if
  (...) goto body;`. Test copied before the loop (none for a constant
  count): rotation on (SDK, list module 0x020415a0-0x020416c4, ov013 from
  0x02135db0). An SDK `b cond` loop no pragma changes: its buffer `extern`
  with `__attribute__((aligned(32)))` (IR optimizer skipped;
  func_02009e18, func_020102e4). Top-tested (rotation off won't): `w: if
  (cond) { body; goto w; }` (func_0210337c). Mid-loop exit: `for (;;) { if
  (x) break; }`.
- `subs; bne` count loop: `u32 count; do { ... } while (--count);`
  (func_ov005_02137160).
- Two ROM loops identical but for one register, entered `cmp rF,#0;
  beq L2; b L1`, invariant work in both, no call: one goto loop
  storing `flag != 0 ? z : one` (unswitched after backend LICM;
  func_020de878 27 -> 19).
- Tail `blt body; b exit`: a dead `p = 0;` before `goto exit`; with a
  second exit, rotation off and `if (!(k < 8)) goto exit; goto body;`
  or a for/while, not `if (k < 8) goto body;` (func_ov003_0213ca88,
  func_0205691c). A dummy `else { r = r; }` flips `beq top; b out`
  into `bne out; b top`.
- Dead loops the ROM keeps: a volatile bound (`((volatile O *)o)->h14`)
  plus the goto form; a dead `if (i < n) return;` after it.
- A loop step nothing reads (`add rC,rC,#1`): the same variable also
  holds a value another loop reads; else level 3 or
  `opt_optimizecontrolflow off`.
- Bound reloaded at each test, no store or call in the loop: the count
  field declared `volatile` in its struct (`volatile u16 cnt;`;
  func_020334f0, func_020fee04 matched so without LI off; fixtures: not
  if read again just after the loop), or `((volatile Tab *)t)->n`. A
  loop-invariant null test split into two loops: one loop with
  `if (l != 0) e = l->arr[i];`.

### Mul- or lsl-indexed table loops

- Recompute an inner array field directly, not via an element pointer:
  `arr[i].f10[j]`, not `ep->f10[j]` (func_02072af0, SR, prop, LI off).
- A 2D cell array may need a flat element struct and direct field
  indexing: `Cell { s16 x; u16 b0 : 1; }`, `o.v[j][i]`, SR and LI off
  (func_0208e49c).
- To keep the byte offset saved and the element pointer in a scratch
  register, spell a four-byte copy as `u32 off = (u32)i * 4; E *to =
  (E *)((u8 *)p + off); *to = to[1];` (or `to[-1]`): func_020f1f18 with
  lifetimes, LI and SR off.
- Keep `mul` indexing: SR off, or the counter cast to the other sign at
  every product or index, `(long)` for u32, `(unsigned long)` for s32/s16
  (11/11; func_020597e8). `[rB,rI,lsl #k]`/`lsl`+`ldrh` is `base[i]`
  (2^k-byte elements): not reduced itself, but SR off still acts on `p =
  &A[i]` used twice, `*(T *)(b + i*K + c)` and indexed bitfields.
- Base/mul register swap (func_020237fc): repeated `tab[i].x` instead of
  a pointer; the base inline, `*(u16 *)((u8 *)q + 0x66 + i * 0x38)`, with
  propagation off; test `data.t[i].a` then `e = &data.t[i]`, lifetimes +
  propagation off.
- A repeated `i*stride` mul CSEd: `ents[(u32)i].f`. Raw
  offsets as a typed array (`E e[6]; e[i].busy`) under lifetimes + LI +
  SR off. A store after a call recomputing `i*stride`: compute
  `void **pp = (void **)(base + i * K)` before the call, `*pp = 0` after,
  propagation off (func_020d29d4).
- The index mul emitted after the RHS load: compute it first in the body,
  `kk = i * 6;`, then `*(s16 *)((u8 *)&pb[0].F + kk) = ...` (func_02034164).
- `i` in a lower register than the mul result (func_02031c98): a zero
  local stored in the body and re-set to 0 in the loop test before each
  iteration, `if (i < 2) { z1 = 0; goto body; }` (func_02032bb8).

### Instruction order (scheduling)

- `python3 tools/xray.py sched FUNC`: the compiler's own scheduling
  decisions against the ROM's order. It runs before register allocation
  (again after it for blocks changed since): per cycle it takes a due
  deadline, then more successors made ready, then greater height, then
  current program order. Before allocation only, rank breaks height
  ties, and a pick with 14+ values live takes program order unless a
  later ready one frees strictly more (last uses minus new values);
  fewer values live into the block leave that mode, a call does not
  split it. "Not ready yet" names the dependency (often a store that
  must follow a load in source order).
- A block is scheduled again after allocation only if a later pass added
  or deleted an instruction in it (spill code, a copy whose sides share a
  register: mwcc-regalloc.md lists the spellings that leave one, such as
  `f(8, o->b = 6, 1)`); `brief`'s resched line names the pass per block.
- Codegen walks each statement left first (a store's value before its
  address, arguments left to right); at -O4 a single-use local is built
  at its use, wherever it is defined. Right operand built first, left
  listed first: if the late one is a shifter operand, swap the
  commutative operands; else the first value had a second use, an
  earlier block, a store or call before its use, or propagation is off
  (fixtures).
- Shifter operands: the first shift in instruction order whose every
  use takes one (data op, word ldr/str index) folds into all; any other
  use (stored, passed, returned, ldrb/ldrh, shifted) keeps its `lsl`.
  u16 packs: hi first, `(u32)(u16)y << 16 | (u16)x`, gives `orr
  rD,rLo,rHi,lsl #16` (func_020508f0); lo first, `lsr #16`
  (func_020d52e0; "Shifter operands and u16-pair packs").
- Code generation starts a new block at a statement once one holds
  over 100 pcodes (`xray.py counts FUNC`: each statement's count, how many
  to add or remove). Cut wrong: add trace-free pcodes
  before it (an `s32` temp for a read, a non-void prototype: +1 per
  call, func_ov004_02136d70), drop a copy (func_020f9f84) or add raw
  pcode (`x0 = v3[0] = expr` chains, func_02034164); no loop, nested
  casts: `optimization_level 3` (func_0204f6c0); "Moving a cut with
  trace-free pcodes". The ROM's cut inside one statement: under
  propagation off split it into named terms (`a = X + Y` as `y = Y;
  x = X; a = x + y;`): func_02043c68 matched.

### Store order and duplicated stores

- Never duplicate MMIO writes for a lower score; review every search
  result.
- A dead duplicate of the store that first creates a constant's register
  (`s.f0 = 1;` / `t.h = 1;` twice, or a repeated `s.w4 = 0;`), then the
  stores reordered; order alone can score worse until the duplicate is
  added.
- Chains set store and mov order: `o->a = o->b = x`;
  `a = b = c = d = e = f = 0`; `*oa = *ob = 0` for two stack outputs
  (func_020c84f4); split a chain when the ROM reloads one value from the
  stack. `V s = {0, 0, 0, 0};` beat explicit zero stores.
- Store then reload: `n->x = f(); r = n->x;`; `t = buf[i] = f()`; read a
  just-stored field back (`ec->h2 = c.h[0]; ... x * (100 - ec->h2)`,
  `s->p7c = ...; ec = s->p7c;`, func_020d3f10). Move a store above the
  call producing the next value.
- Duplicate a shared store into both arms of a diamond, or store in each
  switch arm instead of at the join.
- Volatile: `((volatile T4 *)&t)->b[k]` on two byte stores;
  `((volatile El *)e)->f29 = 0` stops adjacent bitfield-store merging.
- Search: `search.py --allow-store-reorder` (read the result).

### Load/store order across globals (aliasing)

- A constant load or store at byte b, width w of a global array or struct
  may alias when its declared size < 2b + w (the alias builder doubles
  the offset; also an address-taken stack struct, not direct stack
  accesses, masked indices or `T x[]`). search.py tries sizes on both
  sides of each threshold. Declare the real size (from the spacing to the
  next symbol): `s16 P[54]`, not `P[]` (func_020eae64); a struct global
  at its real 0x60, field stores last in source (func_ov013_021359d4).
- An absolute address through an abs symbol cannot alias a global:
  `extern P abs_027ffff0` (func_02006834's lock word); POSTFLG via
  `pf = &abs_04000300` after the flag store (func_02010c58).
- Volatile accesses in ROM order, often two together (either alone
  failed in func_0210b2c0: a row pointer via `volatile A *`, the first
  table load via `const volatile u16 *`): func_0210e4cc, func_02084284,
  func_0208817c, func_02084408 (zero stores around a global's store).
- `r5 = field; r5 &= 255;` for `r5 = field & 255` kept the ROM's base
  reloads across six u8 blocks (func_0206776c).
- A neighbour array written as an offset of the previous symbol,
  `((u16 *)(data_02132bd8 + 10))[i]` instead of data_02132c00, kept the
  ROM's str-before-lsl order; parallel stride-3 byte arrays as
  `(data_02128050 + 1)[i * 3]` (func_020261f4).
- `extern const T tab[]` lets loads hoist above a preceding store
  (func_020459b0); `extern T sym[]` indexed (`g[2]`) instead of a scalar
  or padded struct fixed pool order and loads above stores to another
  global. Also for an anonymous struct: `data_02128014[]` with `[0]`
  accesses (func_02025cbc, func_020f7274).
- A struct-typed extern (`extern G data_X;` with `.h0`, not `extern s16`
  plus a cast) makes fields disjoint; `y = data_X;` with
  `extern S4 data_X;` gives the paired ldrb/strb copy.
- Neighbour symbols that are fields: data_0212f098 = data_0212f054+0x44,
  `((u32 *)((u8 *)&data_0212f054 + 0x44))[i]`;
  `((E *)&data_0212f0dc[0].b)[i].a`; data_0212ef62/63/64 as one
  `{u8 a; u8 b; u16 c;}` array.
- Sort comparators loading `*a` by ldrh, `*b` by ldrb (func_020c0450
  family): `E *pa = &data_02131168->e[*a]; E *pb = &data_02131168->e[*b];`
  comparing `pa->X` with `pb->X`, file-level propagation off.
- Volatile reads: `volatile G *` stops reuse of a cached global pointer;
  `((void *volatile *)p)[0]` for `ldr r2,[r0]; cmp; ldrne r0,[r0]`;
  `((volatile T *)o)->flags` in a static inline BOOL helper.
- A callee result in a temp (`q = f(G); g(q, G + 0xac)`) stops caching the
  global in a callee-saved register. After a call: read the field into a
  local, store the call result, then the local, propagation off.

### Literal pool entries

- Pool order follows the scheduled surviving literal uses, not
  declaration order (research/mwccarm-literal-pools.md):
  `s = &data_A; pp = &data_B; a = s->f; *pp = q;` with propagation and
  common_subs off.
- Bare constant from the pool with no relocation:
  `extern char abs_0000000b[];` (the exact word), pass
  `(s32)abs_0000000b` (src/main/func_0208aac4.c); `ldr r0,=0` is
  `(void *)abs_00000000`. A non-immediate may just be a literal
  (`u16 k; for (k = 0x195; k <= 0x1a6; k++)`).
- Pool sharing keys on Object plus addend, not the linked word: a second
  entry for one address needs another Object, e.g. a neighbour plus
  offset (`data_0211d2b4 - 8`, func_020ab68c; `*(u32 *)(data_0211e0f4 + 4
  + k * 4)` with an `extern u8` neighbour, func_020e40bc).
- Stop `sym+0x44` getting its own pool entry:
  `G *g = (G *)(u32)&data_X;` then `g->field`;
  `extern struct { u32 pad[8]; u32 n; } sym;`.

### Constants

- `add rB, r0, #0xaa0` once, then `add rX, rB, #0x1000` at every use:
  the source used one pointer with the combined offset
  (`q = f() + 0x1aa0;`), which is not an ARM immediate, so mwcc splits
  it (search.py mutate tries the fold, func_02098fec).
- Constants mwcc hoists itself (0, 0x1c; non-immediates such as 0x195
  built from one pool word) match only as plain literals without
  propagation off; then permute statements.
- A constant the ROM keeps in a register needs a local under propagation
  off: `u32 one = 1;`, `u32 base = K;`,
  `{ s32 a3 = 3; f(p, 0xd, a3, 0xc, 1); }`.
- `mov rX,#K` against a copy of an earlier holder of K: a join (`if`,
  `?:`, `&&`, loop head, label) or a call between the statements gives
  a new `mov`, none a copy (if-arms inherit): func_02051794's `i = 0;
  z = i;` after both diamonds, 9 -> 7. Ignore the ROM `mov`'s place in
  predicated code.
- A zero stored after a call as `mov rX,fp` where ours stores fp: set
  the holder before the call (a fresh zero); if that colours early,
  move a neighbour's load below its last use, degree under 14
  (func_ov003_0213e018 matched: `mode = 0;` above the call, `i =
  e->start;` below the flag tests).
- Zero copies: `void *z` with `(u32)z`; `u32 z; z = 0;` before the first
  store under propagation off. With file-level propagation off, pass a
  literal 0 at a call that grew.
- Folding: propagation off stops `v = 0; ...; b->f = v` and `w - idx`
  folding; u32 locals stop `x += 0x80; x - 0x200` becoming one sub.
  Split constants: `*p = -v; *p += 0xff; *p += 0x7f00;`;
  `w = id; w += 0x55; w += 0xfe00`.

### Conditional moves and bool selects

- A `moveq rX,#0` that must keep the variable's register: under
  propagation off, `v = (u8 *)(v && 0);` in the predicated then-arm.
- A clamp of a call result stored to a field: `o->f = f(); o->f >>= 12;
  if (o->f > K)`, not a local.
- eq-first `moveq #0; movne #1`: the 0/1 join needs a third predecessor
  (else it becomes a ne-first select): `if (A) fl = 0; else if (g() == K)
  fl = 0; else fl = 1; return fl;` (func_0205ba88, func_02061d18; no
  pragma), or a loop break, outer if, switch default. Lone diamond,
  under `opt_propagation off`: `fl = g() == K ? 0 : (fl = 0, 1);`
  (func_ov011_0213c79c's case 8; bitfield via a u8 local).
- ne-first `movne #0; moveq #1`:
  `switch (x) { default: v = 0; break; case 0: v = 1; }`; for a flag arg
  keep the other call result in its own local.
- Bool returns: ne-first
  `switch (f()) { default: return 0; case 0: return 1; }`; eq-first
  `static inline BOOL z(a) { return f(a, 6) == 0; }` or, with two
  edges into the test (after an if/else, func_02061488),
  `if (f() == 0) return 0; return 1;` (else ne-first).
- Inlined bool helpers followed by `cmp #0`: `tst; movne 1; moveq 0`:
  `static inline chk(id) { return (f(id, 8) & M) != 0; }` (a local flag
  does not work); `cmp; moveq #1; movne #0`:
  `static inline s32 f(P *p) { return ((volatile P *)p)->b1 == 2; }`;
  `movge #1; movlt #0`: `static inline BOOL f(void) { return call() >= 0; }`.
  Small helpers expand without `always_inline`; that pragma or a macro
  helped batch 444. See research/mwccarm-static-inline.md.
- Bool stores: `switch (v) { default: o->f = 1; break; case 0: o->f = 0; }`;
  `if (c == 0) f = 0; else f = 1;` gives `biceq; bicne; orrne`.
  Flag args `(b >> k & 1) ? 1 : 0` instead of `!= 0`.
- abs sign flag (ROM `movmi #0` before `movpl #1`, func_0201f134):
  `m = n; f = n < 0 ? 0 : (m = n, 1); if (m < 0) m = -m;`, pass m and f
  (func_0201fe48, func_0201f6a8). Write every later use of n as m, with a
  separate `m = n` local; for a ROM re-test `cmp rN,#0; movge; rsblt`
  write `m >= 0 ? m : -m` (one call site only: its own inline,
  func_ov003_02138fec). A store between movmi/movpl:
  `e->fc = f(); m = e->fc;` plus propagation off. Check the real 4th arg
  first.

### Branch layout, early returns, predication

- A redundant test can retain ROM compares: keep an inner
  `else if (type == 12)` under a `type == 8 || type == 12` guard
  (func_ov013_021362c4, with `t` before `r5`, `r11` before `src/r8/r9`);
  `if (a->mode == 2) { if (a == 0) goto n; goto n; }` (func_02086e90);
  `if (p == 0 || (p != 0 && n->f != p->f))` for `ldrne; cmpne`
  (func_0207af50); `if (x && (x == 0 || !b))` for a duplicate beq
  (func_0207f324).
- Early returns: `if (c) { body } else { return X; } return 0;`;
  `if (c) { ...; return 0; } return 1;`; `if (a || b) return;` avoids
  predicated returns; a duplicate epilogue: route through `goto end`.
- Stop predication of a short else: invert the test, reorder the else-if
  chain or swap the arms; `switch (x & 3) { case 1: ... }` stops a
  predicated `ldrbeq`. bgt vs ble only: swap the arms and invert the
  condition.
- A ROM branch into another arm's trailing compare: shared code after the
  if/else. A shared `bl; pop` tail: one call after the if/else with the
  differing arg in a local.
- Equal copies heading both arms go above the branch, two at most; one
  hoisted, the other still in both: "Head copies of an if/else".

### Compare chains and compare operand order

- `cmp 4; cmpne 6; cmpne 5` (`||` and switch merge adjacent values into a
  range test): `if (v != 4 && v != 6 && v != 5) goto go; return 1; go:`;
  for `v == 0 || v == 5 || v == 6`:
  `if (s != 0) { if (s != 5) { if (s != 6) goto go; } } return; go:;`.
- `bne` to a separate return: `switch (c) { case 4: case 5: case 6:
  return 0; }`; `switch (x) { case 0: case 7: ...; default: ... }` gives
  `cmp 0; cmpne 7; bne`.
- `cmp` operand order: read the field into a local first
  (`w = e->ids[j]; if (w == id)`); a clamp loading the limit first:
  `s16 m = g.f10; if (g.fc <= m) g.fc = m;` (func_0210ecf4),
  `{ u16 h2 = e->h2; if (e->h6 >= h2) e->h6 = h2 - 1; }` (func_0210c044);
  `(h = g->h106, h != idx)` gives `cmp r2,r6`, `(h = g->h106) != idx`
  `cmp r6,r2`; pointer-typed locals (`void *s4`) flip `cmpne r0,r1`.

### Switch and jump-table shape

- A jump-table entry that targets another case's trailing `b end` (which
  mwcc normally threads straight to the end): `case 12: if (o == 0)
  break; break;` keeps the case block alive (func_ov012_02135218). An
  empty `if (x) {}` or a dead goto does not.
- `cmp r0,#2; beq A; cmp r0,#6; b end` is a switch with an empty
  `case 6: break;`. A table with more entries than used cases needs an
  explicit empty `case N: break;` at the top index.
- Empty cases branching straight to the pop: `return` in a non-void
  function, `break` in a void one; a void function ending in a switch
  needs `break` in every case.
- Case bodies in ROM address order, not table index order (script it for
  giant switches); reorder bodies, not tests. An 8-byte size excess often
  means a redundant `default: return`. Fix the default target first
  (`case 0: case 1: case 2: default:`).
- Split-pivot mismatch (func_0206a5c4): explicit gotos in the ROM's
  compare order (`if (c > 12) goto A; if (c >= 12) goto L6; ...`), each
  leaf test a tiny `switch (c) { case K: goto L; }`, bodies in labelled
  blocks ending `goto Lend`.
- Switch expression: for `sub #0x36; sub #0x300` use the full constants as
  labels on the raw u16; 0x4000xxxx cases need a signed s32;
  `switch (nv & 0xff)` closed a 4-byte gap.

### Narrow types, truncation, sign extension

- `u16 n = f()` truncates at once; the ROM often keeps `u32 n` and casts
  `(u16)n` at the use. Assign both branch results straight into the u16
  so one truncation sits at the join (func_ov007_0213dca8).
- Params: `u8` params drop an `and #255` before bitfield stores; a u16
  param stops re-truncation before `strh`; u8/u16 params change stack-arg
  loads and prologue copies. search.py narrows params only with
  `--type-params` (func_0207af50's byte-valued params as u8).
- Callee prototypes: an `s8` trailing param stops hoisting the
  sign-extension out of a loop; u32 instead of u16 removes a truncation at
  the call; when the ROM extends at the call, declare s32 and cast
  `(s16)x`. Copy matched siblings' u8/s8 prototypes.
- `(u32)(u8)a` as an arg puts the `and #0xff` before the other arg setup;
  a u8 temp for a 5th (stack) arg.
- `mvn rX,#0; smulbb` is an s16 negated with `b *= -1`; an s32 with
  `(s16)` casts folds to rsb (func_0210ea44). s8 locals kept as `lsl #24`
  temps (`cmp rX, rY, asr #24`): `s32 v = (expr) << 24` used as `v >> 24`
  (func_020c9378, common_subs off).
- Shifts: `u32 t = (u16)(o->ec >> 1)` gives `lsl #15; lsr #16`;
  `(s16)(w >> 1)` on a u32 `lsl #15; asr #16`; `u32 s = (u16)(a << 1)`
  keeps `a<<17`; `((u32)h << N) >> 31` gives lsr, `(u16 << N) >> 31` asr;
  `u32 ci = c & 1;` gives `and #1`. s16 `x >>= c` re-extends (`lsl;
  asr #16`) in loops, if-arms or prop off; `x = x >> c`: one `asr`.

### Bitfields and flag words

- Bitfields are LSB-first. Getters with `lsl; asr #31` need `s32 f:1`;
  setters (`bic; orr #1`) with `u32 f:1`; mixed: read `s32 b:1`, set through a
  `u32 b0:1` struct cast, `*(u32 *)&fl |= N` for one orr/bic.
- A u32 bitfield `id:16` gives the double lsl/lsr; `u8 f:1` reads with
  ldrb; shift-only tests are `u8 lo:4; u8 f:3` structs. Whole-word
  `str 0`: `*(u32 *)((u8 *)o + off) = 0`. Plain u8 ops
  (`p->f &= ~3; p->f |= 1;`) beat 1-bit fields in some functions.

### Multiply, mla and fixed point

- FX matrix code: products in natural order (`x*m0 + y*m3 + z*m6` with
  `(s64)` casts and `>> 12`); a translation add needs `(s32)(...)` around
  the shifted s64 (else `adds`); a negation needs an s32 temp.
- Rounded FX multiply (`smull; adds #0x800; adc`): a static inline
  `s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }`
  (cross products `t = fxm(B); t = fxm(A) - t; o->x = t;`); a macro
  `((s32)(((s64)(s32)(a) * (b) + 0x800) >> 12))` where the inline rotated
  registers across repeated blocks (func_020d66dc); or the
  product written inline (func_0207af50).
- mla operands: in `x = p1; x = p2 + x;` p2 is the standalone `mul` and p1
  folds into the `mla`; write the ROM's mla operand first.
  common_subs off stops `smull` turning into `umull` + `mla`.
- `+*&|^==!=`: int constant right, float left; else the costlier
  operand goes right (const 0, load 1, call 4; `a OP b`: the larger,
  +1 if equal, +1 more for `*`; tie: as is). ROM costlier left:
  `t = X; t OP Y`. Calls run left-first in that tree (argument calls
  and a store's address first, all before its loads/store); else
  `t = g();` first. `x = y OP x` is `x OP= y`: write
  `w2 = i + w` or `sa = r.d; sa += a;` (func_02034164); add into
  the other operand (`w += t; base += w/10;`).

### Runtime helpers and soft float

- Check soft-float comparator flags for NaNs: in func_ov003_0213a300 the
  ROM's `_fls`/`blo` skips only strict less, unordered enters the body.
  `!(acc - last < 4096.0f)` preserves this; `>=` selects `_fgeq` and
  skips unordered. Keep duplicate FP operations and their order.
- `_u32_div_f` at 02019f48 returns quotient in r0 and remainder in r1.
  When both are live, `extern u64 _u32_div_f(u32, u32)` captures the pair
  (low32 quotient, high32 remainder); its zero-divisor path returns the
  dividend and remainder 0 (func_0210ea44).
- A getter may not write its outputs: func_0208fac0 skips them when
  data_0212eea8 is null or its header < 2, yet func_ov000_01ffc3f8 reads
  those slots. Do not add zeros.
- Operators call helpers by name; calling one by its func_ name only
  reproduces plain add/sub/mul/div, and `sum = sum / cnt` gives a
  different register web than calling `_s32_div_f`.
- `v *= 10.0f` puts v in r0 for `_fmul`, `v = c * v` the constant
  (`t += 0.1f` for r0 = t, func_0210337c); one shared `_ffix`:
  `(s32)(c ? a : b)` with one cast. fdlibm code: plain double C with
  `HI(x)`/`LO(x)` macros. main 0x02017e1c-0x020197cc is the soft-float
  runtime (hand asm): skip.

### Stack layout and spills

- Slot order (mwcc-regalloc.md, "Stack slots"): a smaller object sits
  lower, and of two same-size locals the later-declared; spill slots
  come first, one per spilled vreg in ascending number (swap two by
  swapping the vregs' numbering). `xray.py slots FUNC` gives each
  slot's variable and ROM offset.
- Spilled register locals (stored once and reloaded per use, slots just
  below the address-taken locals) are plain locals declared in reverse
  ROM slot order (func_0207f324, func_020c7448);
  func_ov003_0213b858 declares the register locals first in ROM register
  order, then the spilled ones. func_0208b408: plain s32 flags, each
  zeroed in its own statement, not a volatile struct.
- Under lifetimes off the spill pick among equal-cost locals takes the
  first-declared: declare the ROM's spilled ones first (func_020ba3b4).
  A loop counter that always takes the lowest spill slot: declare it
  `long`, and it takes its declaration-order slot (func_020c670c).
- An extra or swapped spill slot can be a CSE temporary from a sign
  mismatch: func_020c52a0 passed `s32 m` to an extern declared with a
  `u32` param; declaring it as its callee defines it (`s32`), with
  `u8 *q` declared last, matched.
- A slot swap fixed by byte callee params plus
  `u32 x; u8 y; u32 v10, e, flag;` in that order (func_020663d0).
- Arrays of at most 64 bytes go lowest, in reverse declaration order;
  bigger arrays above.
- Fixed adjacent slots mwcc reorders: one local struct in slot order;
  other address-taken objects as separate locals in reverse memory order.
  Two u8 out-params: `u8 pr[2]` passed as `&pr[1], &pr[0]`.
- A local struct whose address is never taken is scalarised: spilled
  fields need separate declarations permuted for slot order.
- Lifetimes off puts spilled locals at the ROM's slots
  (`volatile` locals land wrong); spilled hoisted temps take slots in
  declaration order; turn hoisted `a+K` bases into explicit locals,
  leaving one inline.
- A spilled param or local stored or reloaded at the wrong point: the
  value's narrow type. Params take the callers' types, all together
  (`s16 x, s16 y, u8 fl`, func_020a67a4; `u8 y, u16 h`, func_020934d0).
  Locals: u8 with a callee returning u8 (func_020b6b4c) or u8 callee
  params (func_02077520); each copy of an s8
  as s8 (func_ov003_021344f0); loaded fields' exact types (func_020c670c).
- Stack traffic: a dead `str r0,[sp]` of a call result: `volatile` local
  plus a temp (`rr = f(); a0 = rr; o->f = rr;`); a stack param reloaded
  after a call: `*(volatile s16 *)&d`; a stack loop bound loaded just
  before a for/while: `m = e;` after the last call (func_02074a34);
  before a do/goto loop, maybe spilled to a frame slot: `opt_propagation
  off` or level 3.

### Struct copies and by-value structs

- `*dst = *src` of a two-halfword struct loads both fields before either
  store; declare the copy counter before its cursor pointers
  (func_ov004_0213d284, lifetimes, SR and LI off).
- A swapped source/destination cursor: declare the destination pointer
  before the source pointer, then `*dst = *src`, propagation off
  (func_020ecbb0, func_02049dac).
- 64-byte assignment gives 4x `ldm!/stm!`; 12 bytes ldm/stm; 8 bytes two
  ldr/str (as s64: ldm/stm); u16 pairs
  `typedef struct { u16 a, b; } Pt; *(Pt *)out = *(Pt *)in;`.
- By-value: `typedef struct { u32 h, a, b, c; } Hd; f(Hd s)` gives
  `push {r0-r3}` plus `ldr rX,[sp]`; a param whose address goes to a
  callee also gives `push {r0-r3}`. Variadic va_start:
  `ap = (char *)((u32)&fmt & ~3) + 4`.

### Addressing mode and load operand order

- `(p + i * 2)[1]` instead of `p[i * 2 + 1]` removed seven extra LSLs in
  func_020c4364; `(row + j)[0x74]` gives `add; ldrsb [r,#imm]`
  (func_ov003_0213b054); `(arr + k)[C]` for `arr[k + C]` (func_0203761c).
- Group integer offsets before adding the pointer: `p + ((x << 5) +
  (y << 2))`, not two pointer additions, restored the swizzle LSL in
  func_0205691c.
- An array's first element addressed off sp, the rest through
  `add r3,sp,#N; [r3,#6]`: write `l.v[0].x`, then `V3 *pv = l.v;
  pv[1].x` (func_021038b8).
- `*(u8 *)(idx + base)` vs `base[idx]` flips `ldrb rX, [a, b]` operands;
  a 2D extern array (`data[idx][i]`) fixed `[r6,r4]`; swapped add
  operands on a byte index: `((Row *)((u8 *)p + 0x208))[a].b[idx]`.
- `E *p = &tab.e[i]` gives `add r2,r1,r3,lsl #4`; byte pairs
  `((u8 (*)[2])out)[k][0]`; `*(u16 *)((u8 *)map + ((i + K) << 1)) = v`
  stops `add base; strh [r,#imm]`.

### SDK, MSL and GX source shapes

- main 0x02000000-0x02010000 is NitroSDK; write the known SDK shape:
  MTX_Concat33/43 with reused `register x,y,z / xx,yy,zz`; MTX_RotAxis33
  with s64 t, ss, xx, yy, zz from s32 inputs, s32 results, `x*x*t` /
  `t*x*y` order (func_02000e98); OS_CreateThread's chained
  `head = tail = 0`; OS_InitThread's stack bound as one ternary, f188
  stored before f184 (func_02006eec); CP divider static inlines, a
  non-volatile u64 store for stm, `(s16)((t << 2) >> 9)` not
  `(t << 9) >> 16` (func_0200dce0); CARD lock fields volatile
  (func_0200f414).
- func_02032f64: `#pragma opt_dead_code off` kept the ROM's empty
  counting `for` loop (a goto form lost it); its s64 field halves: a
  block `s64 v = n;`, then both stores through `(volatile GG *)g` (f0
  then f8).
- Byte blend: a full u32 weight cast to s32 at each product, a separate
  `u8 ab = b[3]` after the first alpha product (func_02036454).
- SMULL then UMULL is signed 64-bit lowering: s32 trig locals, then
  explicit s64 copies in ROM sign-extension order (func_ov000_01ffd76c).
- Hardware: `*(vu32 *)0xADDR`; `stm` over hardware registers needs plain
  non-volatile u32 stores; DISPCNT/BGxCNT: a local
  `volatile DC *d = (volatile DC *)0x04000000;` per engine block.
- GX: NitroSDK-shaped static inlines (G3_TexImageParam with 8 args,
  G3_TexPlttBase, `G3_TexCoord(s32 s, s32 t)` doing `(u16)(s16)(s >> 8)`
  inside, G3_Vtx(s16)) with values passed directly (func_020a0a68,
  func_020e67f8); triples via `static inline tr(x,y,z)`; TEXIMAGE
  `(addr>>3)|(fmt<<26)|(s<<20)|(t<<23)|K`.
- ov000 vertex packing: an inline
  `pk(hi, lo) { s16 h = hi >> 8; s16 l = lo >> 8; return (u16)l |
  ((u32)(u16)h << 16); }`, no volatile, and a word pair copied as
  `*(P8 *)&r4->f88 = *(P8 *)data_027e1174` (`P8 { u32 a, b; }`) so both
  loads precede the stores (func_ov000_01ffc3f8, func_ov000_01ffcab4,
  func_ov000_01ffbfac).
- Hand asm, label it at once: inline `clz`, mrs/msr, `stm ^`, CP15
  mcr/mrc, `cmp; blt A; b B; A: op; B: blt` chains, `swp`, MI_Cpu
  fill/copy, LZ/RL/Huff decoders, CP_SaveContext/RestoreContext,
  Thumb BIOS stubs 0x02000000-0x02000800.

## Still open

- A stack-param spill placed before/after other prologue copies (narrow
  types first; causes in research/mwccarm-spills.md): func_020743ac,
  func_020455fc.
- Large spill-heavy functions whose slots and callee-saved assignment
  differ throughout: func_020a6fd4, func_02072ffc.

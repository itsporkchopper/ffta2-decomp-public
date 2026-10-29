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
newer. NitroSDK func_0201149c (STD_TVSNPrintf) matches under sp1p2 and
scores 183 under sp1p5. So try `MWCC=2.0/sp1p6 python3 tools/match.py check
FUNC` (SDK code: also `2.0/sp1p2`) on a stuck function, and add an override
only when it matches there and not under sp1p5.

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
lifetimes, common_subs, loop_invariants (LI), strength_reduction (SR).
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
  (func_ov000_01ffedb4 as a copy of func_ov000_01fff070, func_02102c24 of
  func_02102a88).
- `match.py args FUNC`: check each callee's real arg count (`<<` rows)
  before permuting. Confirm flags against the callee (func_02009650 sets
  r3 before every read: no 4th arg). Tails are followed through a
  literal-loaded register (three edges); check others by hand:
  func_0205d828 only changes r0 before `bx` to func_02041624, which reads
  r1, so it forwards a 2nd arg. Predicated paths can hide a read
  (func_020a42d0's r3).
- `tools/search.py FUNC` runs the pragma-subset sweep (up to 3 of the
  five off, the draft's own set kept and replaced) with type, order and
  declaration searches under each set. Run it on the untouched draft and
  again on every alternative spelling: a spelling that scores worse alone
  can match after a search. Within a few diffs a sweep alone rarely helps;
  read the asm. `--modes roles` anneals locals' roles safely:
  func_020be910 matched; role splits then declaration order matched
  func_ov011_0213dec0 (42 -> 16 -> 0).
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
    `func_0200a640(data_0211ede0)` (func_02009e18, 20 diffs); a hidden 0:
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
  passes the full temporaries to func_020859f0.
  Conversion guards/consumer caveat: [rules](research/mwccarm-instruction-selection.md).
- `return func(...)`; a result still in r0 across trailing stores:
  `s32 r = f(v); store; return r;`.
- A stale r0 on an early out (`popeq`, no `mov r0`): the function returns
  the pointer (`return o`), from a search loop not the index.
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
  func_ov012_0213633c 13 -> 2: v had to drop overlaps to simplify first.
  `xray.py whatif FUNC --order a,b,c [--at x=N] [--late a,b] [--drop a:b]
  [--merge a:b]` tries several what-ifs at once (it predicted
  func_ov003_02138fec's 88 -> 39).
- A local xray shows as an `@N` temp coloured after every local: a
  conversion at a use makes it a compiler temp; without the conversion it
  is a real local whose declaration order counts. A u8 passed to a u32
  param: declare the callee param with the local's type (u8,
  func_020c4e50; s32, func_02108e84); a u32 compared with an s32, a signed
  compare of a u32: cnt s32, `tmp[(u32)i]` (func_020b7504, func_020fecf0).
  But func_020c7d1c's call result matched as u32 cast `(s32)` at its
  compare, func_020eae64's count as its own u32 declared after the index.
  Also @ temps: a variable reused as a later loop counter (give that loop
  a fresh one, func_02077520); j in `list[j++] = v` (write
  `list[j] = v; j++;`, func_020f3be4).
- A constant the ROM keeps in a later callee-saved register than a loop
  counter: the code generator's constant temp is numbered above every
  local. Hold it in a local under `#pragma opt_propagation off` (u8 for a
  byte store, else an extra `and`), and count the loop with a variable
  whose first live range is that loop (func_020fe260). Statement placement
  also renumbers it: following xray's hints, func_ov000_01ffaf78's
  `V12 *p = &z1; p->a = p->b = p->c = 0;` went after the a1 copy and
  before the b1 copy (propagation off, literal 0s).
- A param the ROM colors first (lowest callee-saved register): its degree
  must reach K (14). Separate locals instead of reusing params, without
  `opt_lifetimes off`, then order the locals' declarations
  (func_020faea8).
- An instruction short where the ROM keeps a value in a callee-saved
  register (e.g. `ldrb r5,[r6,#1]` ... `mov r0,r5` around a call): the
  original reused an existing local instead of declaring a fresh one.
  Reuse the earlier local of the same type whose last use comes before
  (`nm = r6->b1;` instead of `u32 s; s = r6->b1;`); search.py's mutate
  mode tries these merges (func_020e40bc, func_020a88d8 180 -> 167).
  Also: an outer double for a block-local one (func_0201524c); lifetimes
  off: a call result in a dead local (func_ov004_0213b554), a field in a
  multiply-assigned s32 (func_02050fd8, xray merge what-if).
- Raw byte offsets and integer list handles as a verified node layout
  and typed list-head pointers (func_020ee5f0, layout from
  func_020415ec/func_02041624, two-arg func_020a18a4).
- A multiply loop's temps rotate: load the second input after the first
  product, no store between (func_02036640).
- A flat initializer's cursor in ip, not callee-saved: nested block types
  and separate typed pointers (func_ov004_021339e0 from sibling
  func_ov006_02133be8).
- Default colouring (no loops): the first-defined local gets the highest
  of r4-r10, params highest of all; compiler temps are coloured first.
- Assignment order, not declaration order, often decides: move a local's
  assignment point; `a = b = 0` vs `b = a = 0` swaps registers. A variable
  assigned twice splits into two webs: use a call result directly
  (`a->p = f(x, 0x10)->w14`).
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
- Branch-local loop counters from the shared zero (`j2 = k; i2 = k;`)
  plus a declaration x pragma climb (batch 433).
- Rotated loop temps, instruction order already right: stage each read
  in its own u32 local, all reads before the stores, propagation off,
  then vary the read order (func_02036590, func_02036690).

### Register swap under opt_lifetimes off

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
  with casts (58 -> 0). func_020e40bc: one s32 local per ROM register,
  declared after r6,q (a u32 with `(s32)` at the use split into a temp,
  96 -> 0); func_ov003_0213aa0c: gate/p as one `B *` (cast to `A *`), t as
  the flag and both loop counters. Which variable a loop reuses matters
  more than declaration order.
- Block locals: one live across a call acts as a function-level local
  (func_020264fc 113 -> 102, unmatched); switch cases with identical ROM
  registers share one set of function-level locals (func_0203761c); a
  loop cursor reuses a
  function-level local spanning the cases (func_020d3f10). A block local
  and a function-level local swapped: move the block local into the
  other's declaration slot and declare the other last
  (func_ov003_02138fec). A counter kept callee-saved where the ROM uses a
  scratch register: assign it after the call (func_ov003_02138ecc). A
  constant in ip instead of a local's register: assign the local in both
  if/else arms so its def is cross-block (func_020af900).
- `search.py`'s wide mode tries these respellings (signed long and both
  full-range enums for each eligible s32 local, unsigned long for u32);
  from the plain-s32 drafts it rematched func_ov007_02136304 (4 -> 0)
  and func_01ff98bc (24 -> 0).
- A reused signed local or temp as
  `enum { I_MIN = -2147483647, I_MAX = 2147483647 } i;`
  (func_ov007_02136304) or with `MIN = (-2147483647 - 1)` plus natural
  x/y store order (func_01ff98bc; func_01ffa5b4 reusing enum a2n).
- Adding an unused local changes colouring under lifetimes off (one went
  4 -> 46), so dummy declarations are a search lever.
- `#pragma opt_lifetimes off`: first-declared locals get the lowest
  callee-saved registers, register params after the locals (last param
  lowest). Hoist block-scoped temps to function level, then permute.
- Big functions: lifetimes + propagation off, locals declared in the
  ROM's r4..r11 order (func_02108e84: 135 -> 0). Params in low registers
  with locals in r4-r11: copy params into locals declared in ROM order
  (exact 0x600-byte match); a param in r4 ahead of locals: `s32 a = a0;`
  declared first, common_subs off too. State-machine switches: try
  lifetimes off (+ propagation off) on the whole file first (61 -> 0).
- A block temp (`{ s32 xx = base + i; ... }`) gets a scratch register.
- `*p++` in an expression pushes p to the highest register; `*p; p++;`
  restores declaration order. `list[i++] = x` pushes i to the lowest;
  `list[i] = x; i++;` restores it.

### Hoisted base or offset in the wrong register or place

- Write bases and offsets inline at each use, not as a named local:
  `a->f5fa4` not `p = a + 0x5000`; `self + 0x11008` not
  `k = self + 0x11000`; `base + 0x4c0 + 0xc000` (96 -> 4); then re-sweep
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
- `#pragma opt_common_subs off` recomputes `a+m` after calls;
  `#pragma opt_loop_invariants off` stops hoisting `e + x*4`. A named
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
- The global base inline, `q = &((Slot *)*(u8 **)&data_0213050c)[k]`
  (func_020abb60).
- `mov rI,#0`, a hoisted `mov rX,#stride` or a base add in the wrong order:
  - LI off with the global inline in the loop (`&data_0213050c->b[i]`,
    `i < data_X.f76c`; eight in batch 419), plus SR off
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
    declared before the scalars (func_02056fb4's `frame`, `data`, `vals`).
- `if (flag) ...; i = 0; goto cond;` keeps mwcc from branching over the
  loop setup. `u8 n; ... n++` stops folding the initial 0.

### Loop shape

- Every loop the ROM enters with `b cond`:
  `goto cond; body: ...; cond: if (...) goto body;`; with `continue`:
  `goto cond; body: ...; next: i++; cond: if (...) goto body;`; test first:
  `w: if (cond) { body; goto w; }` (func_0210337c); mid-loop exit:
  `for (;;) { ...; if (x) break; ... }`.
- `subs; bne` count loop: `u32 count; do { ... } while (--count);`
  (func_ov005_02137160).
- Tail `blt body; b exit`: a dead `p = 0;` before `goto exit`; a dummy
  `else { r = r; }` flips `beq top; b out` into `bne out; b top`.
- Dead loops the ROM keeps: a volatile bound (`((volatile O *)o)->h14`)
  plus the goto form; a dead `if (i < n) return;` after it.
- Test reloaded each iteration: `((volatile Tab *)t)->n`. A loop-invariant
  null test split into two loops: one loop with
  `if (l != 0) e = l->arr[i];`.

### Mul- or lsl-indexed table loops

- Recompute an inner array field directly instead of using an outer
  element pointer: `arr[i].f10[j]`, not `ep->f10[j]` (func_02072af0, SR,
  propagation and LI off).
- A 2D cell array may need a flat element struct and direct field
  indexing: `Cell { s16 x; u16 b0 : 1; }`, `o.v[j][i]`, SR and LI off
  (func_0208e49c).
- To keep the byte offset saved and the element pointer in a scratch
  register, spell a four-byte copy as `u32 off = (u32)i * 4; E *to =
  (E *)((u8 *)p + off); *to = to[1];` (or `to[-1]`): func_020f1f18 with
  lifetimes, LI and SR off; its counts keep the offset bounded.
- Keep `lsl #N` / `mul` indexing: `#pragma opt_strength_reduction off`
  plus the goto form (every such loop in ov012).
- Base/mul register swap (func_020237fc): repeated `tab[i].x` instead of
  a pointer; the base inline, `*(u16 *)((u8 *)q + 0x66 + i * 0x38)`, with
  propagation off; test `data.t[i].a` then `e = &data.t[i]`, lifetimes +
  propagation off.
- A repeated `i*stride` mul being CSEd: `ents[(u32)i].f` (76 -> 8). Raw
  offsets as a typed array (`E e[6]; e[i].busy`) under lifetimes + LI +
  SR off. A store after a call recomputing `i*stride`: compute
  `void **pp = (void **)(base + i * K)` before the call, `*pp = 0` after,
  propagation off (func_020d29d4).
- The index mul emitted after the RHS load: compute it first in the body,
  `kk = i * 6;`, then `*(s16 *)((u8 *)&pb[0].F + kk) = ...` (func_02034164).
- `i` in a lower register than the mul result (func_02031c98): a zero
  local stored in the body and re-set to 0 in the loop test before each
  iteration, `if (i < 2) { z1 = 0; goto body; }`, as sibling
  func_02032bb8 does.

### Instruction order (scheduling)

- `python3 tools/xray.py sched FUNC`: the compiler's own scheduling
  decisions against the ROM's order. It runs before register allocation
  (again after it for blocks changed since): per cycle it takes a due
  deadline, then more successors made ready, then greater height, then
  current program order. Before allocation only, rank breaks height ties
  and high pressure favors freeing registers. "Not ready yet" names the
  dependency (often a store that must follow a load in source order).
- A block is scheduled again after allocation only if a later pass added
  or deleted an instruction in it (spill code, a copy deleted because both
  sides got the same register). `brief`'s resched line says per block
  whether ours was and whether the other choice gives the ROM's order.
  Copies that get deleted come only from a store used as a call argument
  with a constant, parameter or call result (`f(8, o->b = 6, 1)`,
  func_ov011_0213f77c), a chained constant store (`o->c = o->b = 6`) or a
  parameter passed on; local copies and `k + 1` values never do
  (mwcc-regalloc.md).
- The scheduler splits a long block by pcode count (sched lists the
  blocks). Split at the wrong point: drop a copy (func_020f9f84) or add
  raw pcode (`x0 = v3[0] = expr` chains, func_02034164; probe with dead
  duplicate stores).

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
- Search: shuffle or hill-climb the stores, allowing one duplicate, scored
  with `match.py score` plus a size penalty; never move a line across a
  call or label.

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
  propagation off; then permute statements (305 -> 125).
- A constant the ROM keeps in a register needs a local under propagation
  off: `u32 one = 1;`, `u32 base = K;`,
  `{ s32 a3 = 3; f(p, 0xd, a3, 0xc, 1); }`.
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
- Log theory: a straight-line `f = (x != C)` diamond is always ne-first;
  eq-first appears when the join has an extra predecessor (loop with
  break, outer if, switch with a default).
- eq-first `moveq #0; movne #1`: `fl = g() == K ? 0 : (fl = 0, 1);` with
  file-level `#pragma opt_propagation off` (also the case-8 `cmp r0,#1`
  selects of func_ov011_0213c79c). Between locals:
  `v = i == idx ? 0 : (v = 0, 1)`; into a bitfield:
  `{ u8 fl; fl = c == K ? 0 : (fl = 0, 1); t->a = fl; }`.
- ne-first `movne #0; moveq #1`:
  `switch (x) { default: v = 0; break; case 0: v = 1; }`; for a flag arg
  keep the other call result in its own local.
- Bool returns: ne-first
  `switch (f()) { default: return 0; case 0: return 1; }`; eq-first
  `static inline BOOL z(a) { return f(a, 6) == 0; }` or
  `if (f() == 0) return 0; return 1;`.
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
  `u32 ci = c & 1;` gives `and #1`.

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
- Rounded FX multiply (`smull; adds #0x800; adc`): a static inline
  `s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }`
  (cross products `t = fxm(B); t = fxm(A) - t; o->x = t;`); a macro
  `((s32)(((s64)(s32)(a) * (b) + 0x800) >> 12))` where the inline rotated
  registers across repeated blocks (func_020d66dc: 40 -> 0); or the
  product written inline (func_0207af50).
- mla operands: in `x = p1; x = p2 + x;` p2 is the standalone `mul` and p1
  folds into the `mla`; write the ROM's mla operand first.
  `#pragma opt_common_subs off` stops `smull` turning into `umull` + `mla`.
- Operand order depends on the frontend/optimizer and surviving expanded IR
  (see [emission boundaries](research/mwccarm-codegen-emission.md)); there is
  no universal source-right-first rule for `+`. Put calls
  in separate statements (`q = f(c); r = g();`); split `w = i + w` into
  `w2 = i + w`; accumulate into the other operand
  (`w += t; base += w / 10;`). A swapped commutative sum: a new variable
  loaded first, `sa = r.d; sa += a;` (`a = r.d + a` and `a += r.d` did
  not, func_02034164).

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

- Slot order (StackFrame.c's assign_locals_to_memory, checked on ARM):
  passes by size, objects of at most 1, 2, 4, 8, ... 512 bytes, then the
  rest; each pass takes the locals list in order (declared locals
  last-declared first) from offset 0 up. So a smaller object sits lower
  and the later-declared of two same-size locals sits lower. Spill slots
  (registers that ran out) come first, one per spilled vreg in ascending
  vreg number: swap two spill slots by swapping the vregs' numbering.
  `python3 tools/xray.py slots FUNC` names each slot (variable, spilled
  vreg) and the ROM's offset for it.
- Spilled register locals (stored once and reloaded per use, slots just
  below the address-taken locals) are plain locals declared in reverse
  ROM slot order (func_0207f324, func_020c7448);
  func_ov003_0213b858 declares the register locals first in ROM register
  order, then the spilled ones. func_0208b408's flags matched as plain
  s32 locals each zeroed in its own statement, not a volatile struct.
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
  fields need separate declarations permuted for slot order (147 -> 0).
- `#pragma opt_lifetimes off` puts spilled locals at the ROM's slots
  (`volatile` locals land wrong); spilled hoisted temps take slots in
  declaration order; turn hoisted `a+K` bases into explicit locals,
  leaving one inline.
- A spilled param or local stored or reloaded at the wrong point: the
  value's narrow type. Params take the callers' types, all together
  (`s16 x, s16 y, u8 fl`, func_020a67a4; `u8 y, u16 h`, func_020934d0;
  func_020c9ae8, func_02102a88). Locals: u8 with a callee returning u8
  (func_020b6b4c) or u8 callee params (func_02077520); each copy of an s8
  as s8 (func_ov003_021344f0); loaded fields' exact types (func_020c670c).
- Stack traffic: a dead `str r0,[sp]` of a call result: `volatile` local
  plus a temp (`rr = f(); a0 = rr; o->f = rr;`); a stack param reloaded
  after a call: `*(volatile s16 *)&d`; reloaded only when needed:
  `m = *(volatile s32 *)&param;` before the loop.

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
  func_ov000_01ffbfac). Low 16 bits of an LSL8/ASR16 result:
  `((u32)v >> 8) & 0xffff` (func_ov000_01ffb53c, unmatched).
- Hand asm, label it at once: inline `clz`, mrs/msr, `stm ^`, CP15
  mcr/mrc, `cmp; blt A; b B; A: op; B: blt` chains, `swp`, MI_Cpu
  fill/copy, LZ/RL/Huff decoders, CP_SaveContext/RestoreContext.

## Still open

- A stack-param spill placed before/after other prologue copies (narrow
  types first; causes in research/mwccarm-spills.md): func_020c5758,
  func_020ea9b0, func_020743ac, func_020455fc,
  func_020a652c.
- Large spill-heavy functions whose slots and callee-saved assignment
  differ throughout: func_020a6fd4, func_02072ffc.

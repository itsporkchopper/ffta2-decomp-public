# Batch log

Lessons as each batch reported them, oldest first (moved verbatim from
the matching guide on 2026-10-24). The guide's recipes summarise these;
`grep` here for a function name or pattern when the guide is not enough.

- `match.py add` re-runs `check` and refuses non-matching files. Unmatched
  drafts may stay in `src/` unregistered; they are not built.
- Loops: mwcc rotates `for`/`while` and adds a guard. When the original
  enters the loop with `b cond` and has no top guard, write
  `goto cond; body: ...; cond: if (...) goto body;`. A mid-loop exit test is
  `for (;;) { ...; if (x) break; ... }`. If the original keeps
  `lsl #N` indexing instead of a walking pointer, try
  `#pragma opt_strength_reduction off` ... `#pragma opt_strength_reduction reset`.
- Float/double arithmetic in C calls runtime helpers by name (`_fadd`,
  `_fmul`, `_ffix`, `_fflt`, `_f2d`, `_d2f`, `_feq`...). `/` and `%` on s32
  call `_s32_div_f` (quotient in r0, remainder in r1). These names exist in
  `symbols.txt`; if check reports a name "is not a symbol", tell the
  integrator the name and the original target address instead of working
  around it.
- Sin/cos: `data_02114774` is an s16 (sin, cos) pair table indexed by
  `((u16)angle >> 4) * 2`.
- Big state struct pointers (`data_ov003_0213f0a0` etc.): declare `extern u8 *`
  and cast per field, or define a local struct with padding arrays.
- A callee whose r0 flows to the caller's return = `return func(...)`.
- A function with more than 4 args reads extras from the stack; add the
  params to the signature.
- Struct assignment of 64 bytes gives the 4x `ldm!/stm!` copy; local struct
  init from a data symbol gives `ldm/stm`; local declaration order sets
  stack layout.
- If/else with an early return: try `if (c) { body } else { return X; } return 0;`.
- `static inline` helpers defined in your file can reproduce scheduling that
  plain statements do not.
- `while (call() == 0) cb(x);` with the test first and no duplicated test:
  `w: if (cond) { body; goto w; }`.
- A typed struct for a shared global (`G { u8 *p; u32 b; D *d; }`) can fix
  register allocation where raw `u8 *` offset arithmetic does not.
- Later-declared locals sit at lower stack addresses. Trailing args passed
  straight through in r1-r3 are real params of the function.
- Digit loop ending `adds; addne cnt,cnt,#1; bne`:
  `for(;;){ d[cnt]=v%10; v/=10; if(!v) break; cnt++; }`.
- `match.py check FUNC /path/variant.c` checks an alternate source file;
  useful for scripted declaration-order permutation searches. mwcc bitfields
  are LSB-first. `a = b = 0` vs `b = a = 0` swaps registers.
- Index off the parameter with the full offset (`a->f5fa4`) rather than a
  local `p = a + 0x5000`; the local changes register allocation.
- Assignment order (not declaration order) often decides allocation; reusing
  one variable for several roles can fix a register. When only an addressing
  mode differs, try other spellings (`((s32 *)P)[i + 44]` vs `P + i*4 + 0xb0`).
- Helper scripts: other agents share the scratch dirs. Name helpers uniquely
  (include your batch number) and never `pkill -f` broad patterns.
- If mwcc emits a trailing `add sp; pop` that the ROM lists as a separate
  tiny symbol, the symbol split is wrong: report it to the integrator
  (`tools/find_fragments.py --merge` folds such fragments back).
- `cmp r0,#2; beq A; cmp r0,#6; b end` is a `switch` with an empty
  `case 6: break;`, not an if/else.
- `*(u8 *)(idx + base)` vs `base[idx]` flips the `ldrb rX, [a, b]` operand
  order. Declaring a callee with fewer args than it really takes can free
  r1 and line up the caller's registers. A `static inline` helper with its
  own null check reproduces a redundant `moveq/bxeq` double check.
- Signed 1-bit bitfields (`s32 f:1`) give the `lsl; asrs #31` flag test;
  a u32 stored into a 1-bit field gives `lsl #31; lsr`. A whole-word
  `str 0` over a flag word needs `*(u32 *)((u8 *)o + off) = 0`.
- A `u8 n; ... n++` counter (instead of `u32 n = 0`) stops mwcc folding
  the initial 0 into a constant when the ROM keeps a register copy.
  Chained init `i = sum = n = 0;` reproduces `mov rA, rB` zero copies.
- Locals at fixed adjacent stack offsets that mwcc reorders: wrap them in
  one local struct. Stack byte pairs: declare in reverse address order.
- A jump table with more entries than used cases needs an explicit empty
  `case N: break;` at the top index. Identical case 0/1 bodies in a
  `switch` give `beq A; cmp 1; moveq` shapes that if/else does not.
- `if (!v) return 0; switch (v) { case 0: return 0; default: break; }`
  reproduces a redundant same-flag test after a predicated early return.
- A callee result kept in a temp (`q = f(G); g(q, G + 0xac)`) stops mwcc
  caching the global in a callee-saved register; a volatile field in a
  loop condition forces a per-iteration reload.
- `tools/permute.py sweep SECONDS JOBS FUNC...` runs decomp-permuter on
  drafts (integrator only; it is CPU heavy). It found a register-swap fix
  that manual permutation had missed.
- Reusing the incoming pointer param as the loop variable
  (`if (a == 0 || (a = a->f) == 0)`) and `u8` params (no extra `and #255`
  before bitfield stores) fixed several register diffs.
- `#pragma opt_common_subs off` ... `#pragma opt_common_subs reset` makes
  mwcc recompute `a+m` after calls instead of caching it in a register.
- `movne r0,#0; moveq r0,#1` (the open conditional-move-order problem) after
  an early `moveq r0,#1; bxeq lr` matched as
  `switch (x) { default: return 0; case 0: return 1; }`.
  `if (x==2||x==5) return 0; return 1;` without predicated movs is
  `switch (v) { case 2: case 5: return 0; } return 1;`.
- A constant register shared with a preceding `str` can mean the callee
  takes a hidden extra arg (`f(p, 1)`). `x/2` on a u8 gives `lsr`, `x>>1`
  gives `asr`.
- `#pragma opt_lifetimes off` (+ `reset`) switches mwcc to per-variable
  register allocation, so declaration order then decides registers; it fixed
  a loop-variable register nothing else did (sometimes needs a declaration
  permutation on top).
- A `u16` local the ROM keeps in a callee-saved register may need to be
  `u32`. A `volatile G *` cast on one load stops mwcc reusing a cached
  global pointer.
- `#pragma opt_common_subs off` at file top removed unwanted CSE of `i*12` /
  `a+0x24` and made two large drafts structurally exact. A pointer-typed
  variable stops a 0 flag being const-folded into a bic-only bitfield store.
- Callee-saved assignment with no loops: the first-defined local gets the
  highest of r4-r10 (params highest of all). A jump-table switch holding
  goto-style loops changes the order versus an if-chain.
- With `#pragma opt_lifetimes off`, first-declared locals get the lowest
  callee-saved registers; hoist block-scoped temps to function level before
  permuting declaration order. `#pragma opt_propagation off` stops mwcc
  folding `v = 0; ...; b->f = v` into a constant.
- Repeating an expression (`r->e[i].l->n`) instead of caching it in a local
  pointer fixed a scheduling swap. A 2D extern array (`data[idx][i]`) fixed
  an `[r6,r4]` operand order. Callees may take a trailing constant 0 arg.
- A variable assigned more than once splits into separate register webs;
  using a call result directly as an expression (`a->p = f(x, 0x10)->w14`)
  instead of reusing a local fixed an r5/r6 swap.
- `0x7fff` emitted as `rsb rX, ip, #0x8000` (not a pool load) appears only
  when a 1 was stored to a struct earlier; ordering a `t.a = 1` store first
  reproduced it and fixed a param register swap.
- A stuck loop-counter swap was fixed with a separate variable per loop plus
  declaration-order permutation. Raw `G + i*0x30 + j*4 + 0x33c` arithmetic
  under `opt_strength_reduction off` keeps `ldr [reg,#0x33c]` shapes.
- Chained `a = b = 0` must be split into separate statements when the ROM
  reloads one from the stack (`ldr r3,[sp]`).
- A `clz` in the ROM is an inlined SDK helper (31 - clz(x)); no C spelling
  found yet (func_ov008_0213429c).
- An unexplained r1 at a call site is usually an earlier value still in r1
  (a prior arg or a just-loaded field); pass that value rather than guessing
  a hidden arg. `E buf[2]; &buf[idx]` gives the mul-by-size and register
  order that raw `buf + off` does not.
- Overlay init/teardown functions (wait loops, `Q = alloc`, `W32(off)`
  macros) match straight from a template like src/ov004/func_ov004_02136d70.c.
- Switch case bodies laid out in a different order than the jump table need
  the case blocks reordered in the source. An 8-byte size excess often means
  a redundant `default: return`.
- Reading a signed 1-bit bitfield and storing it into another struct gives
  the `lsl; asr #31; lsl; lsr` flag-copy pairs.
- A duplicated early dead store on a local struct (`s.f0 = 1;` before the
  other stores) creates the constant's register first and fixed ip/r3 swaps.
  Declare read-only tables `const` so loads hoist above stores.
- A jump table whose empty cases branch straight to the pop needs `return`
  in those cases, not `break`. `switch (x) { case 0: case 7: ...; default: ... }`
  gives `cmp 0; cmpne 7; bne` where if/else gives predicated `moveq`.
- A redundant `else { fl = 0; }` plus a nested `fl = 0` gives
  `mov r1,zeroReg; ...; moveq r1,#1` instead of a select.
- A call through a function pointer loaded into r2 with r1 untouched since
  entry is `f(self, msg)`. A u32 bitfield `id:16` read gives the double
  `lsl/lsr` that `(u16)` casts on a plain u32 cannot.
- Big functions: `#pragma opt_lifetimes off` + `opt_propagation off` and
  locals declared in the ROM's r4..r11 order gave an exact register match.
  A constant kept in a register (smulbb operand, `add r2,r3,#0x3e8` base)
  needs a block-scoped local with propagation off.
- `if (c) { ...; return 0; } return 1;` fixed epilogue order where if/else
  did not.
- Constants used in a loop (0, 0x1c) are hoisted into registers by mwcc on
  its own; write literals, not named locals, then permute statement order to
  fix the top-of-function `mov` order.
- `if (r != 2) {A} else if (r == 2) {B}` reproduces a redundant `bne`; a
  goto to a trailing `return 1` reproduces a shared return block.
- A loop test the ROM reloads every iteration matched with
  `((volatile Tab *)t)->n`. A wrong `add rA,rB,rC` operand order was fixed
  by splitting `w = i + w` into `w2 = i + w`.
- A u16 parameter stops re-truncation before a `strh`. An explicit
  `else w = 0` lets mwcc share one `mov ip,#0` with another zero store.
- `switch (x) { default: v = 0; break; case 0: v = 1; }` gives the
  `movne #0; moveq #1` order for a flag assigned to a variable (confirmed
  twice now; try it on every conditional-move-order diff).
- mwcc colors compiler temps (hoisted constants, folded zeros) before user
  variables; params get higher registers than locals. `void *z` with
  `(u32)z` keeps a zero copy as a real variable. For scripted searches,
  score with a difflib-aligned instruction diff: positional counts blow up
  when the size is off by one instruction. Prefix scratch files uniquely;
  sibling agents share the scratchpad.
- Heavy spill pressure: a local struct whose field addresses go to callees
  (`&w.cx`) forces it into memory, lowering pressure so spills match; put
  adjacent stack buffers in that struct to keep the layout. Under
  `opt_lifetimes off`, declare register vars in ascending target-register
  order. `if (r != -1) x = 0; else x = 1;` gave movne-then-moveq here.
- A global accessed via `mov r0,r4; mov r1,#N; strh` stores matched only as
  `extern s16 data_X;` with other fields read through `(G *)&data_X`.
  A dead `cmp r0,#1` after a call plus a constant hoisted into r4:
  `s32 v = K; ... if (f() == 1) v = K; g(v);`.
- Open: the `n >= 0` flag arg next to `abs(n)` (alloc wrapper
  func_0201f134) has `movlt/movmi #0` before `movge/movpl #1` in the ROM;
  no spelling found yet (func_ov011_02142c84, 02142ffc, 02143900).
- Conditional-move order theory: a straight-line `f = (x != C)` diamond is
  always ne-first; the ROM's eq-first order shows up when the diamond's join
  has an extra predecessor (inside a loop-with-break, an outer if, or a
  switch with a default, which is why the switch spellings above work).
- `u16 n = f()` truncates at once; the ROM often keeps the raw result
  (`u32 n`) and casts `(u16)n` at the use. A missing struct pad can turn
  field offsets into `base+0x500` forms. `switch (x - 0x60)` with explicit
  empty/duplicate cases gives a 6-entry jump table.
- `c ? z : 1` is eq-first (`moveq rX,rZ; movne rX,#1`) only when z is not
  provably constant; a local `z = 0` flips it to ne-first.
- Message handlers: if the ROM uses r2 for a switch or fn-pointer temp while
  r1 looks dead, r1 (the msg param) is still live as an argument; declare
  callees and fn-pointer fields as `(self, msg)`. A duplicated store
  (`b->f = 0; b->f = 0;`) stops mwcc folding a +8 base into the displacement.
- Params-in-lowest-registers (params r4-r6, locals higher in ROM) is not
  fixable by declaration order; open.
- Declaring a callee's trailing param as `s8` (instead of casting `(s8)n`
  at the call) stops mwcc hoisting the sign-extension out of a loop.
- Spill-heavy functions: locals declared in the ROM's stack-slot order
  (first-declared gets the highest address) gave an exact stack layout.
- An inlined bool helper with `movne #1; moveq #0`:
  `static inline s32 f(v, m) { switch (v & m) { default: return 1; case 0: return 0; } }`.
- `if (v != 4 && v != 6 && v != 5) goto go; return 1; go:` reproduces
  `cmp 4; cmpne 6; cmpne 5` where `||` or a switch merges 4..6 into a range
  test. A sparse switch with explicit empty cases gives a binary-search
  compare chain (`cmp 7; bgt; bge`); one more dense case flips it to a
  jump table.
- `#pragma opt_strength_reduction off` + `goto cond; body: ...; cond: if (...) goto body;`
  matched every `mul/lsl`-indexed loop in ov012. Uninitialised pad bytes
  before a pointer handed to a callee (`&s.pad`): use one combined local
  struct with trailing pad to match the frame size.
- An else-branch `mla` recompute matched by indexing through
  `(Row *)((u8 *)tab + i * 0x14)` in that branch only.
- A jump table whose empty cases hold a bare `pop` in a void function needs
  `break` there, not `return` (non-void: the reverse, see above).
- Struct copies of odd-aligned global bytes (`tab = *(S *)(data + N)`)
  reproduce byte-wise ldrb/strb init code. `((E3 *)&l.e[0].b)[i].a`
  reproduces a separately hoisted +1 base for stride-3 arrays.
- A bitfield flag stored as `if (c == 0) f = 0; else f = 1;` gives the
  `biceq; bicne; orrne` order.
- Literal-pool order equals the source order of first reference; keep
  pointer-assignment order fixed when permuting. `status = create(...);
  self->slot = status; a = self->slot;` (store then reload into a local)
  fixed an r4/r5 swap that statement-order search could not.
- Case-8 style `cmp r0,#1` selects with `moveq #0 ... movne #1`
  (func_ov011_0213c79c, 021367e4; also tried on 021385e8, 0213b864,
  0213fd48): solved by the eq-first recipe `v = f() == 1 ? 0 : (v = 0,
  1);` with file-level `#pragma opt_propagation off` (batch 408).
- `tst r0,#0x200; movne #1; moveq #0; cmp #0` needs a static inline BOOL
  helper wrapping the call and the mask test, not a local flag.
- Store-scheduling diffs around a local struct init: a scripted random
  shuffle (with duplicated stores allowed) found matches manual tries missed.
- A dead `mov r3,rX` right before a call is a hidden 4th arg. Re-reading a
  byte after a store through another char array needs a volatile cast to
  stop CSE.
- A hoisted `mov rN,#1` before a shift-test needs `u32 one = 1;` with
  `#pragma opt_propagation off`. Paired 2D-indexed buffer accesses need
  `#pragma opt_common_subs off` to stop a `b+(h<<9)` pointer CSE.
- mwcc stack-array order: arrays of at most 64 bytes first (lowest
  addresses, last-declared lowest), then arrays over 64 bytes; declaration
  order alone cannot put a big buffer below small ones.
- `pkill -f '[p]attern'` avoids killing your own shell when the pattern
  appears in the command line.
- main (NitroSDK register helpers): hardware register reads need `vu32`/
  `vu16` casts; a second raw register read (not a cached local) matches
  double-load shapes. `if (m != 0) { if (m == K) {...} } else {...}` puts
  the nonzero block first where a flat if/else-if does not.
- Switch split-pivot mismatches (ROM splits a sparse switch at a different
  case than mwcc) also appear in main (func_020040e8, {0,4,0x80,0x180}).
- GX code: `*(vu32 *)0xADDR`. A hardware address held in a pool register
  that also feeds a callee's r1 means the callee takes it as a hidden arg.
  Packed s16 pairs: `h = m[1] >> 4; l = m[0] >> 4; out = (u16)l | ((u16)h << 16)`
  avoids an ldm merge. NopClearFifo-style repeated `stm` to one address is
  SDK inline asm (label it asm).
- A dead-looking `ldr r1,=X; add r1,#0x3000; ldr [r1,#0xff8]` on
  data_027e0000 matches as `((u32 *)data_027e0000)[0xffe]` under
  `opt_propagation off`. A 12-byte-stride table the ROM reaches through
  separate symbols needs three extern arrays. IE/IF accessors return the
  previous value; a dead `ldrh` is a bare `*ime;` on a vu16 pointer.
- A pool load of a bare constant with no relocation (0x400,
  SDK_IRQ_STACKSIZE) needs an absolute linker symbol; open
  (func_020067c4, func_020067f8).
- A global addressed as `ldr r1,=sym; ldr r0,[r1,#0x20]` needs
  `extern struct { u32 pad[8]; u32 n; } sym;` (otherwise mwcc folds sym+0x20
  into the pool). `__clz`/`__builtin_clz` both emit a call in mwcc 2.0, so
  inline `clz` code is SDK inline asm; mrs/msr/`stm ^` routines are asm.
- Same absolute-constant problem: 0x1000/0x400 stack sizes (func_02006eec).
- OS lock pairs: when the unlock call gets r0 untouched since the lock,
  write `u32 s = lock(); ... unlock(s);`. `return data = C;` fixed a
  const/address register order. CP15 mcr/mrc routines are asm.
- u64 from two u32 fields: `*(u64 *)&s->lo` (shift composition adds
  `orr #0` junk); a u64 param arrives in r1:r2 after a pointer in r0.
  Stack-resident locals (OS_GetTick-like) need `volatile` locals plus a
  `volatile u64` read. A constant address stored through is folded into the
  pool unless first assigned to a local pointer (`S *s = (S *)0x027e3000;`).
- To stop mwcc predicating a short else block, invert the test or reorder
  the else-if chain.
- SDK hand asm tells: `cmp; blt A; b B; A: op; B: blt` double-branch chains,
  `ldm/stm` with r2,r3,ip, `swp`, MI_Cpu fill/copy and LZ/RL/Huff decoders;
  label them asm at once.
- DMA code `(ch*3+2)*4 + 0x040000b0` matches with a `vu32 *ctl` poll loop.
- `extern const T tab[]` (const on extern tables too) lets loads schedule
  before a preceding global store. A constant base kept in a register across
  a branch needs `u32 base = K;` plus `#pragma opt_propagation off`.
- mwcc will not CSE loads across stores to another pointer: hoist shared
  operands (a matrix column) into locals; 64-bit products then take the
  ROM's `umull+mla` form. `s += (s64)v->y * v->y;` as separate statements
  can match where one summed expression does not. A struct return of two
  s32 is `s64` (ldm). `stm` over hardware registers needs plain
  non-volatile u32 stores.
- s64 `/` calls `_ll_sdiv`, a secondary entry at 0x02019b44 inside
  func_02019b34 (integrator: needs a symbol).
- Variadic functions (`push {r0-r3}` prologue) match with hand-written
  va_start (`(char *)&n + 4`) and va_arg (`*(T *)((ap += 4) - 4)`) macros.
  `if ((p = f()) == 0) return;` fixed a param/local register swap.
- Duplicating a shared store into both arms of a diamond stops mwcc
  reloading a global base after it. Using the global directly
  (`data_X.f8`, no local `G *g`) let mwcc pick its own hoisted base and
  fixed a large function's whole register allocation.
- `_ll_sdiv` (s64 `/`) is now named in symbols.txt (label 0x02019b44 inside
  func_02019b34); delinked labels are exported, so a mid-function entry can
  be renamed in symbols.txt directly.
- Secondary entry points (dsd labels inside a function, e.g. the runtime
  division helpers) are named `func_XXXXXXXX` (kind:label) in symbols.txt;
  call them by that name.
- `((volatile T *)o)->flags` inside a static inline BOOL helper stops mwcc
  hoisting or forwarding a flag load (fixed four main functions). A 12-byte
  struct copy gives ldm/stm, an 8-byte one gives two ldr/str.
- `typedef struct { u16 a, b; } Pt; *(Pt *)out = *(Pt *)in;` reproduces
  ldrh/ldrh/strh/strh pair copies. `static inline BOOL f(void) { return call() >= 0; }`
  gives `movge #1; movlt #0; cmp`. A tick-wait comparing saved vs fresh:
  `do { n = tick; } while (saved == n);`.
- `off = n << 5; if (off >= size) return;` (variable on the left) keeps a
  separate `lsl` live while the cmp folds `lsl #5`; `size <= off` folds the
  shift into every use. Chained `o->a = o->b = x` fixes store order.
- Two pool loads of the same address (empty table start/end) need distinct
  pool entries: reference one as `data_before + 4`.
- main 0x02017e1c-0x020197cc is the soft-float runtime (_fadd, _fmul,
  _fdiv, _f2d, _d2f, compares): hand asm (clz, `msr cpsr_f`, folded-shift
  subs). Skip it.
- Fixed-point matrix code: write products in natural order
  (`x*m0 + y*m3 + z*m6` with `(s64)` casts and `>> 12`); a translation add
  needs `(s32)(...)` around the shifted s64 (else `adds`), a negation needs
  an s32 temp (else `rsbs`).
- A pool-loaded literal 0 with no relocation (`ldr r0,=0`) is another
  absolute-symbol case (main's call to func_02041e44).
- `_u32_div_f` (u32 `/` and `%`, quotient r0, remainder r1) is now named
  (was func_02019f48). A u64-returning extern of a div helper reads both.
  MSL-style printf: va_arg is `*(s32 *)((ap += 4) - 4)` on `char *ap`;
  `opt_common_subs off` stops the loop-top `*fmt` reload being CSE'd.
- To stop mwcc folding `sym+0x44` into its own pool entry, take the base as
  `G *g = (G *)(u32)&data_X;` (integer cast) and use `g->field`.
- Hardware bitfield registers: one LSB-first bitfield struct type per
  access width/offset reproduces repeated `lsl/lsr` field reads.
- A pointer reload after a null test (`ldr r2,[r0]; cmp; ldrne r0,[r0]`)
  matched by reading through `((void *volatile *)p)[0]`.
- Soft-double helpers are named: `_dadd` 0x02017b04, `_dmul` 0x02018074,
  `_dsub` 0x0201858c, `_ddiv` 0x0201a144 (confirmed from call sites).
  fdlibm code (acos, atan2, fmod, pow) matches from plain double C with
  `HI(x)`/`LO(x)` macros over the parameter's address; split `a*C1 + b*C2`
  into two statements when operand order is off. An integrator can find
  a runtime name's address from `check` output ("X is not a symbol" plus
  the original `bl` target on that line).
- A local `G *g = &data_X;` placed before an early-return check reproduces
  the ROM's pool load order. Moving a local's assignment point (not its
  declaration) fixed a swap declaration permutations could not.
- OS heap (0x0201a6b8-0x0201afec): a bitfield cleared then ORed in separate
  statements is plain u16 `x &= ~mask; x |= (v & m) << s;`; a volatile
  struct-pointer cast on the clear store stops mwcc merging two adjacent
  bitfield stores.
- A u64 LCG `s = m*s + a; return s >> 32;` matches directly. A 6-store
  zero chain `a = b = c = d = e = f = 0` fixed mov order. `z = 0; x = z + 1;`
  needs `opt_propagation off` to keep `mov r1,#0; add lr,r1,#1`.
- Two pool entries for the same address that mwcc merges into one register
  (func_0201f5bc) is still open.
- Keeping a result in one variable across a fallback
  (`r = f(); if (r == 0) { ...; r = g(); } return r;`) put params in the
  ROM's high registers. Assigning a call result to a named local before
  comparing (`x = f(); if (x != k)`) fixed a cmp operand order.
- `void *p = &glob; ((G *)p)->f` (p reassigned for a second global) fixed
  register choice and stray `mov rX,r4` copies where `G *g` did not.
- More runtime helpers named (confirmed from call sites): `_dgr` 0x02018b64,
  `_deq` 0x02018d3c, `_ll_udiv` 0x02019cf4, `_ull_mod` 0x02019d00 (label).
  `_ll_ufrom_d` is probably 0x02017f6c but unconfirmed. Calling a helper by
  its func_ name only reproduces codegen for plain add/sub/mul/div.
- MSL decimal struct: `{s8 sign; s8 pad; s16 exp; struct { u8 length; u8 text[32]; } sig;}`
  (0x26). Signed `n/2` as `and 0x80000000; add r1,n,r0,lsr#31; asr` comes
  from `(s32)(n + ((n & 0x80000000) >> 31)) >> 1`.
- DISPCNT/BGxCNT init blocks: a local `volatile DC *d = (volatile DC *)0x04000000;`
  per engine block fixed a hoisted-zero register where absolute-address
  macro stores did not. A void function ending in a switch needs `break` in
  every case (no early returns) to get per-case duplicated pops.
- 16-byte table walks: `E *p = &tab.e[i]` gives `add r2,r1,r3,lsl #4`.
- Open: in table-indexing loops the ROM colours the base address register
  below the `mul` result (func_020237fc, func_02023c1c); same root cause.
- Constants mwcc hoists on its own match only as plain literals without
  `opt_propagation off`. Stack-resident handles: take `H *h = (H *)&w` of a
  by-value u32 param inside a static inline lookup.
- `a[i++] = a[i]` reproduces `mul; add i; mla` struct-copy loops.
  func_02017ff8 (int to double) and func_02017f20 (double to int) work as
  plain externs `double f(s32)` / `s32 f(double)` (names unconfirmed).
- A 16-byte struct by value (`typedef struct { u32 h, a, b, c; } Hd; f(Hd s)`)
  reproduces `push {r0-r3}` plus `ldr rX,[sp]` handle reads. Pragmas like
  `opt_strength_reduction off` must sit before the function, not mid-body.
- Big local-struct init blocks: hill-climb shuffling of the store
  statements scored on the diff range took one function from 74 to 0 diffs.
- `_dls` (double <) 0x02018ca0 named. `p[-1] = a; *(p -= 2) = b;` gives
  `strb [p,#-1]; strb [p,#-2]!`. A named `u8 *b = (u8 *)&x;` just before a
  loop hoists the base above the loop guard; inline `&x` does not.
- `opt_propagation off` + `opt_common_subs off` + `opt_lifetimes off`
  together matched a 0x4d8 function (stops `x-0x10-0x14` folding to `-0x24`,
  reloads globals, per-variable registers).
- Dispatcher thunks (`mov r2,r0; ldr r0,[r2,#0xe0]; ...; bx ip`) are
  `return f(self->p + A, self, (u8 *)self + B, msg)`. A final
  `return f() != 0` with the wrong cmov order: write
  `if (f() == 0) return 0; return 1;`. A u16 param read back as a byte
  (`strh r0,[sp]; ldrb`) needs `u16 t = a; *(u8 *)&t`.
- Large matrix/quaternion functions with many stack buffers matched from one
  local struct holding every buffer (u32 arrays for ldm/stm-copied blocks,
  byte arrays for strb loops; no pad for the outgoing 5th-arg slot).
- `if (d != 1 && d != 2 && d == 3)` reproduces
  `cmp 1; cmpne 2; beq; cmp 3; bne`.
- Handle-slot lookup `find(h)` (idx = low 6 bits, stride 0x28, compare w0):
  copy the `static inline` from func_02024344. `match.py check` takes about
  0.25 s; cap brute-force order searches near 300 variants.
- Large functions with params in low regs and locals in r4-r11:
  `#pragma opt_lifetimes off` plus copying params into locals declared in
  the ROM's register order (r4 first) gave an exact 0x600-byte match.
- 64-byte struct returns (`M44 f(...)`) reproduce a hidden r0 return
  pointer. `(float)f() > 0.001f` gives `_fflt` + `_fgr`.
- Blocks of global stores that mwcc schedules differently: a random-swap
  hill climb over the source order of the stores (scored on `!` diff lines)
  found exact matches. Moving a store above the call that produces the next
  value fixed r0/r1 swaps. Write `o->a = (o->a + d) & m; o->b = o->a >> 12;`
  directly instead of through a temp.
- A dead stack store of a call result (`str r0,[sp]`) needs a `volatile`
  local plus a separate temp (`rr = f(); a0 = rr; o->f = rr;`). A local
  struct initialised with `V s = {0, 0, 0, 0};` matched where explicit zero
  stores did not.
- Open: a mul-indexed loop where the ROM keeps `i` in a lower register than
  the mul result (func_02031c98, func_02032bb8); nothing tried fixes it.
- `-x + K` as `rsb; add #K` (no pool load for 0x7fff): split into separate
  statements (`*p = -v; *p += 0xff; *p += 0x7f00;`). A u16 flag read as
  `((u32)h << N) >> 31` gives lsr; plain `(u16 << N) >> 31` gives asr.
- `#pragma opt_propagation off` stops `w - idx` folding to 0 (keeps
  `sub r8,r8,r8`). Pool-init loops: raw `base + off` arithmetic under
  `opt_strength_reduction off` + `opt_common_subs off` gives per-branch
  `mul` and hoisted size registers. An 8-byte copy as s64 gives ldm/stm.
- Dead empty or sum-only loops the ROM keeps need a volatile bound
  (`((volatile O *)o)->h14`) plus the goto-cond form. A chained pointer bump
  matches as `a = p; p += n; b = p; p += n;`.
- `n->x = f(); r = n->x;` instead of `r = f(); n->x = r;` fixed a compare
  register. A function returning an unmodified r1 on its default path takes
  it as an unused 2nd param.
- `#pragma opt_lifetimes off` makes the ROM's spilled locals appear at the
  right slots (`volatile` locals land at the wrong offsets). Two loads from
  one base in reverse order: read through a `volatile` struct pointer.
- Script-command handlers call `func_01ff9218(self, fmt, &a, &b, ...)`;
  locals' stack slots follow declaration order, so swap declarations to fix
  sp offsets. `if (self->f2d8) *(s32 *)0 = 1;` is the
  `mov r1,#0; strne r2,[r1]` assert.
- Open: `add r0,base,#2; ldrb [r0,idx]` for a u8 array at a small offset
  with a variable index (`s->f2[i]`); mwcc emits `add r0,base,idx;
  ldrb [r0,#2]` for every spelling tried (func_020396a4, func_02039838).
- An inlined bool helper emitting `cmp; moveq #1; movne #0; cmp #0`
  (eq-first, unfolded) matched with
  `static inline s32 f(P *p) { return ((volatile P *)p)->b1 == 2; }`.
- A tail call `add r0,r0,#N; bx ip` that leaves r1 untouched while a zero is
  built in r2: the caller passes a hidden 2nd param straight through.
- `__alloca(n)` (`extern void *__alloca(u32)`) gives the dynamic `sub sp` +
  `mov fp,sp` frame. Variadic va_start is
  `ap = (char *)((u32)&fmt & ~3) + 4` (`bic r2,r2,#3`).
- macOS sed: `sed -i -E` treats `-E` as the backup suffix and leaves
  `FILE-E` copies; use `sed -i '' -E`.
- Float `v *= 10.0f` puts the variable in r0 for `_fmul`; `v = c * v` puts
  the constant there. `#pragma opt_common_subs off` removes hoisted
  sign-extensions that turn `smull` into `umull` + `mla`.
- Write `abs` as the inline ternary in the call argument
  (`f(n >= 0 ? n : -n)`); a `static inline` abs helper broke a match.
- `sub r1,ip,#1; mul` / `mvn; mul` negations: `s32 m = -1; x = x * m;` in a
  block under `#pragma opt_propagation off` (plain `-x` folds to rsb).
- Identical branches the ROM keeps (`if (c) {A} else {A}`) survive only as
  `switch (x) { case K1: case K2: A; break; default: A; }`.
- A `for` loop entered with `b cond` that uses `continue`:
  `goto cond; body: ...; next: i++; cond: if (...) goto body;` with
  `goto next` for continue.
- Pragma sweep: try `opt_common_subs off` + `opt_lifetimes off` together
  (with `opt_strength_reduction off` and goto-cond loops). Stack-arg copies
  declared as separate locals in reverse slot order fixed another.
- Soft-float: `(s32)(c ? a : b)` with one cast gives one shared `_ffix`;
  the FX rounding `0.5f + 4096.0f * x` matched. A call whose r0 is a
  leftover zero takes it as a real argument (`f(0)`).
- Rounded FX multiply (`smull; adds #0x800; adc`) needs a helper:
  `static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }`
  called as `fxm(value, scale)`; the same expression inline does not match.
- mwcc evaluates the right operand of `+` first: put calls in separate
  statements (`q = f(c); r = g();`) when the ROM calls them in order.
- `ok = (t < 0xff) ? one : zero;` with `u32 zero; u32 one;` locals under
  `opt_propagation off` gives `movcc r1,r5; movcs r1,r4`.
- For struct fills, a random shuffle of store order scored with a
  difflib-aligned diff (not a `!` count) found the exact order.
- zsh does not word-split `$p`; generate variant files with python.
- Byte-pair stores `add r0,out,k lsl 1; strb [out,k lsl 1]; strb [r0,#1]`:
  index as `((u8 (*)[2])out)[k][0]` / `[1]`, not `out[k*2+1]`.
- `push {r0-r3}` with args 3 and 4 never moved to registers: a by-value
  struct param (`struct {u8 a; u8 b; s16 c;}`) used via `P *q = &pp;`.
- `switch (v) { default: o->f = 1; break; case 0: o->f = 0; }` fixed an
  `add`-before-`moveq` order on a bool store. A sub-struct pointer
  (`T *t = &o->t`) assigned after the first load fixed `add r0,#0x318`
  placement.
- Loop vars compared unsigned (`bcc`) need u32. A nested inner
  `switch (t)` for a sub-chain of cases reproduced cmp/beq/moveq shapes
  that goto/if chains did not. `f(*out = g(), a, c, 0)` reproduces a store
  scheduled after the argument setup.
- `if (c == 0) { call path } else { load fields }` vs the `!=` form decides
  register colouring; try both arm orders.
- Store of a param into a 1-bit bitfield: declare the param `u8`; u32/s32
  add an extra `and`. Bit test `lsl #(31-N); lsrs #31` is bit N.
- GX writes are `*(vu32 *)ADDR = v`; a `static inline` helper with s16
  params matched a 3-store GX group.
- Open: a pool-loaded constant with no relocation (`ldr r0,=0xd`) where
  mwcc emits `mov r0,#13` (func_020574dc); needs an absolute symbol.
- An unprototyped `extern void f();` lets a call leave a leftover r1/r2
  argument untouched. `buf[n++] = v` with `u8 n` matched a compaction loop.
- `d * 2` instead of `d << 1` removed a hoisted ldrb; `w / 2` on a u16 gives
  lsr. Range test on one index:
  `if (i != 3 && i != 4 && i != 5) goto go; return; go:`.
- Spill slot order: use a separate variable set per block and order their
  declarations.
- `#pragma opt_loop_invariants off` stops mwcc hoisting `e + x*4` out of a
  loop. Typed 2D tables (`e->tab[w][j]`) fixed hoist order where raw row
  pointers did not. A dead `p = 0;` before `goto exit` keeps the ROM's
  `blt body; b exit` loop tail.
- `c ? 0 : (A, 1)` (comma operand) gave eq-first conditional moves.
- A stack flag below a small array: put both in one local struct, flag
  first.
- A lone `bx lr` symbol after a function ending in an unconditional `b` is
  that function's unreachable epilogue; `find_fragments.py --merge` folds it.
- A loop test re-reading a field the body just stored needs a
  `((volatile T *)o)->f` read in the test.
- A ne-first final bool return:
  `switch (f()) { default: return 0; case 0: return 1; }`; eq-first:
  `static inline BOOL z(a) { return f(a, 6) == 0; }`.
- A u8 stack arg passed on to a callee: declare the callee's param u8 so
  mwcc does not cache it in a callee-saved register.
- A block-local load pair `{ u16 a = o->h30; u16 b = o->h32; e->h14 = a;
  e->h16 = b; }` fixed a store/load interleave nothing else did.
- Open: a loop-init `mov rI,#0` that the ROM schedules before an lsl/orr
  and mwcc after it (func_0205848c, func_020585b4, func_020594dc; 2 diffs
  each).
- Float tables at 0x90/0x94/0x98: point into them as `float (*q)[4]`. An
  extra loop's counter matched only when it reused an existing variable.
  `if (c) { A; return 1; } return 0;` fixed an out-of-line return block.
- `t->f14 = c ? (void *)fnA : (void *)fnB;` fixed callee-saved register
  order where if/else did not. A nested float conditional with one shared
  `_ffix`: assign a `float v` in both arms, then `(s32)v` after the join.
- Two u8 out-params on the stack whose sp offsets will not follow
  declaration order: use `u8 pr[2]` and pass `&pr[1], &pr[0]`.
- Jump-table switch: write case bodies in the ROM's body order, not table
  index order.
- A hidden 0 in r1 before the first call means the callee takes a
  trailing 0 arg (`f(b, 0)`). Narrowing param types (u16/u8) changes how
  stack-passed args are loaded.
- A bool helper `static inline chk(id) { return (f(id, 8) & M) != 0; }`
  reproduced `tst; movne 1; moveq 0; cmp 0`; read through a `volatile`
  pointer when the flag test folds otherwise.
- A 4-byte struct copy (`p[1] = p[0]`, `struct {u8 a,b,c,d;}`) fixed byte
  load/store scheduling.
- Pointer-typed locals (`void *s4`, `void **tab`) fixed a
  `cmpne r0,r1` vs `cmpne r1,r0` operand order that integer types could not.
- `cmp 1; cmpne 2; bne` needs `if (r != 1 && r != 2) goto no;`;
  `r == 1 || r == 2` becomes a sub/cmp range test.
- A pool constant with no relocation that is an address can be written as
  `*(u32 *)0x027ffc3c`. `#pragma opt_common_subs off` took one spill-heavy
  function from 317 diffs to 10.
- `if (c < 0xff)` flag shapes (`cmp; movcc 1; movcs 0; cmp 0`):
  `switch (c < 0xff) { case 0: return; }` or
  `switch (c < 0xff) { default: A; break; case 0: B; break; }`.
- A callee arg left in r0 after a null test is the tested value itself
  (`p = a->f; if (!p) return; g(p, ...)`).
- `if (flag) *out = 0x1f; else *out = 0;` (not a ternary) let the ROM reuse
  the first-param register. A loop back to the function entry is
  `top: ... goto top;`.
- `func_020672ec()` returns the main game-state struct: f3dd0 (s32),
  f9db8 (u8 area), a vtable pointer at 0xc90c (fn at +0xc is the wait
  callback `f(1)`), f940 (s32 *). `add rX,#0xc000; ldr [rX,#0x90c]` is the
  field at 0xc90c. Wrappers around `func_020672ec() + 0x1b8 + 0x9c00`
  match with the call written out each time (no cached base).
- Script-command handlers are `s32 f(S *s)`: they call
  `func_01ff9218(s, fmt, &a, ...)`, store into `s->f208` and return 2.
- A callee param declared u32 instead of u16 removes an lsl/lsr truncation
  at the call; swapping an extern's trailing param order fixes the order
  of two stack args.
- Sparse switch whose decision tree splits at a different pivot than mwcc
  picks: write the dispatch as explicit gotos in the ROM's compare order
  (`if (c > 12) goto A; if (c >= 12) goto L6; ...`), keep each leaf test
  as a tiny `switch (c) { case K: goto L; }` (a plain `if (c == K) goto`
  flips beq/bne), and put the case bodies in labelled blocks ending in
  `goto Lend` (func_0206a5c4 and neighbours).
- A callee called with different arg counts at different sites needs an
  old-style `extern s32 f();`. An s16 callee param fed `r >> 12` gives one
  lsl/asr pair; do not cast again.
- A two-case `switch (a) { case 0: ...; case 4: ...; }` avoids the
  if-conversion (ldrcc/strcc) that an if/else on the same test produces.
- Two spellings of the same address (`p = (E *)((u8 *)e + off)` and
  `*(s32 *)((u8 *)e + 8 + off)`) keep mwcc from CSEing them. Every loop
  entered with `b cond` needs the goto form, including inner search loops.
- A redundant `if (m == 0) return -1;` after an inner loop keeps a variable
  live and fixed a register-sharing mismatch. A thunk `mov r2,#K; bx` is a
  tail call with a constant trailing arg.
- `python3 tools/match.py score FUNC [variant.c]` prints one number: the
  instructions that differ after aligning both listings (0 = MATCH, 99999 =
  compile error). Use it to rank variants in declaration/statement-order
  searches instead of writing a scorer or counting `!` lines.
- Big drivers: locals the ROM keeps at consecutive sp slots (flag words,
  counters) go in one local struct in slot order; other address-taken
  stack objects work better as separate locals declared in reverse memory
  order. In goto loops `if (c) a = x; else a = y;` fixed a cmov schedule
  that the ternary did not.
- A stack s8 param the ROM loads with ldrsb: declare `s32 p` and read
  `*(s8 *)&p`.
- A switch biased by sub immediates (`sub #0x36; sub #0x300`): use the full
  constants as case labels with the raw u16 as the switch expression.
- Params the ROM spills at entry and reloads at each use: `volatile` local
  copies assigned in slot order, plus plain temps at the use sites.
- `id = f(x, 2) & 0xff; g(p, id, 0, 0);` with `u32 id` (not a u8 cast)
  matched a masked byte arg. s16 callee params drop the caller's lsl/asr:
  declare them s32 and cast `(s16)x` at the call when the ROM extends.
- Soft-float values the ROM keeps in stack memory: declare them as small
  structs (`V4 sa, sb;`), and factor a repeated rounding block into one
  `static inline` helper.
- `(a << 8) | (b << 28)` gives `lsl b; orr a<<8` (right operand first).
- A u16 stack arg at a big offset shows as `add r0,sp,#0xf8; ldrh [r0,#0x14]`
  (ldrh offsets cap at 0xff); it is a plain param. `func_02019d3c` is
  `_s32_div_f` (signed `%`).
- `static inline BOOL eq(u32 x, u32 y)` called as `eq(x.f, a)` flips a cmp
  operand order. A global pointer loaded into r4 before the first call
  needs `G *g = &sym;` declared first.
- Try reusing a param as the result/temp variable before permuting
  declarations; it fixes param register rotations. A callee-pointer param
  called in a loop must be called directly, not copied to a local.
- `if (x < n) return 0; return 1;` gave movcc-then-movcs where
  `return x >= n` did not. `if (a || b) return;` avoids predicated early
  returns. `u8 i = r4 - 1; ... i * 4` gives `and #0xff; lsl #2`.
- Open: absolute pool constants with no relocation (`ldr r0,=0xb`, `=0xd`)
  passed to func_02041dd0/func_02041e44/func_02041e74; mwcc emits `mov`.
  Several drafts are blocked only by this (func_0208a94c, func_0208aac4,
  func_020574dc). Two pool entries for one data symbol that mwcc merges
  (data_0211c9a8 in func_02084284, func_02084560) are also open.
- Absolute pool constants (SOLVED): when the ROM loads a bare constant from
  the literal pool with no relocation (`ldr r0,=0xb` where mwcc would emit
  `mov r0,#11`), declare `extern char abs_0000000b[];` (8 hex digits, the
  exact word) and pass `(s32)abs_0000000b`. mwcc emits the pool load;
  `match.py check` accepts the relocation when the original word equals the
  value, and the build defines the symbol in the LCF (tools/lcf_abs.py).
  Example: src/main/func_0208aac4.c.
- Signed 1-bit bitfield getters (`lsl; asr #31`) need `s32 f:1`; setters
  match with `u32 f:1`. `(e->f4 & 0x80000000) == 0` gives `tst`; `>= 0`
  gives `cmp`.
- `mov r0,#K` shared by a store and a following call means the callee takes
  K as an arg. A 1-bit bitfield written through a global extern struct must
  be declared in that extern struct (a `G *g` local folds the offset).
- An s16 min value kept in a callee-saved register: declare `s16 mn` and
  write `mn -= 0x40`. `#pragma opt_loop_invariants off` + `opt_lifetimes
  off` took a 0x300 function from 126 diffs to 0.
- `switch (r) { default: A; break; case 2: case 7: B; }` gives the ROM's
  test-then-fallthrough block order.
- A stack param the ROM reloads after a call: read it through
  `*(volatile s16 *)&d`.
- Big state-machine switch functions: try `#pragma opt_lifetimes off` (+
  `opt_propagation off`) on the whole file first; it took two functions
  from 61 diffs to 0.
- A ctor that ends with the callee result still in r0 returns it.
- An if/else that stores one variable in both arms where the ROM keeps
  separate stores: `if (c) { x = A; return; } x = B; return;`.
- A nested inner switch ending in `break` (shared epilogue) while the outer
  cases `return`. `switch (f()) { case 0: ...; case 0xe: ...; }` gives
  `cmp 0; beq; cmp 0xe; beq; ret` where if/else does not.
- A big goto loop indexing a data table: `#pragma opt_strength_reduction
  off` (stops the table address being hoisted and spilled).
- ROM bugs are reproduced literally (func_02094ca0 writes through the loop
  pointer, not the returned object); do not "fix" the source.
- A result that must stay in the callee-saved web: `opt_lifetimes off`
  with `r = 2; ...; return r;` in every branch.
- Reassigning a u32 param (`p = ((u8 *)p)[2]`) reproduces the ROM reusing
  the incoming param register. `if (c != 0) { body; return X; } return K;`
  avoids a predicated early return.
- Script handlers `s32 f(u8 *self, u8 *cmd)` with operands at cmd[2..]
  match directly. `u8 i; i++` avoids `& 0xff` and the fold of i = 0.
- Two loops sharing the ROM's index register but with different counter
  registers: give each loop its own counter, reuse one index variable.
- A local 3-word zero-init that hoists the zero register too early:
  `s32 *p = (s32 *)&z; p[0] = 0; p[1] = 0; p[2] = 0;`.
- `if (a < 0 || b < 0) {A} else {B}` gives `cmp; cmpge; bge B`.
- One variable for a value that is 0 on one path and a call result on
  another: `v = 0; if (c) { v = f(); ... } g((u16)(v | 0xf000));`.
- `u32 r = 0; switch (...) { case K: r = ...; break; } return r;` hoists
  `mov r0,#0` above the jump table. NDS BGxCNT/DISPCNT setup matches as
  separate `*(vu32 *)R = (*(vu32 *)R & mask) | v;` statements.
- Two pool entries for one data symbol (SOLVED in func_020ab68c): reference
  the second use through a neighbouring symbol plus an offset, e.g.
  `data_0211d2b4 - 8` for data_0211d2ac. mwcc keeps them as separate pool
  words; the relocation resolves to the same address.
- A callee return type s32 vs u32 flips a following switch between
  `bgt/bge` and `bhi/bcs`.
- For if/else that differs only in branch direction (bgt vs ble), swap
  the arms and invert the condition.
- A pool load before zero copies (`ldr lr,=sym` before `mov ip,r4`):
  declare `G *g = &sym; s32 i = 0; s32 z1 = 0;` in that order. An
  out-of-line `mov r0,r3; b top` tail is
  `if (c == 0 || c->count == 0) { ...; return n; } n = c; goto top;`.
- `data_0213050c` is a G* with stride-0x520 entries at +0x4778 and
  stride-0x2f4 entries at +0x90 (func_020a5524, func_020a5bb4). Unused 5th/
  6th stack args show up as stack offsets 4 higher than expected; add dummy
  params.
- A stray `ldr base` before a global load: declare the global as an array
  (`extern s32 data_X[]`, index it). `func_020b4e18` is the
  (obj, mask-index) flag getter.
- Open: a hoisted `mov rX,#stride` the ROM schedules before
  `add rB,rP,#K` with pointer and stride in different registers
  (func_020ad82c, func_020ad8fc, func_020ad9e4, func_020ade84).
- A switch on 0x4000xxxx/0x8000xxxx/0xc000xxxx constants needs a signed
  s32 switch variable. Soft-float int->float math reproduces from plain C
  (`_fflt/_fdiv/_fmul/_fsub/_ffix`).
- Open, do not spend long on it: the alloc-wrapper call
  `func_0201f134(5, abs(n), 4, n >= 0)` where the ROM emits `movmi #0`
  before `movpl #1` (or `movlt/movge`). Every compiler version in
  tools/bin/mwccarm and ~35 spellings (ternaries, if/else, switch, inline
  helpers, `> -1`, `0 <= x`, sign-bit masks) give `#1` first; the best stays
  at 2 diffs. Leave such drafts unregistered and move on.
- `x = c ? t->h4 : (u16)0` into a u16 local avoids an lsl/lsr truncation
  that a plain 0 produced.
- Under `opt_lifetimes off`, a temp declared inside a block
  (`{ s32 xx = base + i; ... }`) gets a scratch register like the ROM.
  `(u8)(i + 253) <= 1` gives `add #0xfd; and #255` where `(u8)(i - 3)`
  folds to `sub`.
- Giant jump-table switches match straight when the case bodies are
  emitted in ROM address order (script it). `push {r0-r3}` with a callee
  getting `&param`: a param whose address is taken.
- Splitting `v = (h * n) / 100` into `t = h; t = t * n; v = t / 100` fixed
  an ip/r3 swap. `((volatile El *)e)->f29 = 0` stops adjacent bitfield-store
  merging.
- A local pointer to a global declared inside the block that uses it
  (`{ Z *g = &data_X; ... }`) puts the base in r1 and the value in r0.
  `(u32)i * 0x30` as the index stops mwcc CSEing a repeated mul.
- `n + f()` where f returns `void *` gives `add rX, r0, rN`; `f() + n` on
  u32 does not. `%` on u32 calls func_02019f48 (`_u32_div_f`, remainder in
  r1).
- Stack args on top of an in-register param: `opt_propagation off` +
  `opt_lifetimes off` with locals declared in ascending target-register
  order (including a hoisted `&tmp` local).
- A huge offset kept in a register (`add r6,r5,#0x198; str [r6,#0x410]`)
  means a nested struct at s+0x198: declare it there and use `&s->sub`.
  A struct reached via `add rX,base,#0x11000; ldr [rX,#8]` needs padding to
  0x11000 in its declaration, not a cast.
- A single-case `switch (x) { case 0: ...; return 1; default: return 0; }`
  stops mwcc if-converting an early return.
- `p = f() + A; q = p + B;` keeps two separate adds where `f() + A + B`
  folds them.
- `s->f *= -1` gives `mvn; mul`. A switch listing `case 1: case 2:` before
  `case 0:` gives `ands; beq; cmp 1; cmpne 2`.
- `g->e[(u32)i]` turns smlabb into mla for an s16 loop variable.
- An s16 local used as a multiplier gives smulbb. `u8 f:1` bitfields read
  with ldrb; `u32 f:1` uses a 4-byte ldr and shifts later offsets.
- A u16 counter stored in an array and used as its own index
  (`t[t[0x400]++] = v` on a `u16 *`) gives `ldrh; mov r0,r1; add r1,#1;
  strh`. For declaration-order searches, split multi-variable declaration
  lines first and match only type-led lines.
- An anonymous union `{ s16 h[7]; u16 u[7]; }` over a stack buffer gives
  both ldrsh and ldrh reads of one slot. For a big repeated block, a macro
  with `XCAT(label, __LINE__)` loop labels matched where a `static inline`
  hoisted a bound reload.
- If a draft is byte-identical but `check` reports "original relocates to
  X, we don't" style problems at `bl` sites, dsd may have missed relocations
  (seen after a literal pool in the middle of a function). Report the
  addresses and targets; the integrator adds them to relocs.txt.
- A pair buffer as `Pr buf[N]` with `Pr *q = &buf[j]` and field compares
  gives ldrbeq/cmpeq without hoisting. A 2-byte copy as
  `*(Pr *)(e + 4) = *(Pr *)q` reproduces ldrb/ldrb/strb/strb pairing.
- Thunks with `and r0,r0,#0xff` before `bx`: declare the param u32 and
  write the mask in the call.
- Stack layout: arrays of at most 64 bytes go lowest, in reverse
  declaration order; arrays over 64 bytes go above them.
- Mask locals hoisted out of a loop follow declaration order; inline
  `(m & 4)` hoists in use order. If the ROM hoists in reverse use order,
  use explicit mask locals. `arr[n++] = t` fixed an add/and order that
  `k = n + 1; arr[k] = t; n = k;` did not.
- A bitfield getter the ROM compiles to a real branch needs
  `if (c) x = c->f; else x = 0;` (a ternary or inline helper predicates).
- `n >= 0 ? n : -n` gives movpl before rsbmi; `n < 0 ? -n : n` gives the
  reverse. A fall-through `case 8: x |= 1; case 7:` fixes duplicated
  switch bodies.
- `v == 0 || v == 5 || v == 6` emitted as cmp/cmpne/cmpne needs nested ifs:
  `if (s != 0) { if (s != 5) { if (s != 6) goto go; } } return; go:;`
  (`||` and switch both merge 5..6 into a range test).
- Few-instruction drafts: sweep single and paired `#pragma opt_*` off
  (common_subs, loop_invariants, propagation, lifetimes, strength_reduction)
  before anything else. A local used in a compare may need s32 not u32.
- A skipped call arg that leaves r1 untouched: pass an uninitialised local
  (`u32 u; f(0, u, p, d);`).
- `switch (f()) { case 0: goto fail; } goto next;` matches `beq fail; b next`
  polarity. `switch (type) { case K: cnt += f(); break; default: cnt += 1; }`
  stops mwcc predicating the else arm.
- `b = 0; if (c) { r = call(); if (r != 0) b = 1; } if (b != 0)` with a
  separate `r` keeps a non-threaded `cmp rb,#0`.
- Byte flag ops on a plain u8 (`p->f &= ~3; p->f |= 1;`) match bic/orr
  shapes better than 1-bit bitfields in some functions.
- `(s16)(w >> 1)` on a u32 gives `lsl #15; asr #16`; write the s16 store as
  `r5 = w >> 1`. Two same-type loads swapped in the ROM: swap the source
  statement order, not the index expression.
- `p->b17 = v; if (p->b17 < K)` gives `and r1,r0; strb r0; cmp r1` (store
  forwarding). `(s8)(u8)(x + 2)` gives `and #255` before sign extension.
- A float constant used for both a compare and a store needs a `float lim`
  local declared after the first call; use `+=` so `_fadd` operand order
  matches. `d *= -1` on an s16 under `opt_lifetimes off` gives mvn+smulbb.
- `mov r1,r3; add r1,r1,#1; strh` is `e->c++` on an s16 field (not
  `e->c = e->c + 1`). A loop `lsl r1,i,#1; mov r0,#12; mul` needs
  `k = i << 1;` as its own statement under `opt_strength_reduction off` +
  `opt_propagation off`. `c / x` puts the float constant in r0 for `_fdiv`;
  `ldr r0,=const; bl _fmul` is `100.0f * x`.
- Write a hoisted base inline in the loop (`(u8 *)t + 0x1c + off`) instead
  of a named local before the loop; mwcc hoists it itself with the ROM's
  init order. Put a call result used as an argument in its own statement
  first when the ROM calls it before the other argument loads.
- `cmp 2; popne; ldr; cmp` chains in a void function:
  `switch (f()) { default: return; case 2: break; }` then the rest
  (`||` gives a predicated ldreq form).
- First step on any near-miss: a pragma-subset sweep (every combination of
  up to 3 of opt_lifetimes / propagation / common_subs / loop_invariants /
  strength_reduction off), scored with `match.py score`. It took 6
  functions in one batch from 30+ diffs to 0.
- Typed struct with s16 arrays (`a->C[i]`) gives `add base,idx lsl 1;
  add #0x400; ldrsh [..,#0x28]` where raw offset macros do not.
- Shift-only bitfield tests (`lsl N; lsr M`) are `u8 lo:4; u8 f:3` structs.
  Assigning a loop base pointer inside the loop body (after the label)
  matched where assigning it before the loop did not.
- Soft-float unsigned conversions are now named: `_ffltu` (u32 to float,
  0x020195a4) and `_ffixu` (float to u32, 0x0201951c); plain C casts work.
- Loop-init order diffs (`mov rI,#0` after `add rP,sp,#4`): assign the loop
  base pointer inside the loop body after the label, or permute the init
  statements under `opt_propagation off`.
- A shared `bl; pop` tail in the ROM: hold the differing argument in a
  local and make one call after the if/else.
- `match.py add` takes one function name per call.
- A callee called right after a test with no `mov r0` (r0 still holds the
  tested byte): an unprototyped `extern s32 f();` called with no args.
  A message-handler default ending in `add sp; pop` returns the callee's
  result (`return f(o, 0)`); other cases break to a shared `return 0`.
- A 12-byte struct by value (`typedef struct {s32 x,y,z;} Vec;
  f(Vec a, Vec b)`) reproduces split r0-r2 / r3+stack args and a
  `push {r0-r3}` prologue.
- `cmp 2; cmpne 3; bne`: `switch (v) { case 2: case 3: return A; }
  return B;`. Mixed signed/unsigned 1-bit flag access: read through
  `s32 b:1`, set through a `u32 b0:1` struct cast, and use
  `*(u32 *)&fl |= N` for single orr/bic.
- A value read before a call and reused after it forces a callee-saved
  copy; put the read and each call in separate statements in ROM order.
- A param the ROM keeps in r4 ahead of the locals: copy it into a local
  declared first (`s32 a = a0;`) under `opt_lifetimes off` +
  `opt_common_subs off`; it works when the copy is reassigned later.
- A void-looking function whose early-out returns a stale r0 (`popeq` with
  no `mov r0`) returns a pointer: declare the param type and `return o`.
- Open: the ROM gives the earlier-defined local or param the lower
  callee-saved register (id=r4, i=r6) where mwcc gives the reverse;
  declaration permutations do not close it (func_020fdb9c, func_020fe260,
  func_020fdfdc, func_020fd948).
- 3-way bool return `cmp 2; cmpne 3; cmpne 4; moveq 1; movne 0`:
  `if (v != 2 && v != 3 && v != 4) goto no; return 1; no: return 0;`.
- `f *= c ? 0.8f : 1.0f; x = (float)h; x *= f; return (u32)x;` fixed
  `_fmul` operand order where `(float)h * f` did not.
- `0x2aaaaaab` multiply is `/6`; `0xaaaaaaab` is u32 `/3`. A `data_X` read as
  `ldr rN,=X; ldr [rN,#0xc]` is a struct, not a pointer.
- A test that uses an old value after the variable is reassigned needs two
  variables (one for the test, one for the value).
- Pool loads of a const and a data address in swapped registers before a
  call: the callee takes the const as a hidden arg (`f(4, 0x10a00)`).
- `if (++g.b1c > 1)` gives `strb` unmasked then `and; cmp`. A range test
  `id + 0xfe55` split as `w = id; w += 0x55; w += 0xfe00` gives add/add.
- 64-bit tick math matches from plain u64 C (`u64 f()` extern for r0:r1,
  `(u64)((s64)n * K) >> 6`).
- Global struct padding must put every field at its exact ROM offset; a
  one-field-off diff pattern means the padding count is wrong.
- Do not run a full permutation over 8+ declarations (40320 variants);
  sample a few hundred or move one line at a time.
- Read a field into a local before comparing (`w = e->ids[j]; if (w == id)`)
  to fix a cmp operand order. `f(g(a, b), c)` vs separate statements decides
  which call is emitted first.
- A large frame holding two outgoing blocks plus a 5th-arg slot (callers of
  func_020b1cfc): one local struct `{S s; u32 x; S *p; u32 y;}` with `&w.x`
  as arg 4.
- Large state machines: one local struct holding every stack object, goto
  loops, `opt_lifetimes off` + `opt_common_subs off`, then a shuffle of
  adjacent stores scored with `match.py score`.
- `cmp; moveq 1; movne r0,r4` flag ladders: `fl = (x == 0) ? 1 : r;` with r
  a live zero-valued variable.
- `s32 v; v = f(); v = (s16)v;` gives one lsl/asr and `smulbb` on
  `(s16)v * K`. Calls with stack args scheduled differently: mix
  `v = (s16)f(); g(v, ...)` for one call with a block-local
  `{ s32 t = f(); g((s16)t, ...); }` for another.
- Near-miss drafts often carry a leftover `volatile` from an earlier
  attempt; removing them one at a time fixed scheduling diffs in four
  functions (stack-param unions, a 64-bit MMIO store). Try that before
  permuting. `ldr r0,=0` with no relocation as a call arg is
  `(void *)abs_00000000`.
- Declaring a global as `extern u32 g[]` and indexing it (`g[2]`, `g[0x7d]`)
  fixed pool and register order where a padded struct did not. A
  `->e[idx]` read through `extern TT *g` loads the index before the pointer.
- Second-pass finding: the pragma-subset sweep rarely helps drafts already
  within a few diffs; wins came from reading the asm for a pass-through arg
  (`f(z + x, k, x)` with `u32 z = 0` under `opt_propagation off`) or a
  store/reload order (`o[0] = f(); a = o[0]; if (a == -1)`).
- Open: a large constant or global address the ROM loads into r1/r2 where
  mwcc uses r0 (`ldr r1,=0x32e8; cmp rN,r1`), in func_020850f8,
  func_02085258, func_02085498, func_02083470, func_020a4b40.
- To keep `sym + 0x3f80` out of the literal pool: `u32 b = (u32)data_X;` as
  its own statement, then add the offset. A register swap inside a big
  expression: give the first loaded operand its own temp.
- Returning a 16-byte struct by value (`typedef struct {s32 v[4];} V4;
  V4 f(O *, s32)`) reproduces a hidden r0 return pointer plus ldm/stm.
  A table at `0x8000 + 0x3a0` needs two separate pointer adds; a plain
  field at 0x83a0 gives `0x8300 + #0xa0`.
- Double `!=` calls `_dneq` (0x02018dc8, named now).
- SOLVED: the `n >= 0` flag next to `abs(n)` (calls to the alloc wrapper
  func_0201f134; ROM emits `movmi/movlt #0` before `movpl/movge #1`):
  `m = n; f = n < 0 ? 0 : (m = n, 1); if (m < 0) m = -m;`
  then pass `m` and `f`. When m is the same variable as n, write `sz = sz`
  inside the comma. Matched func_0201fe48, func_0201f6a8, func_0201db30.
- Two pool entries for one bss symbol: reference the second through another
  bss array plus offset (`extern u8 data_02126e30[]; data_02126e30 + 0x804`).
- A store-order hill climb needs a size-mismatch penalty, or dead-store
  elimination makes shorter wrong code score well.
- Run pragma sweeps that KEEP the draft's existing pragmas and combine them
  with declaration moves; stripping existing pragmas missed a match.
  `if (a - b == 0) return 0;` gives `subs; moveq`.
- Loop-init `mov rI,#0` order (partly solved): re-assign the loop's base
  pointers after the loop label (`lb: q0 = ...;`) or assign a skip pointer in
  the loop test (`if (arr[i] != (s = skip))`). Fixed func_0205f450-style
  diffs.
- A local `S *s = (S *)(o + 0x2000)` that misallocates: type the param as a
  struct with a pad array up to the field instead.
- abs-flag recipe details: it only flips the movmi/movpl order when every
  later use of n (the next callee's size arg, stored values) is written as
  m. When the ROM re-tests `cmp rN,#0; movge; rsblt`, write the abs as the
  ternary `m >= 0 ? m : -m` (the if form gives `mov r1,rN; cmp r1`). Use a
  separate `m = n` local; `sz = sz` inside the comma did not always work.
- A pointer-to-stack-struct copy (`ldm` then three `str`): load in the
  order mwcc picks, e.g. `a = p->x; c = p->z; b = p->y;` then store x/y/z
  (found by permutation search). Integer math emitted as umull+mla inside
  loops: `opt_loop_invariants off` + `opt_common_subs off`.
- Signed `x / 4096` (not `x >> 12`) when the ROM has
  `asr #11; add r0,r1,r0,lsr #20; asr #12`. `(py / 4096) + m->b` vs
  `m->b + (py / 4096)` decides a mul/register order.
- Mid-miss drafts (batch 332): a pragma-subset sweep often closes the last
  diffs on its own (`opt_loop_invariants off`, or `opt_lifetimes off` plus
  `opt_common_subs off`). After that, a random-swap hill climb over statement
  chunks scored with `match.py score`, with a +30 penalty when `check`
  reports a size mismatch, found the rest.
- Scheduling-only diffs (batch 329): try narrow types per local before
  reordering. `u8 x = b3 & 0xf` for nibble args, `u8 c = (b5>>1)&0x1f; u8 d
  = b5&1;` before a call, and similar per-variable u8/u16/u32/s32 searches
  scored with `match.py score` fixed four functions. Flag args written
  `(b >> k & 1) ? 1 : 0` instead of `!= 0` reproduced right-to-left flag
  evaluation; swapping if/else arms changes which arm mwcc predicates.
- Batch 333: a bare `popeq` that returns an unmodified r0 from a search loop
  means the function returns the pointer, not the index. A real `/` (`sum =
  sum / cnt`) gives a different register web than calling `_s32_div_f`
  directly. `f = g() == K ? 0 : (f = 0, 1);` plus file-level `#pragma
  opt_propagation off` matched a `moveq/movne` order.
- Permuter wins on near misses (cleaned up by hand): a constant held in a
  temp (`one = 1; i = one; ... return one;`, `six = 6; n = six;`), a call
  result stored in a temp before the compare, `r4 = t = 1;` to reuse a
  register, a self-assignment `b = b;` after a loop, an `int` return type on a
  function with no return statement, an extern declared `u8` instead of
  `u32` (the caller then skips an `and #0xff`), and `if (p) return 0; else
  return 0;`. Confirm each output with
  `match.py check` before porting it.
- Batch 335: for store sequences under `opt_propagation off`, hold each
  constant in its own local (`z = 0; two = 2; three = 3; v = 0x90;`) and
  search over declaration order and where each assignment sits among the
  stores; that fixed a register choice no pragma did.
- Batch 338: a `void f(void)` whose first pool load lands in r1/r2 instead
  of r0/r1 takes a hidden pass-through arg (`void f(s32 a) { g(a); ... }`).
  Write every store through one pointer (`u16 *p = map + idx; p[0] = ...;
  p[32] = ...;`) rather than mixing `map[idx]` with `p[32]`. A scripted
  32-combo pragma sweep costs about a minute per function and settled four
  of seven matches.
- Batch 337: a register that holds a just-loaded value at a call
  (`ldr r1,[r0,#36]; cmp r1; bl`) means the callee takes it as an argument;
  an r1 left over from the caller and tested before a `bl` is `f(p, a)`.
  Declaring all locals up front, then running a random declaration-order x
  pragma-pair search, matched three functions; reusing one loop counter for
  two loops and copying params into fresh locals were part of two of them.
  Reading a global into a local before `a - *p` flipped load and register
  order. On big functions `score` and `check`'s unit count can disagree;
  rank by both.
- Batch 331: a callee result still in r0 across trailing stores means the
  function returns it (`s32 r = f(v); store; return r;`). Mul-indexed loops
  with a base/mul register swap matched with repeated `tab[i].x` instead of
  a local pointer, plus pragma subsets of size up to 3 (propagation +
  lifetimes/loop_invariants). Pool-load order diffs matched by taking both
  addresses into locals first (`s = &data_A; pp = &data_B; a = s->f; *pp =
  q;`) with propagation and common_subs off.
- Batch 334: a named hoisted-base local (`k = self + 0x11000`) can take the
  wrong colour; writing `self + 0x11008` inline at each use fixed it. A flag
  the ROM keeps in r0 matched when each arm stored straight into the struct
  (`s->f = 0;` / `s->f = 1;`) instead of through a shared local.
- Batch 313: `if (flag) ...; i = 0; goto cond;` keeps mwcc from turning the
  if-block into a branch over the loop setup. A `u8 r` temp before an add
  fixed one function. On these near misses the pragma sweep helped none of
  14; reading the asm (hidden args, assignments moved after loop labels) did.
- Batch 311: `u32 a = f(..) & 0xff;` initialised at the declaration fixed a
  u8 local coloured in swapped callee-saved registers; u8 locals and u8
  stack-arg params fixed two scheduling diffs. When `t = a + b` comes out
  with operands swapped, accumulate into the other operand (`w += t; base +=
  w / 10;`). Open: sort comparators that load `*a` first by ldrh but `*b`
  first by ldrb (func_020c0450 family); mwcc ties the two orders together.
- Batch 339: `*(s8 *)(p + 0xb9) = -1` emits `mvn`; a u8 store emits `mov
  #255`. Block-local temps fix an `add rA,rB` operand order: `{ s32 q =
  p[off]; q = q + add; p[off] = q; }`. Using a global pointer inline instead
  of a local copy can swap callee-saved order.
- Batch 343: a dummy `else { r = r; }` on a `for (;;)` break test flips
  `beq top; b out` into `bne out; b top`. Constant arg order (`mov r2,#3`
  before `mov r1,#13`): `{ s32 a3 = 3; f(p, 0xd, a3, 0xc, 1); }` under
  `opt_propagation off`. `ok = 0; if (c1) ok = (c2 == K); if (ok)` keeps the
  `mov r1,#0; moveq r1,#1; cmp` shape, and `switch (x & 3) { case 1: ... }`
  stops a predicated `ldrbeq`.
- Batch 340: hoisting block locals to function level and shuffling their
  declaration order under `opt_lifetimes off` + `opt_propagation off` took
  two digit-drawing loops from 10-20 diffs to 0. The "hoisted mov stride"
  loop-init pattern matched once with the loop base re-assigned after the
  label plus `opt_loop_invariants off` + `opt_strength_reduction off`
  (func_ov006_02132fc0); try that pair before calling it open.
- Batch 315 (12 of 15 near misses matched): a `blt body; b done` loop tail
  takes a dead `o = 0;` before `goto done`. `*(s8 *)(q + 0x74 + i)` gives
  `add r0,q,i` operand order. A cmov-order flag arg: `{ u32 fl; void *o =
  f1(); switch (x) { default: fl = 0; break; case 0: fl = 1; } f2(o, fl); }`
  with f1's result in its own local. Each `score` call is about 0.2 s, so
  declaration-form x pragma-subset sweeps are cheap.
- Batch 317: a flag from a signed 1-bit bitfield (`f10 ? 0 : 1`) passed to a
  call matched as `switch (self->f10) { default: fl = 0; break; case 0: fl =
  1; }` with the other computed arg (`sz = mode == 3 ? 0x18 : 0xc`) first.
  Open: `return f() != 0` / `v = f() != 1` where the ROM has moveq before
  movne; a jump-table entry that targets a `b end` mwcc threads straight to
  the end (func_ov012_02135218).
- Batch 314: `switch (c) { case 4: case 5: case 6: return 0; }` instead of
  `if (c != 4 && c != 5 && c != 6) goto go; return 0;` gives a `bne` to a
  separate return instead of a predicated one. A byte index with swapped add
  operands (`(u8 *)p + a * 256 + idx`) matched through a row struct:
  `typedef struct { u8 b[256]; } Row; ((Row *)((u8 *)p + 0x208))[a].b[idx]`.
- Batch 312 (9 of 13): write a loop-invariant expression inline in the loop
  body instead of a pre-loop local so mwcc hoists it where the ROM does
  (`if ((u16)(b + 0x22 + 0xdc00) <= 1)`). Search param types too (u8 stack
  params changed an ldr schedule). A store-order diff matched with the
  register-creating first store written twice (`w.s.f8 = 1;` duplicated)
  and the real stores reordered.
- Batch 316 (10 of 15): the eq-first cmov order (`moveq #0; movne #1`) is
  NOT open: `fl = g() == K ? 0 : (fl = 0, 1);` with file-level `#pragma
  opt_propagation off` matched four functions (`v = i == idx ? 0 : (v = 0,
  1)` for a compare of locals). The ne-first form is `switch (f()) {
  default: q = 0; break; case 0: q = 1; }`. When file-level propagation off
  adds instructions at a call site, pass a literal 0 there instead of the
  shared zero local. Moving `p = global` into the loop body under
  `opt_loop_invariants off` fixed a loop-init order.
- Batch 355: `u32 ci = c & 1;` as its own local turns `lsl #31; lsr #27`
  into `and #1` for an index off a u8 param. Sum order in a sum of four
  products does not change which smull mwcc emits first.
- Batch 342: a callee called with r0 untouched since entry takes the
  incoming self as a hidden arg (`func_ov011_0213f0b8(self)`). Message
  handler callbacks called through r2 with r1 live take `(self, msg)`.
- Batch 352: replace an extern u64 div-helper call with plain u32 `/` and
  `%` (same ROM call), then `opt_lifetimes off` with locals declared in the
  ROM's register order. `e = &tab[i]; e->x = ...` instead of `e[i].x` eased
  register pressure. Statement-swap hill climbs that score only the aligned
  diff count can accept reorders that change behaviour (a store before its
  pointer is set); read every improved variant before keeping it.
- Batch 359: an 8-byte stack struct that mwcc packs at 2-byte alignment but
  the ROM places 4-aligned matches once the struct has a u32 member.
  Spilled hoisted temps take stack slots in declaration order: declare them
  as explicit locals in the ROM's slot order.
- Batch 357: a negated param hoisted out of a loop (`-a`) matched only with
  the param declared u32, which changed the preheader hoist order and spill
  slots. Packed s16 pair: `return (u32)(u16)l | ((u32)(u16)h << 16);` with
  the low half written first reproduces the ROM's sequence.
- Batch 354: `add rX,base,#2; ldrb [rX,idx]` (small array at a fixed offset,
  variable index) came out right with `#pragma opt_propagation off` plus
  `u8 *q = (u8 *)s + 2; q[i]` (func_02039838, whose remaining diffs are a
  register rotation elsewhere). An early return emitted as a duplicate
  epilogue: route it through `goto end`. In sums of shifted fields,
  brute-force the term order and `*16` vs `<<4` spelling.
- Batch 360: for store-order and declaration-order searches, a hill climb
  that moves one statement at a time and accepts equal scores found matches
  that random shuffles missed. GX packed s16 helper: `s16 h = hv >> 8; s16 l
  = lv >> 8; return (u16)l | ((u16)h << 16);` (the `(x << 8) >> 16` spelling
  gives different registers).
- Batch 356: stride-16 tables matched as extern 2D arrays (`u8 tab[][16]`,
  `tab[i][k * 2]`). A loop test that loads then branches: `c = s[i]; if (c
  != 0)` with `#pragma opt_common_subs off`. Structural fixes in far drafts:
  hardware pointers held in `vu32 *` locals, a signed `s32 f:3` bitfield,
  `/ 2` on a u8, separate length variables per branch.
- Batch 353: a `volatile` local reproduces a flag the ROM keeps on the
  stack. `p->h -= 2` (not `p->h = p->h - 2`) gives a predicated
  mov/strh/bcc. `n + 0xffff` stored into a u16 bitfield gives the `add
  #0xff; add #0xff00` pair. Reordering switch case bodies (not the tests)
  fixes compare-chain layout. Never run itertools.permutations over more
  than 8 items in a search script (it ran out of memory).
- Batch 362: give one switch case its own block-local pointer and the loop
  a different variable (separate register webs); write a global inline
  (`data_X + off`) instead of through a local copy. `switch (nv & 0xff)`
  closed a 4-byte size gap.
- Batch 401: the open loop-init `mov rI,#0` order matched twice by
  splitting a u16 truncation into separate shift statements (`t = a3; t <<=
  16; t >>= 16; i = 0; z = i;` or `t = v << 16; i = 0; t >>= 16;`). Read
  the callee's asm for hidden args before permuting: func_02002cc0 is the
  divider `(a, b)`; func_0201fea0(h) and func_020427d8(size) take the r0
  left by the previous call. A base/mul swap in a mul-indexed loop: name
  the offset (`o = j * 0x44;`) and let a hill climb place `j++` before the
  compare. A dead `t = 0; goto out;` after a goto loop gives `blt body; b
  out`. func_0200f1ac (leaf wait loop holding the pool address in ip) may
  be SDK RTC code.
- Batch 403 (14/15): the open "ROM loads a constant/global into r1 where
  mwcc uses r0" pattern was a hidden pass-through arg in four functions
  (r0 still held the param at the next `bl`): func_02084844(id),
  func_02084888(id), func_01ff92cc(buf). Run the pragma sweep on
  alternate spellings too: `m->f18 * t` scored worse alone but matched
  with opt_propagation off; a base/mul swap matched with the base inline
  (`*(u16 *)((u8 *)q + 0x66 + i * 0x38)`) plus opt_propagation off; a
  global inline (`data_X->s[i]`) with opt_loop_invariants off fixed a
  pool/mvn init order; a u8 stack param fixed an entry param-copy order.
  `(u32)(u8)a` as a call arg puts the `and #0xff` before the other arg
  setup (`(u8)a` and `a & 0xff` do not). `u32 t = (u16)(o->ec >> 1)`
  gives `lsl #15; lsr #16`.
- Batch 405 (15/15): sort comparators that load `*a` by ldrh but `*b` by
  ldrb (func_020c0450 family) match with two pointer locals `E *pa =
  &data_02131168->e[*a]; E *pb = &data_02131168->e[*b];` comparing
  `pa->X` with `pb->X`, plus file-level `#pragma opt_propagation off`.
  Writing the global or base inline at each use instead of a hoisted
  local, dropping the draft's pragmas and re-sweeping fixed five
  loop-init/register diffs (usually opt_loop_invariants and/or
  opt_strength_reduction off). Also try narrow function return types
  (u8) in the type search; a pool register live at a `bl` was a hidden
  pointer arg.
- Batch 404 (11/15): read args left in r0/r1 at a `bl`: `mov r0,r9`
  before popeq meant the callee takes 0; `mov r0,#0` live into a call
  meant `f(0)`; a bitfield word left in r0 meant the callee takes the
  struct by value. Copy matched siblings' extern signatures (u8/s8
  params). The hoisted `mov rK,#2` before `add rB,sp,#6` loop-init order
  matched as `(buf + 6)[k]` inline with opt_loop_invariants and
  opt_strength_reduction off. A u8 temp for a 5th (stack) arg closed two
  functions. On macOS, search scripts using multiprocessing must use the
  'fork' context (or an `if __name__ == "__main__"` guard): the default
  spawn re-runs an unguarded script and forks without limit.
- Batch 407 (9/15): store order and a register swap can need two edits
  at once: the right store order alone scored worse until a dead
  duplicate constant store (`t.f0 = 1;`) was added before it, which
  one-move hill climbs miss. Computing a call arg into its own variable
  first (`cx = cx - px;`) fixed operand and register order. A param
  reused as the loop counter with `if (flag) { flag = 0; goto c2; } flag
  = 0;` fixed a load register. Block-local `G *g` plus the eq-first
  comma ternary under propagation off fixed a cmov.
- Batch 406 (13/15): a hidden pass-through arg can fix scheduling far
  from the call (`r = f(n)` through a function-pointer param fixed a
  later pool-load order). Splitting a truncation fixed loop-init order
  (`x = a; y = b; i = 0; x &= 0xff; y &= 0xff;`). `out += n` in both arms
  gives the tail-merged `add r4; mov r0,r4`. Under opt_lifetimes off the
  declaration order of loop temps sets their registers in order; a
  one-move hill climb missed it because the first move scored worse, so
  also try two-move steps. `o = c; if (o) o = c; switch (o)` reproduces a
  dead leading `cmp`. Still open: a stack-param spill (`str r2,[sp,#N]`
  or the entry ldr/str) placed before/after other prologue copies.
- Batch 409 (10/15): main 0x02000000-0x02010000 is NitroSDK; writing the
  known SDK source shape matched where permutation had not (MTX_Concat33/43
  with reused `register x,y,z / xx,yy,zz` locals, OS_CreateThread's
  chained `head = tail = 0`, the CP divider as static inline
  set/wait/result helpers with a volatile u64 denominator store). Two pool
  words 4 bytes apart can be one struct array inside the neighbouring
  global (`data_02120a0c.r[a].a / .p`); mwcc folds the field offset into
  its own pool entry. A loop-invariant call arg written inline (`f(d0,
  (u16)(b | c))`) with opt_loop_invariants off, not hoisted. By-value
  union args declared in reverse slot order reproduced `add r1,sp,#0; ldr
  r2,[r1]` arg loads. SDK asm found: CP_SaveContext/RestoreContext
  (0200d6cc/0200d70c) and the IME-store VCOUNT wait at 02007bd4.
- Batch 408 (8/15): callers of func_02054da8 share a Req init block
  (w0..w1c, h10=0x7fff, h12); a beam search over the store order that
  also allowed one duplicated store matched three (a repeated `s.w4 = 0;`
  before `h10`, or a duplicated `w1c = 1`). func_020efae0 takes 4 args
  (trailing `u32 *out`, pass 0). `s8 *q = d->c; q[i]` plus
  opt_propagation off gives `add #0x91; ldrsb [r0,r8]`. Open: a value
  loaded after a call and used without crossing another call, which the
  ROM keeps in a callee-saved register shared with a later variable
  (func_ov007_02136304, func_ov011_0213bd20); mwcc 1.2 to 2.0sp2p4 all
  split the web.
- Batch 410 (10/15): SDK/MSL source shapes matched where hand-rolled
  flags did not: NNS SetOptForHeap inline (store 0, then read-modify-write
  the attribute word), a CARDi_IsInTcm-style `static inline BOOL` with
  `dtcm < buf + len && dtcm + 0x4000 > buf` operand order, MSL ctz as
  `static inline s32 ctz64(u64 x){ return popcount((x & -x) - 1); }`.
  Register colour: declaration order combined with a pragma pair (`s32
  a, b;` + opt_lifetimes/opt_common_subs off); a `u32 z; z = 0;` local
  before the first store under opt_propagation off. For the "base below
  mul" loop, test `data.t[i].a` directly and assign `e = &data.t[i]`
  after, with opt_lifetimes + opt_propagation off. A constant offset
  mwcc folds into the addressing mode stays a separate add only when held
  in a variable under opt_propagation off. Open: func_0201368c's switch
  builds a d..u jump table (9 cases in 18 slots) where every mwcc version
  tried builds d..o.
- Batch 411 (10/15): check each callee's real arg count before permuting
  (func_020290b4 is `(h, f226)`, func_02036aac is `(0, 0x54, p[i])`,
  func_020140f0 is strcat(dst, src)); this fixed 4 of 15. When the ROM
  colours a local like a param, add an unused param and use it as that
  local (func_0202d890 `w` as a 3rd param). Merging same-type locals plus
  opt_lifetimes off fixed a repeated-block register; `if (x != 0) {call}
  else {store 0}` arm order decides which hoisted constant comes first.
  Siblings d250/d574/d890: fix the switch default target first (`case 0:
  case 1: case 2: default:`), then permute declarations. Write alloc-size
  sums in layout order (`h16*16 + h16*16`, not `h16*32`).
- Batch 412 (8/15): in a two-statement product sum `x = p1; x = p2 + x;`
  mwcc emits p2 as the standalone `mul` and folds p1 into the `mla`, so
  write the ROM's mla operand first. Then one u32/s32 flip on a local
  that only feeds a multiply fixed a register swap; search signedness
  exhaustively (greedy misses it). Moving `i = 1;` past a predicated
  `if (n == 0) n = 0x10;` (right before a goto) fixed a constant-copy
  order; statement hills that stop at the `if` cannot find this. A local
  `E *e = (E *)(g + 0x5c)` for the first access plus the second written
  inline (`((E *)(g + 0x5c))[i].b`) under opt_propagation off stopped an
  unwanted mla fusion. Open: register rotation of mul-loop temps
  (func_02036590/02036640/02036690) with the right instruction order.
- Batch 414 (11/15): to keep a hoisted base+const pointer that mwcc
  folds into each use, assign it again at the call (`Q *q = &o->q; ...
  f(q = &o->q, ..)`). Indexing arrays and fields inline (`n->e[i].v`,
  `((Nd **)(a + 0x25b4))[i]`) instead of through a hoisted local, then
  re-sweeping pragmas, fixed 4. Check GX/volatile store sequences against
  the ROM first (one draft had two stores swapped); moving a pure
  computation after a volatile store fixed registers. A spelling that
  only ties the score can still match after a full pragma sweep.
- Batch 417 (8/15): separate symbols at sym/sym+1/sym+2 (data_0212ef62/
  63/64) can be one struct `{u8 a; u8 b; u16 c;}` array at the first
  symbol; mwcc emits base+1 as its own pool entry and check accepts it.
  An abs_ pool constant (0x195) can just be a literal that is not an ARM
  immediate: `u16 k; for (k = 0x195; k <= 0x1a6; k++)` builds the bound
  with `add #17`. `s32 m = (u8)(x - 1)` fixed callee-saved colouring
  where `u8 m` did not. Removing an unused extern or local can flip a
  cmov order or register, so re-check after cleanup. Scripts importing
  tools/match.py chdir to the repo root; use absolute output paths.
- Batch 415 (8/15): a local holding a load or base (`b = s + 0xc000`)
  often takes the wrong register; writing the expression inline at every
  use fixed three (one also needed `off = i*0x2c` used twice under
  opt_propagation off). A stored-value register needed both masked and
  unmasked copies (u8 casts stored into s8 fields, plus one duplicated
  store). A spilled local the ROM reloads around needed `void *volatile
  t`. Narrow param types (u16) and `w.d[i] *= -1` closed small diffs.
  Adding a new local (px/py pointers) changed registers where permuting
  existing declarations did not.
- Batch 416 (9/15): hidden-arg chains (func_02084844(x) ->
  func_0208481c(k) -> func_02084a98(r); func_02084d58(f2,f4,0);
  func_020e0ea0(0); func_0204b328 fed its own result). An abs flag with a
  store between movmi/movpl: `e->fc = f(); m = e->fc;` plus
  opt_propagation off. u32 locals (not s32) stop mwcc folding `x +=
  0x80; x - 0x200` into one sub. A GX 0x470 three-store group matched
  only as `static inline tr(x,y,z)` with `z = -a; z += b;` before the
  call. Each switch case written as `s.c[i] = v` with no pointer local
  plus opt_loop_invariants off stopped a base hoist across cases (20 ->
  5). Pragma sweeps combined with declaration moves can close what
  neither does alone. Hill-climb wins that reorder a call or volatile
  store are not valid.
- Batch 419 (13/15): the hoisted `mov` stride / loop-init order pattern
  matched in eight functions with `#pragma opt_loop_invariants off` and
  the global written inline in the loop (`&data_0213050c->b[i]`, `i <
  data_X.f76c`) instead of a hoisted local. Also sweep pragma sets that
  replace the draft's pragmas (one matched only after dropping
  opt_lifetimes). A pool or field load the ROM schedules above stores to
  another global matched once the globals were declared `extern u32 X[]`
  and indexed. A byte copy interleaved through one register matched with
  `volatile` on both the source pointer and the local buffer, read
  through a `(u8 *)buf` cast. Two loops sharing one index register need
  one reused counter variable.
- Batch 413 (9/15): the string helpers func_0204a954/func_0204a968 take
  the tested byte: write `if ((c = s[i]) != 0)` with `u8 c` and pass c
  (other unmatched callers may close the same way). A spilled param the
  ROM stores at entry and reloads on first use is usually a narrow type
  (u8 x/y with a u8 callee prototype, or u16). Using a stack param
  directly instead of a local copy fixed a load order; copying a param
  into a local declared last (`th = thr`) fixed a param/local rotation.
  `match.py score` now adds one per relocation pointing at the wrong
  target (before, any number of pool-order swaps scored as 1).
- Batch 420 (5/15): run the pragma sweep on the untouched draft first
  (plain opt_propagation off matched one). Two fixes can work only
  together: `n + 3` written inline at each use, then the local retyped
  `u8`; a type search before the first fix found nothing. A missing
  reload or wrong store order can be source statement order (`h14 |= X`
  before the adjacent `h16 =` store). A block-local `u8 q2 = ((volatile
  u8 *)w.pr)[2]` fixed a tail reload. The func_020c0450 comparator recipe
  matched two more (020c0628/06a4). Open: swapped spill slots for two
  locals (func_020c4f6c, func_020c52a0).
- Batch 418 (15/15): func_02020000 takes the Ent* just loaded (`f(g->f0)`,
  `f(a->h)`); func_021144c8 takes `(4, ptr)`. A "neighbour symbol" pool
  entry data_0212f098 was data_0212f054+0x44; writing
  `((u32 *)((u8 *)&data_0212f054 + 0x44))[i]` kept the ROM's
  store-then-reload order (store and load may alias). Byte-unpacking
  script handlers: put each value in its own u8/u32 temp, then assign the
  temps to the s8 locals or pass them as args. A tail of global stores the
  ROM schedules loads-first matched with typed struct-pointer locals plus
  `z = 0; one = 1;` under opt_propagation off and a statement climb. `w =
  field; if (w == key)` flips the cmp operand order.
- Batch 423 (9/15): `extern T sym[]` indexed arrays instead of a scalar
  or struct extern fixed pool-order and register diffs in two functions.
  A dead `if (i < n) return;` after an empty goto-cond loop stops mwcc
  deleting the loop. opt_lifetimes off kept a reassigned call result in
  its callee-saved register. Moving a loop-invariant assignment (`odd =
  n & 1`) to just after the loop label fixed the hoisted-constant order.
  Cross product with separate rounding: `#define fxm(a,b)
  ((s32)(((s64)(a)*(b)+0x800LL)>>12))` with `t = fxm(B); t = fxm(A) - t;
  o->x = t;`. A u64 shifted the ROM's way (`lsl hi; orr lo lsr`) is `(x <<
  12) >> 32`.
- Batch 421 (9/15): read which scratch register the ROM avoids across a
  block: r0/r1 kept live to a later call was a hidden pass-through arg
  (func_020dd648(p), func_02027b58(h, b)). A random declaration-order x
  pragma-subset search closed two where the plain pragma sweep did not.
  To place a hoisted loop base or constant after the counter init, assign
  it after `i = 0;` (or inside the loop body under opt_propagation off) so
  LICM appends it to the preheader in that order. `u32 s = (u16)(a << 1)`
  reproduces a kept `a<<17` + `lsr #16`. Reusing an existing pointer
  variable as a scratch temp fixed an mla operand order.
- Batch 422 (9/15): run the pragma sweep on every alternative spelling:
  `d = &dst; s = &src; *d = *s;` after the early return plus
  opt_propagation off gave a dest-first pool order; `e->f = i == sel ? 0
  : (i = i, 1)` plus propagation and common_subs off matched with `s32 n`
  declared before `s32 i`. A cmov-chosen multiplier with the clamp
  constant loaded after the multiply: `if (t == 4) v = x * 10; else v = x
  * 100;` (mwcc merges into one smulbb). A stack arg the ROM loads into a
  free callee-saved register needs a block-local pointer `{ u8 *p =
  data_X; f(p, p, ...); }`. A local in the wrong callee-saved register
  was fixed by reusing the param as the later temp (`id = f();`).
- Batch 424 (15/15): five were hidden args (func_020a4120 takes 4,
  func_020e7c90 takes 3 with b passed through, func_020fa2ac is (a, 0),
  func_020880bc is (2, 0), func_ov003_02133740(v) takes the value just
  stored). Raw offset arithmetic rewritten as a typed struct array (`E
  e[6]; e[i].busy`) under opt_lifetimes + loop_invariants +
  strength_reduction off fixed a two-loop counter register. `q = base; q
  += p->e;` instead of a separate off local fixed a q/off swap. A dead
  duplicate store (`t.h = 1;` twice) or `((volatile T4 *)&t)->b[k]` on two
  byte stores fixed store-order swaps.
- Batch 425 (14/15): read registered siblings' extern signatures first
  (func_020fa2ac takes (a, 0); func_020850f8 takes 3 args, pass 0 for the
  third; func_020e88e8 takes the s8 byte just tested); this alone matched
  six. `x /= 2` on the param instead of new locals, `(a + 1)[j]` inline
  instead of `b = a + 1`, an unused extra param used as the loop counter,
  and a u16 param (moves a stack reload after a store) each fixed a
  register or scheduling diff. `match.py score` no longer counts pool
  words that check accepted through relocations (before, a 2-unit diff
  could score 11).
- Batch 428 (1/2): when the ROM computes a call arg into a callee-saved
  reg, copies it to r0 and reuses that reg for a global loaded before the
  call: `x = ...; r = x; a = i*4; x = (u32)data; ((G *)x)->f[((G
  *)x)->n] = f(r, ...)` under opt_lifetimes off (placing `a = i*4` took
  it from 93 to 0). `*(u16 *)((u8 *)map + ((i + K) << 1)) = v` stops mwcc
  turning `map[i + K]` into `add base; strh [r,#imm]`. Block-local u16 sum
  variables kept separate from reused function-level ones fixed a
  whole-function register rotation.
- Batch 427 (3/6): store/pool-order swap after a call: read the global
  field into a local first, store the call result, then store the local,
  with opt_propagation off. Eq-first cmov into a bitfield: `{ u8 fl; fl =
  c == K ? 0 : (fl = 0, 1); t->a = fl; }` with file-level
  opt_propagation off. Two adjacent stack stores with swapped registers
  matched only with the store order changed and opt_propagation off
  together. Scores before and after the 2026-10-24 04:36 match.py change
  are not comparable.
- Batch 426 (10/15): declaring a global as a struct (`extern G data_X;`
  with `.h0`) instead of `extern s16` plus a cast lets mwcc see fields as
  disjoint and fixed a const/store schedule; `extern const` tables let
  loads hoist above stores. Storing in each switch arm instead of at the
  join, a `static inline` rect-hit helper, and a hidden pass-through arg
  (`func_02090250(a, b)`) each closed one. A pragma that makes the score
  worse (opt_lifetimes off: 6 -> 29) can still match after one
  declaration move, so run an order climb under each pragma subset. Order
  climbs must not move a line across a call or a label.
- Batch 429 (0/2, both large ov003 functions now 8 and 19): in big drafts
  under opt_lifetimes off, which variable a loop reuses (an existing
  function-level variable vs a new one) changed colours more than
  declaration order; giving a loop its own base pointer moved another
  value to fp. `(h = g->h106, h != idx)` gives `cmp r2,r6`; `(h =
  g->h106) != idx` gives `cmp r6,r2`. `x = pts[i].x; pts = &pts[i];` (one
  reused pointer) fixed a coalescing diff.
- Batch 434 (far, 5/12): under opt_lifetimes off a `*p++` inside an
  expression pushes that pointer to the highest callee-saved register;
  `*p; p++;` restores declaration-order registers (23 -> 2). Reusing dead
  function-level variables for later-block locals plus `m = *(volatile
  s32 *)&param;` just before the loop reproduces a param reloaded from its
  stack slot only when needed. GX: texcoord pack `(u16)l | ((u32)(u16)h
  << 16)` with `s16 h = hi >> 8`; TEXIMAGE OR order
  `(addr>>3)|(fmt<<26)|(s<<20)|(t<<23)|K`; `static inline Tr(x,y,z)` for
  MTX_TRANS triples; block-scoped field temps when sibling branches put
  the same fields in different registers. Assign both branch results
  straight into the u16 so one truncation sits at the join. `t = buf[i]
  = f()` keeps the stored value for a later null test. `*(V *)&o->f30 =
  v2` for a 3-u16 restore.
- Batch 433 (far, 3/12): branch-local loop counters fixed a stuck
  register swap: give the second loop its own i2/j2, init them from the
  shared zero variable (`j2 = k; i2 = k;`), then run a declaration x
  pragma climb. A struct-init store order with one duplicated store,
  found by a statement climb with a size penalty, took one from 27 to 0.
- Batch 435 (far, 0/12): func_0206e8f8's draft (unregistered) checks
  MATCH with MWCC=2.0/sp1p6 and every later 2.0 version but stays at 7
  with the project's sp1p5; the build has no per-file compiler override,
  so it stays unregistered. Spill-heavy functions (97 -> 22): under
  opt_lifetimes off declare spilled locals in ROM slot order; turn
  hoisted `a+K` bases into explicit locals, leaving one inline so the
  slots line up; hold a stack param passed twice in a reused local; u16
  params fixed prologue/arg scheduling. The copy form `nxt = cur; if
  (...) nxt = ...;` changes colouring where if/else does not.
- Batch 432 (far, 3/12): under opt_lifetimes off, a ROM register that
  holds several different values is one source variable: merge them with
  casts (one function 58 -> 0); keep a separate temp only where a value
  must not clobber a live one. `p += sz` duplicated into both arms keeps
  the add ahead of a following loop. A 6-byte struct copy `v = *(V
  *)&q->f20` gives ldrh/ldrh/strh/strh/ldrh/strh. `(s16)(((0x1000 - h) <<
  5) >> 12)` is the `lsl #9; asr #16` FX shape. `*(volatile s16 *)&param`
  reproduces stack-param reloads after a call; `t = 0; d.f = t; if (c) t
  = 1; d.g = t;` and `k2 = off = 0` give the ROM's zero copies.
  func_0203761c passes an uninitialised r5 as the 4th arg to fn204 in one
  branch (the draft passes 0).
- Batch 436 (far, 2/12): write non-immediate constants as plain literals
  (0x195, 0x336, 999): mwcc builds them from one shared pool word with
  add/sub/rsb and hoists them into spill slots in first-use order (305 ->
  125); named constant locals do not reproduce this. Write `base + 0x4c0
  + 0xc000` inline at each use instead of pointer locals; mwcc's partial
  hoist then matches the ROM's spill temps (96 -> 4). `o->e[i].s[j].t`
  through a typed struct array with propagation/loop_invariants/
  strength_reduction off gives `add rB,base,#imm; ldrb [rB,j,lsl #2]`.
  mwcc scalarizes small local flag structs, so field order does not move
  their spill slots.
- Batch 439 (far, 10/12): narrow natural types matched a colour blend
  (u16 colour params, u8 alpha and u8 per-channel locals under
  opt_propagation off). `y = data_X;` with `extern S4 data_X;` (a
  struct-typed extern) gives the paired ldrb/ldrb/strb/strb copy where
  the u8[] + cast form hoists all loads. A function leaving a global's
  address in r0 at its tail returns it (func_020b2dc0 returns
  &data_02130f58). GX packing in SDK order: POLYGON_ATTR
  `(alpha<<16)|((id<<24)|0xc0)`; window regs as absolute-address
  read-modify-write stores. An early init above an early return (`p =
  1;` before `if (n == 0) return;`) fixed a loop variable's register.
- Batch 440 (far, 5/12): under opt_lifetimes off, register params go
  after locals (last param lowest) and a spilled variable stores to its
  slot at every def; a ROM that spills a value in a block where it need
  not means lifetimes off (plus spilled vars declared in ROM slot order,
  160 -> 103). Repeated `if (o==0) n=0; else n=...;` blocks matched as a
  static inline returning the value used in the compare; `o->f = o->f +
  1` -> `o->f++` fixed a load register. Searching every placement of 2-4
  chosen declaration lines (~1000 variants) beat random order climbs on
  lifetimes-off functions (26 -> 7, 39 -> 14). A ROM branch into another
  arm's trailing compare means that compare is shared code after the
  if/else. A spilled 5th param read at each use needs `*(volatile u8
  *)&e`. Caching one field plus opt_common_subs off matched one.
- Batch 437 (far, 3/12): a neighbour symbol 4 bytes after another
  (f0e0 = f0dc+4) written as `((E *)&data_0212f0dc[0].b)[i].a` fixed a
  load-order/register swap (aliasing, not pool). A local struct whose
  address is never taken is scalarised: spilled scalars need separate
  declarations permuted for slot order (147 -> 0 after the split plus one
  statement swap). `e = c;` before `if (c == e)` on a path where an early
  return guarantees equality, under opt_propagation off, reproduces `cmp
  r6, r6`. A loop counter written as an unused param lands in r4 ahead of
  hoisted constants. Separate variable sets per section under
  opt_lifetimes off matched one section of a big function exactly. Open:
  `and #255` kept before strb of asr'd bytes (func_02087d20,
  func_020e72e0).
- Batch 438 (far, 4/12): store-block random search: list each
  intermediate as a temp, randomly inline it or keep it named, and
  shuffle statement order; this matched two and cut a third to
  prologue-only (each 4-byte sibling block needed its own spelling, one
  a (u32) cast to keep lsr). Assigning a pointer in both arms of an
  if/else (`f = &g->fl[i]`) instead of after the join fixed an i/f swap.
  A fresh loop counter instead of reusing the param, with the store block
  rewritten through temps, fixed a param/local rotation. Volatile stores
  keep the ROM order across stores to different globals.
- Batch 442 (far, 3/12): func_020d4be0/func_020d52e0 take data_021315e4
  (G*) as a hidden r0 arg. Under lifetimes on, a copy `g = (u8 *)za;`
  merges za into g's register, and `xa = *xa; goto cond;` copied into each
  continue path gives ldreq/ldrcc loop tails. Under lifetimes off, index
  a table inline (`tbl[i*2+1]`, no pointer) with opt_common_subs off; a
  `u8 n` local gives `bcs` on `n >= 8`; pull a stack array out of its
  struct and read variable-index slots through `(T * volatile *)arr` for
  store-then-reload. Statement-order climbs must treat `x++`/`x--` as
  writes to x.
- Batch 443 (far, 5/12): mwcc jump-threads a loop-invariant null test
  inside a goto-cond loop into two loops; write one loop with `if (l !=
  0) e = l->arr[i];`. `(u32)a * b` on two ldrsh operands gives `mla`
  instead of `smlabb`; `((s16 *)(u32)q)[k]` makes `&q` a hoisted compiler
  temp instead of a user variable (49 -> 19 with loop_invariants off). u8
  locals for byte-masked values fixed a `mov #0xff` / `mov #0` init order
  under lifetimes off. Check the ROM's real 4th arg to func_0201f134
  before using the abs-flag recipe (it was a constant 1 once).
- Batch 441 (far, 4/12): far drafts: rewrite from the asm with goto
  loops and separate local arrays, run the pragma sweep, then order
  declarations under opt_lifetimes off (sibling blocks share registers;
  spilled locals mostly first-declared-highest): 198 -> 5, 141 -> 103,
  329 -> 155. Before climbing a big function, diff check's output with
  registers and branch targets normalised to separate structural diffs
  from allocation diffs. Climbs must keep scalar data dependencies and
  memory store order; an unchecked climb reported invalid reorders as
  improvements.
- Batch 444 (far, 4/12): under opt_lifetimes off, `list[i++] = x` pushes
  i to the lowest register; `list[i] = x; i++;` restores declaration-order
  registers. A loop base assigned right after the loop label (`body: d10
  = d + 10;`) gets hoisted after the counter copy, fixing the preheader
  order. A store-order climb also fixes the order constants are built.
  mwcc does not inline a static inline called from inside another
  inlined static inline; `#pragma always_inline on` or macros do.
  `ents[(u32)i].f` stops CSE of a repeated `i*stride` mul (76 -> 8).
  Hoisted non-immediate constants from one pool word matched with the loop
  in goto form under strength_reduction + lifetimes + common_subs off.
- Batch 458 (near, 5/15): a pre-loop local the ROM hoists (`&w.x13`,
  `(u8 *)o + 0x14`, `a | (b << 16)`) matched written inline at each use
  (one also needed opt_loop_invariants off). A spill store the ROM places
  right after a `bl`: check the callee's real return width
  (func_020a0788 does `ldrb`, so `extern u8`). `r5 = t; r5 &= 0xffff;`
  keeps lsl/lsr in place where `(u16)t` does not. `match.py args` found
  `func_0205d828(p, d)`.
- Batch 461 (near, 2/5): a jump-table entry targeting another case's
  trailing `b end` matched with `case 12: if (o == 0) break; break;`
  (func_ov012_02135218); an empty `if (x) {}` or a dead goto does not.
  func_ov011_0213bd20 (split web) matched by search.py: opt_loop_invariants
  off added to lifetimes+propagation off and one unrelated declaration
  (p10) moved to the end. Under lifetimes off an unused local changed
  colouring (4 -> 46).
- Batch 459 (near, 7/15): a u8 param fixed "spilled param reloaded right
  after its entry store"; a u16 callee prototype param made the
  caller-side truncation a hoisted temp with the ROM's register. A clamp
  of a call result matched as `o->f = f(); o->f >>= 12; if (o->f > K)`
  instead of `x = f() >> 12; o->f = x; if (x > K)`. Two tail adds before a
  truncation are one split constant tail-merged across both arms (`a +=
  0xc739` / `a += 0xc747`). Abs subtraction operand order: `q = rec->f4; q
  = p->f0->f8 - q;`. A temp in a callee-saved register where r0 looks
  free: r0 is a hidden arg (`func_020ca0dc(self)`). Drop a hack volatile,
  search, then an explicit `m1 = -1;` before the loop init fixed a hoisted
  spilled constant's order.
- Batch 460 (near, 5/15): copy a matched sibling with the same callees
  (func_ov000_01ffedb4 matched as a copy of func_ov000_01fff070). A
  neighbour array accessed as an offset of the previous symbol,
  `((u16 *)(data_02132bd8 + 10))[i]` instead of data_02132c00, kept the
  ROM's str-before-lsl order (two matches). `func_020e5274(o->f124, 0)`
  as a hidden 0 arg reused a live r1=0. Under propagation off, `v = (u8
  *)(v && 0);` in a predicated then-arm gives `moveq rX,#0` and keeps the
  variable's register (replaces the `r - r` trick).
- Batch 457 (near, 8/15): narrow types on unused stack params (`u8 a5,
  s8 a7`) fixed the Still-open "stack-param spill before/after prologue
  copies" in func_02045f50 (search.py type mode found it). Under
  lifetimes off a stack-resident spilled local must be a plain local
  declared first, not a volatile struct member (3 -> 0). Commutative `+`:
  a named local always goes first, so name the call-result temp (`idx =
  f() >> 8; w = t[idx]; v = t[a] + (w + v)`). Constants mwcc builds from a
  register (`lsl r1,r0,#1`, `add r0,r0,#0x960`) are plain literals; one
  `orr #0x1480` can be split `|=` statements. `popeq; b top` comes from
  `if (x) continue; ... return;` at the loop end.
- Batch 601 (near, 1/15): Zero-store order f18/f14/global/f4 matched
  func_02084408 with both intervening global and final f4 stores volatile.
  Verified pass-through arguments and RNG bound corrected two score-2
  drafts without improving score; func_02009650 r3 warning is internally
  initialized, not a fourth argument. Mixed inherited/Astra High workers;
  15 functions, 11600 bytes, total score 42 to 40. Not a controlled model
  comparison.
- Batch 602 (near, 1/15): match.py siblings led func_ov004_021339e0 to
  matched nested 0x24/0x28 block structs and separate typed pointers;
  preserving fb0 padding fixed saved-register versus ip allocation without
  pragmas. Actual callee contracts matter on tied scores: corrected
  func_020ea9b0 extern to s32; func_02098fec caller uses the full returned
  pointer, while its score-1 draft truncates to u8 and its full-pointer
  alternative remains 8. GPT-6.1-Sol High workers: 1/15, 7380 bytes, total
  score 43 to 39; 48m37s from first worker start to last finish,
  overlapping batch 601 linking. Different functions and changing tools
  prevent a controlled comparison with mixed-model batch 601.
- Batch 603 (near, 1/8): A signed enum loop/threshold local with full
  signed-32 extrema fixed the long-open split register web in
  func_ov007_02136304. Verified full struct layout alone stayed4; enum
  matched with lifetimes and strength_reduction off; signed long/register
  stayed4. Default mode selection does not guarantee mutate receives time
  after order/decl; selected follow-ups used pragma,mutate directly.
  Actual byte/pointer callee contracts retained on tied scores in
  ov011_02137a00 and ov008_02137bdc. GPT-6.1-Sol High:1/8,6812 bytes,total
  score26 to22; 39m06s from first worker start to last finish, overlapping
  batch602 linking. Different functions and search modes make model
  comparisons uncontrolled.
- Batch 604 (mid, 4/15): Both ITCM clipping routines matched natural
  coordinate order plus full signed-range enum locals under
  lifetimes/strength_reduction/propagation off; 01ffa5b4 also reuses an
  existing enum temporary for final coordinate loads. Verified fix
  transferred between workers. Passing the live startup pointer fixed
  02009e18 (20->0); anonymous global struct array with [0] fixed 02025cbc
  (7->0). Valid draft gains:020261f4 14->11,0201368c 9->8,02035660 14->12;
  rejected d250 byte truncation despite lower score. Evaluator queued
  whole batches past deadlines (14-15min for600s); bounded2*jobs dispatch
  now checks between batches. Regression red->green,2tests pass, real600s
  searches finish near600s. Sol High4/15,16232bytes,score156 to104,51m15s
  recorded worker window.
- Batch 636 (far-big, 1/1): For six repeated u8 result/read-store blocks,
  splitting r5=field&255 into r5=field; r5&=255 retains the ROM base-
  pointer reload and store schedule with the existing five optimization
  pragmas off.
- Batch 654 (far-big, 0/1): func_020eae64 improved143 to122 with
  lifetimes/propagation off; lower-scoring search candidates crossed calls
  and were rejected under the batch move rules.
- Batch 644 (far-big, 0/1): A func_02056fb4 return stored to global f6d0
  is also the live id argument to func_02053150; omitting it loses a real
  lookup dependency.
- Batch 645 (far-big, 0/1): When default type search narrows a division
  result without ROM truncation, retain full width and transfer only
  verified independent ordering changes.
- Batch 634 (far-big, 0/1): A scoped first-rectangle width plus a distinct
  first height product matches its register/spill layout; an explicit byte
  offset carried across the nested-loop branches recovers the ROM mul/add
  pattern. Do not accept u8 narrowing of a fixed-point width computed as a
  u16 value shifted12 bits, even when the automatic score improves.
- Batch 655 (far-big, 0/1): func_020f0518: func_02001ec0 writes16 words;
  model matrix[16] plus UV[12] contiguously, with the depth store at
  matrix[14], rather than a56-byte buffer and unrelated locals. Preserving
  the outer g in the inline geometry helper and safe declaration/store
  ordering improved scorer v2 from679 to625; code remains0xf0 bytes short.
- Batch 633 (far-big, 0/1): func_020525e8 improved21 to20 by splitting the
  angle call and addition; loop-counter/hardware-pointer r8/r9 allocation
  remains after the bounded search.
- Batch 606 (mid, 8/15): Preserve full RGB temporaries alongside byte
  output locals and pass all three verified luminance arguments to keep
  AND-before-STRB. Pair verified byte callee parameters with already-
  truncated locals; a score tie can change schedule differences into a
  simple stack-slot order fixed by separate declarations. A redundant
  null-test followed by repeated goto inside a dead mode arm preserves the
  ROM compare chain.
- Batch 607 (mid, 2/15): Inline a repeated Slot global base at its indexed
  use under existing pragmas; verified abb60 MATCH. Verified sibling flat
  Cell layout and direct2D indexing plus strength reduction off fixed e49c
  scratch-register rotation; spelling alone was worse but pragma followup
  matched.
- Batch 646 (far-big, 0/1): ROM0x020c6814 calls func_020bca88
  before0x020c681c zeroes r4; moving only the unaddressed, nonvolatile
  local flag initialization after the lookup preserves all calls and
  memory effects, reducing155 to154. RNG args r3 warning is false:
  func_0201eb88 initializes r0/r3 with ldmib; no invented RNG argument
  retained.
- Batch 635 (far-big, 0/1): func_02055550 reads mode in r1; caller
  supplies a->f10. Mode-2 quad loop loads QH once, then stores both b4 and
  b6.
- Batch 605 (mid, 2/15): Mul-loop second input load delayed until after
  first product matched36640; no intervening store. Reject narrowing a
  full index even when score improves:39838 keeps idx+1 full32 for
  callback indexing and masks only shift count. Byte-only temporary t2
  plus moving pure local midpoint calculation before a load matched51d68.
- Batch 647 (far-big, 0/1): Case6 ROM null branch reaches0x020d18ec loop
  initialization; an early break incorrectly suppressed the subsequent
  loop. This behavior fix is retained. A local counter initialization
  before the first list-head load, combined with propagation off and
  declaration placement, reduced this large repeated-entry initializer
  from202 to134. No argument narrowing or memory/call reordering retained.
- Batch 656 (far-big, 0/1): func_020b3be0 consumes its fourth flag
  argument; ROM sets it zero before loading row fields. Ghidra-derived
  state cases and fa08/fa0c/rows field offsets were crosschecked against
  asm; no narrow pointer/arithmetic search variants used.
- Batch 648 (far-big, 0/1): The six-argument020d1d6c consumes separate RGB
  values; Ghidra omits green/blue in its pseudocode, but ROM stack stores
  and the callee source confirm both. The exact-size baseline remains62
  after declaration/pragma/mutation and bounded narrow/enum variants; no
  automatic type search or pointer narrowing retained.
- Batch 637 (far-big, 0/1): func_0206f204 starts mov r4,r1 and tests
  probability against100/0; r0 is object/context. Size-weighted search
  cost can improve while raw aligned score worsens: duplicate-store
  variant218 rejected for217.
- Batch 700 (far, 4/4): A param spilled at entry and reloaded before its
  first compare (str r0,[sp]; ...; ldr r0,[sp]; cmp r0,#0) is a narrow
  param: s8 a in func_02102a88 (search.py type mode); its sibling
  func_02102c24 matched by copying that body's temp order and u8 stack
  params. Stack array stores with element 0 sp-relative and later elements
  via add r3,sp,#N; strh [r3,#6..]: write element 0 directly (l.v[0].x)
  and the rest through V3 *pv = l.v (pv[1].x ...) (func_021038b8). GX quad
  blocks that resist raw register-write spellings can match with NitroSDK-
  shaped static inlines: G3_TexImageParam with all 8 args,
  G3_TexPlttBase(call, fmt), G3_TexCoord(fx32) as (u16)(s16)(s>>8) with
  x<<12 args, G3_Vtx(s16 x,y,z), propagation off (func_020a0a68: 72 -> 0).
- Batch 701 (far, 2/4): func_0200dce0 is NitroSDK TP_CalcCalibrateParam:
  SDK shape with CP_SetDiv32_32/CP_WaitDiv/CP_GetDivResult32 inlines,
  widths computed after OS_DisableInterrupts (ry/dy between SetDiv and
  WaitDiv), non-volatile *(u64 *)DIV_DENOM store gives the stm; origin
  scale must be (s16)((t << 2) >> 9) - same lsl9/asr16 as (t<<9)>>16 but
  the s16 web fixes the tail r0/r1 colouring. func_02000e98 is
  MTX_RotAxis33: s64 locals t,ss,xx,yy,zz initialised from s32 (mwcc still
  emits smull), s32 results, operand order x*x*t and t*x*y, '- -cosVal'
  for add order; then search.py order moves matched from 83. Lifetimes-on
  colouring in fecf0: the variable whose first definition is earliest gets
  the higher callee-saved register for its later web; reusing the id
  variable as the first-loop counter fixed id/i2 (16 -> 5) together with
  common_subs off.
- Batch 702 (far, 0/4): Rounded FX products: the macro ((s32)(((s64)(a) *
  (b) + 0x800) >> 12)) always compiles to smull. An inline FX_Mul-style
  helper under #pragma opt_propagation off turns the LAST products of a
  long straight-line block into umull + 2 mla (sign words often spilled).
  The onset moves with how many other inline helpers the function expands:
  making a sin-table lookup helper a macro moved it to the ROM's place in
  func_02043c68 (61 -> 32). Count smull/umull in ROM vs ours first; that
  tells you which form to use. In func_ov000_01ffd46c, u32 locals holding
  s16 sin/cos values, passed to the inline s32 fxm, under propagation off,
  reproduced the ROM's 4 smull + 10 umull split and its 52-byte spill
  frame (236 -> 138). Then declaration order and statement order (P after
  m[0]/m[4]) gave 41. In a loop, an inline fxm with loop_invariants on
  hoists the operand sign-extensions -> umull+mla in the loop. Macro fxm
  with propagation + loop_invariants off restores smull and the hoisted
  0/0x800 constant registers (func_ov000_01ffd29c, 64 -> 17). Note:
  search.py type mode can propose non-value-preserving narrowings (s8 for
  a cosine), so check its best.c.
- Batch 657 (far-big, 0/1): Full state cases and Row0x10 layout agree with
  asm. Volatile index read is necessary to retain409 reload; plain field
  worsens56→62. Branch-local pointers, common_subs and lifetimes do not
  improve56. ROM extracts f80_0 with ASRS; declaring the boolean field
  s32:1 removes two redundant word reloads56→48. All uses are stores or
  boolean tests. Case8001 row prefix pointer(o+index*16) with verified
  fc384/h237a byte offsets improves48→38; no calls or memory accesses
  moved across calls.
- Batch 652 (far-big, 0/1): G3_TexCoord takes full fx32 inputs and packs
  (u16)(s16)(s>>8), as verified in matched020a0a68; passing the cached
  full u0/v0 values fixed the large sprite mismatch while keeping every GX
  write. The callee020859f0 computes luminance from three full s32 channel
  arguments; independent u8 outputs retain the original masks and palette
  stores. Declaring spilled b10,q14,q10,pal in ROM stack order at function
  scope and ordering u0 before v0 fixed most remaining slots/register
  rotation without narrowing arithmetic.
  Full literal audit corrected inherited -11979 to ROM0xffffd2d5
  (-0x2d2b); the superseding final score is15, independently rechecked.
- Batch 661 (far-big, 1/1): Verified Pr{u16a,b} struct assignment; counter
  declared before cursor pointers matches copy loop. Original G-pointer
  reload at k2 store retained through a volatile global-pointer read;
  unsigned bitfield reproduces original bit4 test. ROM switch bodies
  in2,3,5,0,1,4 address order; counter clamp stores at loop exit. With
  lifetimes and strength_reduction off, adding loop_invariants off fixes
  the final two mov#24/literal-load scheduling swaps. All transformations
  checked against ROM and Ghidra; check prints MATCH(0x9e0).
- Batch 638 (far-big, 0/1): Ghidra omitted stack arguments; args
  confirms9/8/11/14 argument call signatures. The third t40 call result
  alone lacks target spill/reload; making entire local volatile reserves
  an extra slot and worsens frame/code.
- Batch 649 (far-big, 0/1): A distinct function-scope byte counter for
  repeated COPY loops preserved the original byte wrap and all
  calls/stores while improving scratch register allocation from156 to103.
  Using the verified entry layout for the final cleanup cursor and an
  explicit goto loop reduced aligned score to100; the exact-size103
  alternative is preserved in hoisted_copy_counter.c.
- Batch 658 (far-big, 0/1): Ghidra case4 and loops crosschecked; no
  missing callargs. Scalar global changed to array[0] improves26→25; typed
  buffer and struct constants stay26; duplicate G base load and four-byte
  shortfall remain. 600s safe-width search2726 variants found propagation
  off plus data_02132bc4 as S[0], improving25→19. Normalized diff confirms
  only array[0] accesses and pragmas changed; no call/order/type changes.
- Batch 650 (far-big, 0/1): The retained case14 rewrite moves only the
  independent h6/ha loads before the h8 load and k subtraction, after
  ec->h2 has already been stored; it preserves all calls and memory
  writes. Actual matched callee sources confirm a u8 id for020d3de4 and
  s16 coordinate parameters for0201ebc8; these declarations are preserved.
- Batch 651 (far-big, 0/1): In the non-0xff branch, ROM leaves the byte
  loaded into r1 and func020cb968 consumes it; that second argument is
  required even though Ghidra omits it. The retained duplicate q->state=st
  is immediate and idempotent on the plain RAM record; no calls or reads
  intervene. The counter/address/declaration moves are independent and do
  not cross call boundaries.
- Batch 660 (far-big, 0/1): Restored case22 e89b4(e2) then e8a70(result);
  callee sources and straight bl chain verify arguments. Random threshold
  comparison is unsigned (bhs), fixed. Lifetimes off229→100; unsigned
  fix100→99. Adding loop_invariants off improves99→91. Explicit goto scans
  preserve one func_020e8b6c test at each loop decision: ROM call
  sites2134c1c/2134c58 and callback-free body paths are saved in
  call_evidence.json. Converted bounded scans/consumption loop retain
  initial branches and identical iteration/call counts. Strength reduction
  off preserves ROM stride8/118 addressing. Verified row-byte array
  access128+row*118+column fixes add operand order; explicit case6 base
  uses32-bit ARM address, with no narrowing. Reused full-width
  cur/lim/entry and char-list temporaries improve91→12 at exactc80 size
  before search. 600s search3546 variants plus300s focused follow-up1683
  variants reached9; retained cleaner equivalent manual spelling of the
  independent adjacent subtraction reorder. No call/store crosses a call.
  Remaining register webs are confined to case7 guard loads and case16
  char-list/key values.
- Batch 639 (far-big, 0/1): A direct-call sequence can be correct while
  fields and stores are wrong: all258 calls matched; independent ASM
  review found wrong field, overlapping tail layout and extra store.
  R.f174/f175 overlap final0x38-stride element padding; union preserves
  layout and f178/f179 position. Ghidra simplified first sa4 OR and flag
  stores; original ASM retained rather than copying simplifications.
- Batch 600 (new-small, 4/4): Ghidra+ROM handle lookup and state-loop
  structure matched with loop_invariants and strength_reduction off;
  shared N entries are40bytes and func_02037604 takes an unsigned byte.
  Euler SMULL-to-UMULL transition is signed64 operand lowering: keep early
  signed32 FX products, then explicit signed64 copies in ROM sign-
  extension order with propagation off. Every multiply still rounds+0x800
  before>>12; each result truncates to signed32. Separate rounded products
  before a sum/subtraction to reproduce scheduling; explicit signed32 zero
  local fixed dd40 register lifetime. Reject u16 trig narrowing: negative
  samples must remain sign-extended.
- Batch 653 (far-big, 0/1): C.col must pack interpolated primary h24 RGB;
  independent h26 channels remain reserved for palette blending. Scalar
  raw-coordinate temporaries preserve the original s32 values. Rejected
  automatically copying c.n=node before matrix/lookup calls: callbacks
  receive &c on earlier iterations and can retain it, so later calls can
  observe premature context updates. Original store timing is preserved in
  the safe442 draft. The literal bx wrapper02017014 forwards a second
  double in r2/r3 to02014eb0(double,double); retaining the two-argument
  declaration is verified by both callee source and ROM saves/reads.
- Batch 659 (far-big, 0/1): ROM stores final object at global+0x887c,
  draft had0x87c; fixed. Loc fields are u16 (ROM ldrh at width call);
  cache image sz8 before020a4120 as ROM does.
  Lifetimes+strength_reduction, reused allocation-size local and
  incrementing idx only on continuation improve432→214; loops/spills
  remain. Adding loop_invariants off improves214→211. 600s search3360
  variants improves211→171 through declaration order only; target function
  body is byte-for-byte identical as source text to reviewed prepared
  body.
- Batch 642 (far-big, 0/1): Mode0 modifies the source palette in all three
  STEP loops. ROM T+4/U+0 store destinations prove the inherited out-
  buffer store was wrong even though correcting it leaves aligned score268
  unchanged. The color-helper hue/saturation constants -11563 (0xffffd2d5)
  and0x1bbb, byte RGB wrap, divide-by-duration then100, and
  transfer/address constants were cross-checked against the ROM.
- Batch 640 (far-big, 0/1): func_02048bb4 immediately calls func_020cb3bc
  without changing r0, proving the preceding func_0205ea6c result is its
  input. Full-width pointer-local alternative changed allocation but did
  not beat125 under focused pragma/mutation search.
- Batch 662 (far-big, 1/1): Restored020e8948(id,v18), verified callee
  consumesr1 and ROM loads stored byte into r1 beforecall. Ghidra case9
  mistakenly reports e88e8(1),(3), whereas ROM uses8,15,16; preserve
  source constants. Strength reduction off with argfix212→147; full jump-
  table dispatch rewrite and lifetime spelling were worse. Explicit goto
  loops preserve exact dynamic test/callback execution: ROM condition
  entries .L_021380c8/.L_0213816c branch to callback bodies
  .L_021380bc/.L_02138160 on zero. Static duplicated C call sites were
  alternative entry/backedge sites, not extra dynamic calls. Full
  evidence: cfg_evidence.json. Restored initial branches of main5-unit and
  reward4-unit/count scans; lifetimes+strength_reduction off gives
  exact0xcf0 size and score79. Audited unused p8/k register parameters are
  assigned before every use. Generated/original prologue overwrites
  incomingr2 at+8 andr3 at+10, with no entry copies. First2 arguments
  and36-byte local frame unchanged. Full audit:
  unused_parameter_audit.json. This documented allocation lever
  improves79→62→21; verified5-byte room/member array indexing fixes two
  add operand swaps21→19. Retain exact-size19 source for search. Reused
  existing pointerp as p8+6c before the reward flag update; no call or
  observable store crosses a call. This preserves ROM base/index schedule
  and reduces19→12. Final Task pointer-context view{pad8;void*arg} matches
  callback func_ov005_02137b14 S7.p at offset8; assigning s1c as a pointer
  instead of integer-indexed array store fixes four task-argument/call
  setup differences12→0. Actual setter remains two arguments; no unused
  extra outgoing arg retained.
- Batch 608 (mid, 3/15): func_020c304c calls actual two-argument62228 with
  live r1=q; verified against the callee definition and ROM. func_0201eb88
  initialises r0/r3 internally via ldmib before UMULL; r3 is not an
  additional argument. Actual func_0201eb88 returns full32 LCG output; u8
  declarations in c4e50/c4f6c corrected to u32 on byte-identical ties. Use
  verified common node/link types for the input node and global list
  heads; ee5f0 allocation swap matched. For a byte-struct copy,
  destination cursor declared before source plus propagation off matched
  ecbb0. Explicit unsigned byte offset plus typed element cursor, with
  strength reduction off, fixed f1f18 copy-loop scratch/saved allocation.
- Batch 643 (far-big, 0/1): Ghidra case0/1 performs each shared state
  transition after its optional emission block; spelling these joins
  explicitly preserves all state/count behavior and improves control-flow
  shape. ROM reads the fb height byte before each quad store block.
  Capturing height before the known inline initq (which evaluates its
  inputs before writing q) removed the48-byte size surplus while
  preserving coordinate widths and all copy calls. Actual02009650 ASM
  initializes r3 with loads or bics before every reachable read; it
  consumes exactly source,destination,count, so the heuristic fourth-
  argument warnings were rejected.
- Batch 641 (far-big, 0/1): Callargs can miss swapped equally typed
  arguments: direct ASM showed buf byte in r2 and zero in r1 at all3
  func_0207db8c sites. Reversing equal-value assignment chains changed
  logical spill allocation and fixed the later0x5c fallback loads/stores
  without widths or call movement. Keeping flags as a local struct
  scored264; separately declared flag locals remained307 after
  pragma/declaration search.
- Batch 610 (mid, 3/12): func_ov013_0213320c: verified third zero argument
  to func_ov013_02134e80 plus m=z-1 declared before p/q pointer locals
  matches the scratch allocation with propagation off.
  func_ov008_021387d0: split signed16 position into existing full32bit r,
  load byte bound through r in condition, then assign i=r at loop
  transition; strength_reduction/lifetimes off matches.
  func_ov013_021362c4: retain redundant type12 else-if and bottom-tested
  callback loop; declare t before r5 and r11 before src/r8/r9 with default
  pragmas.
- Batch 663 (far-big, 0/1): Ghidra truncates case3 and later paths into
  synthetic FUN calls; full asm was reviewed. Restored34c9c(o,h34)/(o,h30)
  dialog handles. Corrected cleanup a=34f90(o,a) and02101b20(12,0);
  combined222→216. Verified cleanup/dialog-call setup is preserved in
  call_evidence.json; lifetimes+loop_invariants off improves216→211
  without source changes. Unused a/i register parameters improve211 to204
  to95. Final generated prologue overwrites incoming r1 at+0x14 and r2
  at+0x20 without entry copies/reads; source definitions dominate every
  use. Original r0 context input and0xcc-byte frame unchanged. Detailed
  unused_parameter_audit.json. Typed only verified scalar D fields at
  original0/1714..1717/18b2..18bc offsets; kept volatile counts, unknown
  tables raw, and helper349ac actual void** cleanup-slot type. No
  call/statement order changes;95→88. Detailed layout_audit.json. Verified
  matched callee02084af8 takes3 meaningful inputs; removed artificial
  fourth zero argument, matching entire startup prefix and improving88
  to83. Callee asm/args evidence retained. Equivalent De Morgan group-mask
  condition preserves short-circuit byte reads and call choice/count while
  restoring ROM body ordering:83 to80, exact0xcc8 size. Search
  budgets600+300+300 seconds;3142+1095+661 variants. Followup automatic
  candidate rejected for moving calls across local flag assignments; final
  pragma/declaration-only661 variants retained reviewed score80 unchanged.
  No further searches. Full case3/late CFG from original asm was used
  despite synthetic FUN/unreachable warnings in Ghidra; all call repairs
  checked against original ROM and actual callees. Remaining differences
  are register allocation/scheduling and their relocation-position
  consequences.
- Batch 609 (mid, 5/15): Verify actual callee reads beyond args hints:
  tested f1c is a22e8 offset; tested depth is 11e04 copy count; a42d0
  conditionally reads live fourth flag1. For b2c0, volatile row-pointer
  and first u16 table reads together matched their ROM order; either alone
  did not. No narrowing was needed. For e4cc, inline global-base f24
  addressing fixed register allocation; volatile neighbouring f1c/f20/f24
  accesses then fixed scheduling. Both were necessary.
- Batch 802 (near, 0/9): Corrected func_ov009_02132fc0 to a20-byte array
  for the proven20-byte loop; offsets,store order and score3 unchanged.
  Ghidra incorrectly marks callees noreturn in ov005_0213563c and
  ov011_0213f77c; full ROM disassembly establishes omitted continuations.
- Batch 800 (near, 0/15): All 15 functions attempted in address order
  using cached Ghidra plus ROM asm/args and prior-attempt records; all
  source hashes remain unchanged. Bounded search.py --time 90 -j 2
  baseline sweeps and targeted safe manual candidates did not improve
  total aligned score 42. Ghidra extra arguments on func_02056fb4 final
  func_0205691c call are adjacent caller stack locals; callee ROM reads
  only the fifth stack argument.
- Batch 801 (near, 0/15): All15 functions received cached Ghidra, ROM
  asm/args and history review, 90s/j2 bounded search, final aligned score
  and fresh check. No new matches. func_02098fec must preserve a full
  pointer: corrected u8 local and pointer-valued callee prototypes. ROM
  preserves r0 in r5, copy uses it as destination and ba740 dereferences
  it. Correct score8 supersedes invalid score1. RNG0201eb88 r3 is loaded
  by ldmib before use; copy02009650 incoming r3 is overwritten on every
  reading path. Neither warning justifies adding arguments.
- Batch 611 (far, 3/12): One new match; two batch 701 matches were
  already registered. Ghidra omitted the reachable r9 retry path
  in26fa0 and many GX writes in3f708; ASM remains authoritative. 32f64
  needs opt_dead_code off with the structured empty for-loop; goto form
  deleted it. Typed header/offset/next-slot views preserve verified loads
  and full indexes. MATCH36454: a full u32 inverse-weight word cast s32
  before products, verified MUL/MLA operand order, delayed g definition
  and explicit late u8 alpha input reproduce lr/ip reuse with propagation
  off; no forwarded-word narrowing.
- Batch 822 (far-big, 0/1): Full1800-second search retained baseline33;
  exactsize and132calloffsets/targets verified.
- Batch 823 (far-big, 0/1): Four key arguments now match actualROM
  calleecontracts; preserve per-iteration palette-count reread.
- Batch 824 (far-big, 0/1): All26calls and12allocation/init arms verified;
  full1800-second search retained183.
- Batch 803 (mid, 0/15): All15 functions have cached Ghidra, ROM
  asm/args/history review, completed bounded90s/j2 searches, fresh final
  score/check and current-source hashes. No newly found matches.
  func_02036454 arrived already matched and registered from merged main;
  its fresh MATCH proof is preserved separately from new work. Preserved
  verified02035660 extern return void->s32 in02032f64, unchanged score6.
  Automatic0202d250 u8 w3 cost7 candidate rejected; valid full-width
  source stays8.
- Batch 804 (mid, 1/15): All15 assigned functions received ROM/Ghidra
  review, manual hypotheses and completed bounded searches. Searches
  preserve full-width inputs and prior semantic repairs; no compiler
  override or permuter used. func_02050fd8: single cached f680 mode
  restores the ROM load reuse, reducing8to4 with original size;
  mode_cache_evidence.txt proves no intervening write/call/volatile read.
  func_0205c400 matched: actual full-word callee declarations plus
  explicit(s8)(u8)col preserve ROM and255/lsl24/asr24; cnt declared after
  col and loop_invariants off fix allocation.
- Batch 821 (far-big, 0/1): A hoisted zero used by a 64-bit loop
  comparison can spill the va-argument cursor across a whole formatter;
  explicit high/low tests restored r11 and removed108 bytes in this draft.
  Convert signed integer loads to an unsigned64 magnitude before
  complement-plus-one: the inherited draft overflows for INT64_MIN, while
  the revised draft passes the UBSan golden case. Reusing a dead radix
  temporary in the hexadecimal loop changed scratch coloring throughout
  the parser; preserve signed width handling when reviewing automatic type
  suggestions.
- Batch 825 (far-big, 0/1): A typed P4 cursor held across the four
  coordinate-division calls reproduces the ROM loop shape and improves
  register allocation. The rectangle count is a byte with no verified
  signed-byte bound; retain a counter that handles values through 255. Use
  raw match.py scores in records. Search cost also penalizes size and can
  prefer a candidate with a worse raw score.
- Batch 826 (far-big, 0/1): Separate field-plane views plus strength
  reduction off restored the ROM index strides and stack frame. The inline
  rounded FX helper keeps signed products; explicit unsigned wrapping
  preserves ARM negation and subtraction behavior. Canonical descriptor
  and matrix initialization and a separate rotated counter reduced
  allocation differences; no new exact match.
- Batch 827 (far-big, 0/1): A callback argument that looks unused at one
  indirect site can still be consumed by registered targets; verify setter
  and consumer ROM code. The signed cursor is range-safe when the unsigned
  loop bound is count >> 1, at most INT_MAX; sharing the source variable
  reproduces the ROM r5 web. Split mask operations and range-proven
  channel types helped allocation; keep context handles and products full
  width.
- Batch 809 (far, 0/12): All 12 functions were attempted and audited
  against cached Ghidra plus complete ROM assembly. Six retained drafts
  improve the aligned score total from 829 to 742; none is an exact MATCH.
  Seven starting sources were imported by the parent from agent/main-
  leftovers. Their initial scores and semantic work are inherited; only
  changes against the saved initial.c snapshots are credited here. Narrow
  types were accepted only with value-range proof. Rejected signed-byte
  dimensions, truncated texture x, narrowed incoming p1/font state and
  narrowed high-bit flags. Ghidra omits repeated GX writes, so ROM was
  authoritative.
- Batch 810 (far, 2/12): A full-word coordinate local shared by the
  comparison and call argument removed an extra reload; natural x/y
  capture order and common_subs off matched func_02074740. Default
  lifetimes with the reused local declared ahead of parameter copies
  matched func_02082f30; the other three optimization pragmas remain off.
  Search cost includes size penalties; report scores are fresh raw
  match.py scores. Reject lower search variants that narrow full
  addresses, object handles or allocation sizes.
- Batch 814 (far, 1/12): Bounds loops can require canonical goto-test
  shape, y loads delayed until after x extrema, strength_reduction off,
  default lifetimes and counter declaration before extrema:34c18
  matches0x168. Check original reaching registers and the actual
  callee:37538 omitted both live020a362c arguments; the second is stored
  as a copy destination. Mixed signed/unsigned clamp sums need an explicit
  signed32 cast to retain signed ROM GT comparison; reject search-induced
  coordinate/trig narrowing.
- Batch 817 (far, 3/12): Actual callee proofs repaired two omitted values:
  the signed-division denominator and the amount passed to020bd290. Ghidra
  can omit these, or falsely mark a returning helper noreturn.
  For0213cb64, context+i*24 followed by fields at a58/a6c and an explicit
  reused off local matched. For0213c4cc, a verified two-halfword aggregate
  copy plus lifetimes off and k declared last matched. Reject lower-score
  narrowing that changes reachable byte values: signed discriminator to
  u16 in0213b554, and the initial full-u8 return narrowed to s8
  in02135004. Safe restores still improved both.
- Batch 819 (far, 2/12): opt_lifetimes off alone completed exact matches
  for the saved cursor/parameter swaps in b340 and 33898. Read actual
  callee instructions and forward previous call results explicitly;
  020b38ec also requires the zero left by its preceding halfword store. Do
  not accept automatic narrowing without a ROM/callee bound; two native
  CLZ sites in 3429c are classified as ASM by fixed-compiler/no-inline-ASM
  policy after bounded probes found no supported builtin.
- Batch 820 (far, 1/11): One new match func_ov011_02140904; it remains NEW
  even if parent registers it before this report. Preserved ROM pointer
  snapshot and corrected case400 return despite codegen difficulty.
  Rejected automatic narrowing of full-word address-taken outputs. Ghidra
  stops early at falsely noreturn 020b4e18; RNG and copy-helper r3
  warnings were checked against reaching definitions. I820_1 inherited
  field-copy defect corrected after independent review; earlier all-fields
  assertion superseded. Other10 source hashes unchanged,40904 stays NEW.
  Current raw total443.
- Batch 828 (far-big, 0/1): Read Ghidra first, then fullASM: it omitted
  real signed delta and descriptor inputs. Full typed0x160descriptor and
  Q0x10 layouts verified. Array/declaration and independentlocal-store
  ordering reduced complete valid340seed to196, preserving43callsequence,
  sixargs and ownershippaths.
- Batch 805 (mid, 0/15): All 15 drafts and callee contracts reviewed;
  required 600-second-budget searches and final source hash/score/check
  verification completed. No matches or retained source changes; two
  lower-cost search variants increased aligned score and were rejected.
- Batch 806 (mid, 1/15): All 15 drafts and callee contracts reviewed;
  required 600-second-budget searches and final source hash/score/check
  verification completed. Reversing both unsigned address-addition
  operands matched func_020ea1f8 (8 to 0; 796 bytes), already landed on
  main7557bed; other 14 drafts retained unchanged.
- Batch 807 (mid, 0/15): All 15 drafts and actual callee contracts
  reviewed; required 600-second-budget searches completed (63,755
  variants), with final source hash/score/check verification. No matches
  or retained source changes; total aligned score remains 154. Existing
  migrated repairs preserved; automatic type narrowing excluded.
- Batch 915 (far-big, 0/1): Preserve the formatter return width: automatic
  narrowing to u8 changed a 300-character result from 300 to 44. Batch 915
  retained score 27 after 10,012 search variants and seven additional
  manual variants; evidence is in
  build/reports/round_915_946/915/evidence.json.
- Batch 916 (far-big, 0/1): Argument diagnostics can count double ABI
  words as separate arguments: sqrt uses r0/r1 for one double, while
  scalbn uses r0/r1 for its double and r2 for its integer. Check the
  actual ABI before adding parameters. New variant scores and the
  completed search are recorded in
  build/reports/round_915_946/916/evidence.json.
- Batch 917 (far-big, 0/1): Splitting disjoint cleanup/active pointer
  locals and naming the per-iteration velocity vector address reduced this
  draft by 15 aligned units without changing behavior. Keep the outer list
  index unsigned: automatic signed-byte changes alter indices 128–255.
  Detailed source hashes, new-versus-prior work, candidate rejection and
  full search evidence are in
  build/reports/round_915_946/917/evidence.json.
- Batch 808 (far, 0/12): All 12 drafts audited against Ghidra, original
  assembly and actual callee inputs; required searches and final source
  hash/score/check verification completed. Four retained improvements:
  0202be28 26 to 24; 02033a34 corrected missing angle inputs, invalid 28
  to valid 22; 02040d84 explicit fourth copy-length argument and channel
  order, 31 to 7; 02043c68 early signed64 weight copies, 23 to 18. No
  MATCH. All full parameter and signed arithmetic domains retained;
  repeated GX writes preserved. Protected-domain searches exhausted
  naturally for the last two unchanged functions.
- Batch 811 (far, 0/12): All 12 functions audited against original
  assembly, Ghidra and actual callee bodies; 12 required 600-second-budget
  searches completed (10 investigator, 2 parent), with final source
  hash/score/check verification. Six retained improvements: b3208 81 to
  68; c4364 valid163 to119; c59e4 124 to110; c84f4 103 to85; d4be0 missing
  texture-index input repaired, invalid229 tovalid214; de878 31 to27. No
  MATCH. Migrated positive-only guard/object-input repair preserved.
  Paired RAM loads verified against original ordering/disjoint regions;
  full return declarations and every repeated GX command retained.
- Batch 812 (far, 2/12): All 12 functions audited and required searches
  completed; final source hash/score/check and callee/layout verification
  passed. Two new matches f8434(584 bytes) and fd510(700 bytes) already
  passed the full ROM gate on main30982b3. Six mandatory semantic repairs
  preserved: full-word state guard, live widget inputs, face4-to-ba308
  ownership chain, branch-specific resource count1, signed-halfword fc330
  input, and4096.0 animation scale. Seven unmatched drafts changed; three
  valid baselines retained. One interrupted search has no completion
  credit and unknown child termination/count; exact logged source replay
  was reviewed and followed by a completed600-second run. Parent handoff
  searches are separately recorded.
- Batch 813 (far, 0/12): All 12 functions audited and required600-second-
  budget searches completed, with final source hash/score/check
  verification; no MATCH. Seven lower-scoring drafts and four same-score
  arithmetic corrections retained; one valid baseline unchanged. Explicit
  u64 division return pair preserves quotient/remainder and wrapped-zero
  divisor behavior; unsigned coordinate promotion preserves full input
  words. Numeric23df and actual ITCM symbol/handle inputs restored.
  Original vertex read/write order, repeated GX commands and full word
  packing retained. Original conditional uninitialized cursor-output paths
  in c3f8/cab4 preserved; no invented initialization or unconditional
  definedness claim.
- Batch 918 (far-big, 0/1): Detailed new-versus-prior attempts, source
  hashes, full control-flow/ABI audit and complete search evidence are in
  build/reports/round_915_946/918/evidence.json. No compiler override was
  changed; this function uses sp1p5.
- Batch 919 (far-big, 0/1): A computed private stack offset can be reused
  for its immediate switch while retaining later forced reloads; explicit
  rectangle views then reproduced the ROM load/store addressing without
  narrowing values or changing alias behavior. Full new-versus-prior
  attempts, source hashes, search evidence and independent review are
  under build/reports/round_915_946/919/.
- Batch 920 (far-big, 0/1): Detailed new-versus-prior variants, unchanged
  source hashes, full audit and required search evidence are in
  build/reports/round_915_946/920/evidence.json.
- Batch 921 (far-big, 0/1): Detailed initial/final hashes, new-versus-
  prior variants, full search log, exhaustive shift evidence and
  independent review are in build/reports/round_915_946/921/evidence.json.
- Batch 815 (far, 2/12): All 12 functions covered from full ASM, cached
  Ghidra and actual callee bodies; all required chosen-seed --time600 -j2
  searches completed naturally. Two new MATCHes total868 bytes: c5d4 and
  c98c. Parent copied all twelve chosen hashes; own jobs closed. b858
  initial209 draft was semantically invalid: preserve both corrected
  spline argument orders, per-segment threshold reset and duplicate float
  subtractions. Valid selected seed166 improves to96. Keep full-word
  domains and exact float grouping. Signed counter reuse and a full
  signed-range enum can recover register webs without narrowing input
  values.
- Batch 818 (far, 5/12): Five exact matches (2212 bytes); aligned524->209
  across12 functions. All required searches and two near refinements
  completed; detailed evidence remains in build/reports/codex_a_work/818/.
  Split a reused pointer between sequential scan phases while preserving
  each original condition-label reload: 380c8 5->0 and38278 3->0. Preserve
  actual nested tail-wrapper arguments and alias-sensitive source-before-
  destination halfword accesses. Original conditional uninitialized-local
  paths in380c8/39868 remain explicit in evidence.
- Batch 816 (far, 2/12): Two new matches: func_ov004_02135920 (0xb8) and
  func_ov004_02136634 (0x288), total832bytes. All12 functions audited; ten
  valid unmatched drafts retained. Twelve primary --time600 -j2 searches
  plus one separately parent-authorized35920 refinement; 38,494
  variants,5235.32316275 aggregate seconds. Each executor lane serial; all
  jobs closed. Detailed immutable evidence:
  build/reports/codex_a_work/816/investigation.json. Full ASM repaired
  missing fourth rendererflag1 and live returned-word chains; cached
  Ghidra false memset noreturn and dropped callee arguments rejected. Full
  parameter/global domains, heap offsets, callbacks, ownership and MMIO
  widths/order retained. Function37d90 has18 compiled staticcalls versus15
  ROM from duplicated initial loop tests; dynamic count-getter
  frequency/CFG verified. Other selected static call sequences equal.
  Parent merged compiler-override workflow during running searches:
  original launch hashes retained against snapshot; final current-tool
  score/check/diff/hash passed for all12 using2.0/sp1p5. Source
  copies/registrations/commits parent-only.
- Batch 922 (far-big, 0/1): Detailed initial/final hashes, distinct new-
  versus-prior attempts, full search log, layout/call evidence and
  independent review are in build/reports/round_915_946/922/evidence.json.
- Batch 923 (far-big, 0/1): Detailed initial/final source hashes, distinct
  new-versus-prior attempts, actual-callee evidence and required search
  log are in build/reports/round_915_946/923/evidence.json. Observed log
  wall time exceeds the requested search budget; exact timestamps and
  timing limitation are recorded in the local evidence.
- Batch 924 (far-big, 0/1): Initial/intermediate/final hashes and scores,
  distinct new-versus-prior variants, full search log and independent
  semantic review are in build/reports/round_915_946/924/evidence.json.
- Batch 925 (far-big, 0/1): Detailed original/corrected/final hashes,
  invalid-baseline reasoning, full ASM/ABI audit, search rejections and
  independent exact-hash gate review are in
  build/reports/round_915_946/925/evidence.json. When CMPNE follows LSRS,
  track the incoming Z flag: BEQ can skip both the flag-clear path and the
  equal-type path.
- Batch 902 (near, 2/10): For ov007_0213dca8, the helper is proven to
  return 0..255: direct branch-local u16 output stores remove an
  artificial signed temporary and let the compiler merge the common store,
  while preserving the saved byte and alias-sensitive store order. This
  matched 152 bytes. Validate declared output capacity and full-word ABI
  against actual callees: the first function needs three 12-byte records,
  and literal-tail wrappers can consume arguments or return live words
  omitted by current C prototypes. Do not restore a narrowed input for a
  lower score. For catalog-dependent bounds, verify original resource data
  and helper behavior before adding guards or narrowing fields. Preserve
  persistent buffers and side-effecting repeated calls.
- Batch 926 (far-big, 0/1): Detailed unchanged source hashes, new-versus-
  prior variants, full call/layout audit and required search log are in
  build/reports/round_915_946/926/evidence.json. The permitted permuter
  follow-up, exact exit/timing, frozen candidates, raw/check logs, hashes
  and semantic audits are in
  build/reports/round_915_946/926/permuter600/summary.json and
  candidate_audits.json. Source SHA-256 remains
  5a46c8a21c0853bd074dc8cf47ad8f8313c0bf9550eb7ee9184cd1a29d987cae at raw
  25 and exact ROM size 0xb7c.
- Batch 927 (far-big, 0/1): Exact initial/final hashes, full
  ASM/Ghidra/call/layout audit, prior-versus-new probes, both launched
  tool snapshots, logs, exit statuses and independent reviews are in
  build/reports/round_915_946/927/evidence.json. Final SHA-256:
  34291bf0b3440b89578a24f6f619c3ed1ff570625c77a7e0b9f8f228a1843fa8. No
  owned processes remain. The original run used the pre-update defaults
  pragma,type,order,decl,mutate and completed 1,803.429 seconds. The later
  pass requested only the new wide mode. Raw match.py scores, weighted
  search costs and natural finite-search completion are recorded
  separately. Private padding requires checking all member-pointer escapes
  and whole-object observers. Full-width local spelling changes require
  target compiler width/signedness checks and all-use review; neither
  permits unsupported parameter or shared-index narrowing.
- Batch 928 (far-big, 0/1): Detailed initial/final hashes, prior-versus-
  new probes, all three run histories, actual modes/freezes, tool
  snapshots, count limitations, exit statuses and exact-hash independent
  reviews are in build/reports/round_915_946/928/evidence.json. Final
  SHA-256:
  60ff22a6909b470d825cc9806a9b8024566df81507c8790e1e696a85beb8f278. No
  owned processes remain. The required structural run used default modes
  pragma,type,wide,order,decl,mutate with --freeze v34,x,y,v,w and no
  parameter/return mutation. The actual supplementary no-freeze wide
  command completed before the later freeze-flag refinement; all history
  is preserved and no exact-source rerun was performed. A cast to a
  bitfield overlay can create redundant stack-address temporaries. An
  explicit same-offset union can remove them while preserving payloads and
  widths; verify layouts, whole-object users and all bit patterns before
  adoption.
- Batch 929 (far-big, 0/1): Initial/final hashes, source provenance,
  prior-versus-new probes, complete run command and timing, tool
  snapshots, type ranges, final checks, and exact-hash independent reviews
  are in build/reports/round_915_946/929/evidence.json. Final SHA-256:
  8a384a464a698d29ed0d1fb92065c86664ad4d261517b198e142cb1a845a2cf8. All
  owned processes have exited. Callback waits must distinguish a
  condition-first loop from a mandatory first yield. Inspect the entry
  branch and callback-visible state; a superficially similar do/while can
  change null or already-ready paths. MWCC may duplicate predicate calls
  for ordinary while loops. Explicit goto forms can restore ROM call
  geometry. Search internal cost includes a size penalty, so compare raw
  match.py scores before adopting a generated best.
- Batch 930 (far-big, 0/1): Initial/final hashes, exact commands and
  checkpoint provenance, prior-versus-new probes, full-byte alias range
  proof, all tool snapshots, type/wide compiler checks, exact-hash
  reviews, and final validation are in
  build/reports/round_915_946/930/evidence.json. Final SHA-256:
  a990a26e3067bcdd9171f0172b2378cd4f128cc8c03f441c28917611ea430a7b. All
  owned processes have exited. Keep address-taken byte output snapshots
  separate from private clamp copies. Clamp copies after rate
  recomputation, preserving byte wrap, source-palette writes and
  parameter/global reload timing. A bounded channel value can still change
  signed division when respelled unsigned. Explicit signed differences and
  actual runtime-helper audits protect type alternatives. Macro-hidden
  output addresses require explicit freezes in this captured search
  implementation.
- Batch 900 (near, 1/15): Preserve full byte row counts with complete
  object views at the original pointer-table offsets; a one-element
  trailing flag array was too small. Signed halfword grid scaling by32 can
  use bounded multiplication instead of a negative signed left shift. No
  new matches; one preexisting match preserved. Restored native
  func_02029ef0 now has its own completed selected-spelling600-budget
  search; unchanged source scores2 under the new accepted-line scorer
  versus3 previously. This is scorer normalization, not a new source
  improvement.
- Batch 901 (near, 2/15): Keep full input words through bounds checks and
  packing. Unsigned additions before original halfword stores preserve
  word wrapping; signed-halfword coordinate multiplication by4096 stays
  within signed32. No new matches; two preexisting matches preserved.
- Batch 931 (far-big, 0/1): Current versus older frozen initial hashes,
  final source hash, all commands and checkpoint/history provenance, tool
  snapshots, bounded probe accounting, type range/compiler proofs, exact-
  hash reviews, and final checks are in
  build/reports/round_915_946/931/evidence.json. Final SHA-256:
  ad47d72baf1e80d0f2e9f3a979d1183721077648009731c0a7a02734d87904b3. All
  owned processes have exited. Preserve every ordered MMIO write; Ghidra
  can omit vertex writes. For signed halfword texture coordinates, express
  low-32-bit LSL and target ASR explicitly, and cast high packed lanes to
  u32 before shifting. A small declared cell table does not prove the
  caller byte bound. Retain full byte count/index wrap and signed-halfword
  fields; freeze unsafe alternatives and prove the exact offered scalar
  scope before searching.
- Batch 903 (mid, 0/15): Match original machine behavior under fixed
  mwccarm; do not add portable-C guards that worsen score when original
  ARM word arithmetic/shifts already preserve behavior. Actual helper ABI
  and effects govern hidden-result structs, eight/twelve-word renderer
  calls, indirect callbacks and cleanup/reload order; preserve original
  conditional-uninitialized fields and aliases. All15 chosen seeds
  received one serial600-second/-j2 safe search; natural exhaustion counts
  as completion. Last3 add authorized full32 local wide mode with explicit
  freezes. Workflow merges changed tool hashes during fourth/twelfth runs;
  fresh final checks use current tools/sp1p5, transitions recorded. The
  three restored native spellings now each have completed selected-
  source600-budget searches. All15 final source hashes and current-scorer
  score/check outputs verified; numerical reclassification is separate
  from source changes.
- Batch 905 (mid, 1/15): Retain the lowest valid aligned score: weighted
  automatic winners11/-4 and10/+8 lose to valid baselines10/-8 and9/+16.
  Preserve actual nested-call ABI and conditional untouched outputs; full
  original ASM overrides Ghidra signatures and heuristic hidden-argument
  warnings. Current-tool final checks preserve all14 own sources.
  Upstream98fec is independently parent-verified MATCH124B, with no new A
  credit.
- Batch 904 (mid, 1/15): All15 covered; existingregistered660-byte sp1p6
  MATCH separatelypreserved, no newcredit. One serial600-second-budget/-j2
  safemode search per14unmatched seeds; new/reusedcounts
  separatelyrecorded. Fixedmwcc originalmachinebehavior controls validity;
  portability-only signedoverflow rewrites do not forcebaseline
  replacement. Validbaselines win ties. Actualcallee ABI reviewed,
  including source-first09650 and SIX/NINE/ELEVENword calls;
  originalconditionaluninitialized andcapacitylimitations preserved. After
  explicit resume, all15 current source hashes equal reviewed selected
  candidates; fresh current-tool score/check passed unchanged. All14 pre-
  pause searches reused honestly with zero new searches/variants after
  resume; 909 remains prepared and unstarted pending root refill.
- Batch 906 (mid, 0/15): Select lowest valid fixed-mwcc machine-equivalent
  draft, preserving original fullword/byte register-shift behavior, ABI,
  aliases and accesses; do not require portability-only rewrites. Actual
  helper ABI and effects govern hidden-result structs, eight/twelve-word
  renderer calls, indirect callbacks and cleanup/reload order; preserve
  original conditional-uninitialized fields and aliases. All fifteen
  selected seeds received required600-second-budget/-j2 safe searches
  using pragma/wide/order/decl/mutate; natural exhaustion counts. Sixteen
  total runs include the earlier bdd30 guarded10 auxiliary run plus the
  separate selected raw6 run after fixedcompiler policy correction.
  EarlierClaude180s evidence has no new time/variant credit. Tool merges
  recorded by exact launch/after/final hashes.
- Batch 907 (mid, 0/15): Independent local descriptor h0/h2/h4
  initialization order reduced ov003_02137538 from17 to13 at exactsize
  without changing escaping fields, calls, aliases or waits. Use full ASM
  when Ghidra truncates at a falsely non-returning helper; refreshed full
  ov004_02136d70 pseudocode confirms the existing complete
  resource/wait/cleanup draft. Actual signatures override inferred
  pseudocode argument counts. All15 selected functions have completed
  required-budget safe searches and source-bound parent checks.
  Interrupted d528 run was preserved and completed with a remaining-budget
  cache-backed continuation; no duplicate full-run credit. No new matches.
  For020fe260, completed600-second/2396-variant sweep is bound to
  unchanged source by checkpoint, shared run history and coverage audit.
  Original launch command/PID/start/end telemetry was not persisted; this
  is a metadata limitation, not missing search coverage.
- Batch 914 (far, 0/1): Ghidra signatures and hidden-register warnings
  require actual reaching-definition checks. Preserve native signed-
  halfword state/timer semantics and earlier verified semantic repairs; do
  not initialize unchecked original paths or add portability-only guards.
- Batch 908 (mid, 0/12): Preserve fullword domains: signed32-range enum
  local can change allocation while retaining every value; unsafe prior
  midpoint narrowing remains rejected. Lowest valid aligned score wins;
  valid baseline wins aligned ties. Weighted/raw candidates were read and
  fresh score/check/hash verified before selection. ad48 coverage combines
  preserved interrupted309s checkpoint with documented equivalent-tool300s
  continuation; aggregate runtime/new-variant totals are conservative
  lower bounds. Current-scorer baseline total158 to selected137: ad48
  16to14,40fd0 16to2,33088 20to15. Other score changes reflect scorer
  corrections and unchanged source hashes, not source improvements. All12
  selected sources have parent hash-bound checks; no new matches.
  fresh final checks use current tools/sp1p5, transitions recorded.
- Batch 934 (far-big, 0/1): Evidence, exact source/tool hashes, commands,
  parser/range proofs, reviews and final checks are in
  build/reports/round_915_946/934/evidence.json. Final SHA-256:
  9d520385c74302ac84a568dc8d209c6a0911afb4a3d852a257eb01bcfca0f059. All
  owned processes have exited. The earlier368.672-second run was
  superseded at coordinator request for a tool/records merge; its last
  checkpoint was1533 evaluations, final total unknown, and it is not
  counted as the completed full pass. Check actual runtime helper
  contracts and load widths: unsigned division returns numerator for
  divisor0, and all relevant IDs are zero-extended halfwords. Keep signed
  effect STRH truncation before negative tests/ASR. The actual02070acc
  return count is proved0..4; the inherited conditional entry-r6
  forwarding limitation is separate. The count was conservatively frozen.
  Preserve full-domain handles, signed halfwords and pre-clamp sums, and
  distinguish internal size cost from raw score.
- Batch 933 (far-big, 0/1): Exact source/tool hashes, initial metric
  provenance, commands, prior-versus-new probe inventory, range/compiler
  proofs, independent reviews, full-run checkpoints/history and final
  checks are in build/reports/round_915_946/933/evidence.json. Final
  SHA-256:
  14253e386d744ddc954f20b19efa66ed8ecf1de9ea954b0ef001c9f3f4e4e503. All
  owned processes have exited. Preserve the actual ROM arithmetic: use
  unsigned low-word shifts before fixed-compiler signed ASR, retain full-
  word hardware-divider returns and signed division by 10, and define
  potentially overflowing additions without assuming global-state bounds.
  Case 6 passes index * 40 + 28 as x, not a field load. A reused loop
  index reaches 255 even though the final loop reaches only 9; freeze its
  unsafe alternatives. Preserve all four vector payloads and ordered
  volatile polling loads.
- Batch 932 (far-big, 0/1): Under opt_lifetimes off a user variable
  assigned a loop-hoisted constant (r9 = 0; if (...) r9 = 4; inside a
  loop) is coalesced with the compiler temp and coloured first, taking the
  lowest callee-saved register from every other variable; a block-scoped
  temp for the flag fixed it (231 -> 167). A signed local passed to an
  unsigned callee parameter (s32 r6 to func_020a6b64(u32)) is coloured
  after variables declared later than it; declaring the parameter s32
  restored declaration-order colouring. A global pointer the ROM loads at
  the top of a block, even though only one leaf uses it, is a block local
  assigned there (g = FC;). That also let both arms' identical first load
  hoist above the branch and closed a 4-byte size gap (167 -> 85). `x->f =
  (c == 1) ? 5 : 1;` put the selected value in r1 and hoisted the next
  pool load; plain `if (c == 1) x->f = 5; else x->f = 1;` gave the ROM's
  eq-first select in r0 with a single strb (51 -> 33). Tool issues:
  search.py typedef_names() takes a local `struct {...} w;` for a type
  name, so w.* accesses are invisible to its dependency checks. Its order
  mode then moved `w.a.a = 2;` past `func_0204af24(w.buf34, &w.a)`, a
  behaviour change it accepted as cost 50; that run was discarded and the
  struct type named (W) for the second run. match.py objdump_words() runs
  objdump without -z, so a run of zero (unrelocated) pool words in a mid-
  function pool collapses and shifts the side-by-side. That adds about 18
  score units here: score 33 is 15 differing instructions (check: 18 units
  = 15 instructions + 3 relocation sites).
- Batch 909 (far, 0/12): All 12 far functions are covered; no new or
  preexisting matches. Twelve primary searches and one required search on
  the new selected spelling used a600-second budget, safe modes and -j2.
  All13 ran serially and closed naturally; primary and supplemental
  provenance are preserved separately. func_0204b7cc improved from36/-4
  to24/exact by restoring the original full-word ID reload at ROM+18.
  All23 ordered32-bit GX writes and original call contracts remain. Parent
  independently verified and committed807e5fa. Selected func_0203f708 raw
  baseline96/-4 over the valid weighted97/exact candidate: lowest valid
  aligned score and baseline ties take precedence. Tool diagnostic changes
  are recorded separately from source improvements. Existing full input
  domains, aliases, call effects and conditional uninitialized-
  output/extent limitations are preserved.
- Batch 935 (far-big, 0/1): Exact hashes, commands, prior-versus-new
  variants, semantic/range/compiler reviews, checkpoints/history and final
  checks are in build/reports/round_915_946/935/evidence.json. Final
  SHA-256:
  2736a5cb6109bafb58d26c26cdc1421afe1eb1fb49e3eb58b928d389ac9dfb4e. All
  owned processes are closed. The earlier 908.644405-second run was
  superseded for the lower structural seed; its last checkpoint was 3357
  evaluations at 906 seconds, final total unknown, and it is not counted
  as a completed full pass. The 12 captured source-tool files and seed
  stayed fixed, but shared wibo changed during the fresh run and the
  history fingerprint excludes executables. Saved runtime hashes/timing
  and isolated stock/new comparisons show identical entire objects for the
  seed and all eight allowed alternatives. The final retained source also
  passed fresh whole-object, code/relocation, raw-52 and NO MATCH checks
  under both stock and replacement runtimes. Preserve conditional next-
  link reads and distinct private spill webs when the ROM has them. A
  declared 18-entry table does not prove the linked-list count bound;
  reused i reaches 256. Macro-hidden output pointers require full-word
  storage. Actual output helpers initialize every normal-return pointer,
  and the custom copy takes source, destination and length; no invented
  zero, fourth argument or allocation guard is added.
- Batch 940 (far-big, 0/1): mwcc statement weights for spill cost come
  from syntactic loops: for/while/do bodies get curstmtvalue x8, goto-form
  loops x1 (frontend CFunc.c in ~/misc-repos/mwccarm-re/third_party/mwcc,
  a PPC mwcc decomp whose Coloring.c/SpillCode.c also show the min
  spill_cost/degree spill choice and lowest-colour select). Turning goto
  loops into while/for, where the ROM shape allows, changes which
  variables spill. A counting loop with a constant init is always rotated
  (guard plus bottom bgt/cmp r1, r0, lsr #16), so loops the ROM enters
  with `b cond` and a constant-initialised counter must stay goto-form.
  Stack slot order under opt_lifetimes off: non-register locals (structs,
  arrays, volatile locals) sit at the top in reverse declaration order.
  Below them come spilled user variables in reverse declaration order,
  then spilled compiler temps in vreg (creation) order, per spill round,
  with later rounds higher. A slot out of declaration sequence means a
  temp or a later round, not a declaration-order problem (example: a u8
  local that copy propagation removed became a temp in an early round at
  the bottom of the frame). DWARF (match.py regs / regvars.variables)
  omits temps and gives each user variable's slot, which makes this easy
  to read off. The smull->umull+2mla onset in a long straight-line block
  of inline fxm products depends on what comes before it in the same block
  (synthetic tests: each preceding statement or call moves it earlier;
  statements after it and if-blocks do not). A single-use s32 local that
  copy propagation removes contributes nothing; declared as a full-range
  enum (search.py wide mode) it stays and moved the onset by one (204 ->
  85). Count smull/umull in the ROM against ours first. The spill choice
  between two call-crossing values (lvv vs d here) is a cost/degree near-
  tie; extending another variable's live range across a nearby call tipped
  it.
- Batch 939 (far-big, 0/1): Under opt_lifetimes off in func_020e40bc only
  some locals follow declaration order (pool/r6/q). Others (n, base) never
  move with declaration position. A semantics-changing probe (an extra use
  at the loop end, or a dropped use) shows which variable's liveness or
  cost drives the colouring before you spend time on permutations. A local
  assigned only inside `if (flag)` but read unconditionally later (here
  pool) is live from function entry. That interferes with the param copies
  (mp lost r5); adding `pool = 0` fixes the colours but emits an extra
  mov. match.py align: useful. All 10 listed runs were real and pointed at
  the right source lines (4 cmp/moveq runs = one reused local, the and
  #255 = case-4 duplicated u32 store, case-15 hoist/schedule). It cannot
  see register-class problems, which made up most of the remaining score
  once the shape matched. It names the extra pool word but gives no hint
  that neighbour+offset cannot produce it for an indexed load base.
  Running it on a scratch file needs copying the file into src/ (it has no
  file argument, unlike check/score).
- Batch 937 (far-big, 1/1): func_020d29d4 (lifetimes off, 0xfc8):
  declaration order had no effect; the register web came from which
  variables are the same local. Reusing one u8 i for case 4's inner j and
  cases 7/8's counter (the ROM keeps all in sl) took 65 -> 5; case 4's
  outer idx stays separate. COPY loops: a block-local destination (or
  writing bufs[k][j] = e->p4[j] directly, so the bufs[k] load is a temp)
  instead of a function-scope d fixed the copy-offset and copy_j+1 temp
  registers (103 -> 74). Keep the dead function-scope d = 0 stores:
  removing them scored 252. Cleanup with two hoisted bases and a second
  i*20 mul after the first store: with propagation off, reuse dead locals
  e = self+0x220 and it = self+0x224 as the bases, and compute void **pp =
  (void **)(base + i*0x14) before the call, then store *pp = 0. Fresh
  b4/b8 locals stopped at 5 (r8/r9 swap).
- Batch 941 (far-big, 0/1): Exact hashes, prior-versus-new variants, full
  control/callee/layout/alias audits, range/compiler proofs, tool/runtime
  snapshots, commands, checkpoints/history and final checks are in
  build/reports/round_915_946/941/evidence.json. Final SHA-256:
  dd2cb1d88d65db671c4843c6e59923ced6b85f0a0a3e5131b034061123da525e. All
  owned processes and wrappers are closed. The 14 captured source tools,
  launched seed, wibo and compiler binaries stayed fixed for the complete
  run. Runtime IDs are wibo:1b58c1d7,mwcc:89b2fc16; full hashes are saved.
  Search history records these IDs but its cache key excludes executable
  hashes. Both raw-best source and cost-best source were preserved. Actual
  prior evidence is batch 654 with 62 saved C variants; its rejected
  historical raw-112 candidate was preserved read-only and not replayed.
  Cached m can reach 254, cnt wraps over the full byte domain, negative
  bars remain signed, coordinates retain halfword payloads, and x14
  escapes as a word. Pure private initialization may follow ROM across a
  call only after actual callee-register and alias checks.
- Batch 910 (far, 0/12): Select lowest valid fixed-mwcc machine-equivalent
  draft, preserving original fullword/byte register-shift behavior, ABI,
  aliases and accesses; do not require portability-only rewrites. Actual
  helper ABI and effects govern hidden-result structs, eight/twelve-word
  renderer calls, indirect callbacks and cleanup/reload order; preserve
  original conditional-uninitialized fields and aliases. All twelve
  selected seeds received required 600-second-budget/-j2 safe searches
  using pragma/wide/order/decl/mutate; natural candidate exhaustion
  counts. Old attempts/inventories are context only and receive no
  duplicate time or variant credit. Exact launch/after/final tool hashes
  are recorded. Only two source
  improvements:4e4ac44to36/-8,5691c70to36/-4. Current-scorer baseline
  total836 to selected794; frozen835 difference is separately recorded,
  not source gain. All12 parent checks source-bound; no new matches.
- Batch 911 (far, 0/12): All12 audited seeds completed required600-second-
  budget serial safe searches; natural exhaustion recorded. Seven source
  improvements reduce current-scorer seed total831 to793; historical
  scorer changes receive no source-gain credit. Private fullsigned32
  enum/long spellings change allocation without narrowing. The matrix
  duplicate source assignment is compiler-eliminated: exactly one original
  output store remains; full input snapshots precede outputs even with
  overlap. Macro-body free-address names cr/cg/cb were explicitly frozen
  for866b4 before the escape fix landed. Tool/runtime epochs and wrapper
  cutover are recorded; no duplicate search credit for metadata-only
  updates.
- Batch 912 (far, 0/12): All twelve chosen valid seeds received a serial
  600-second-budget safe -j2 sweep; natural exhaustion is completion even
  when runtime is shorter. Whole weighted/raw bests were read, lowest
  VALID aligned score chosen, baseline wins valid aligned ties. Original
  domains, aliases, call/MMIO order and inherited conditional-
  initialization limitations are preserved. Historical and current tool-
  epoch scores are source-hash-bound and reported separately; no repeated
  sweep solely for diagnostics or scorer updates. Six selected draft
  changes reduce current-scorer total534 to489; frozen542 differs by a
  separately bound tool-epoch shift8. No new matches. Reject aad0
  raw22/-28: compiled output omits four original global-pointer reloads
  across byte/global writes; without a disjointness proof retain
  baseline29/exact. Case10 bf1c captures the original once-loaded amount
  before global stores instead of reloading afterward.
- Batch 913 (far, 0/12): All12 functions received required600-second-
  budget safe searches; three serial lanes after explicit hash-bound
  handoffs, no overlapping function ownership or duplicate time/variant
  credit.126576 new variants; sum of per-run elapsed times5438.302479s.
  Six selected source changes reduce current-scorer total546 to472.
  Historic tool shifts are recorded separately; no new matches. Lowest
  valid aligned score chosen and baseline wins valid ties. For33234,
  tableb04 minus two u16 entries resolves to original b00 image address,
  restoring exact6/6 literal pool; bounded unescaped cn2 range0..120
  permits u32. No portable object-bounds assertion. For e440,
  clear/ID/bytes/payload store order is unchanged; increment hoist leaves
  score2/exact. Restoring increment after copy alone regresses11/+4, so
  retain automatic2. Preserve original saved global pointer across
  callbacks in456c and fullword addressed output objects.
- Batch 938 (far-big, 1/1): func_020d3f10: under lifetimes off, a loop
  index sitting one register too low across many switch cases came from
  the loop cursor being a fresh block-local; reusing the function-level Ec
  *ec (same type, used in other cases) as the cursor moved i to r1 (110 ->
  38). Store-forwarded reloads change scheduling/allocation: 'ec->h2 =
  c.h[0]; ... x * (100 - ec->h2) / 100' (factor re-read from the stored
  field in every lerp) fixed the mul/divide interleave and k register that
  named temps (k = 100 - k) and every statement order could not; 's->p7c =
  (Ec *)((u8 *)p + a + b); ec = s->p7c;' fixed the p78/p7c store order and
  registers. Case-14 lerp shape: subtract into a/b/d/f, then 'x = x +
  x*K/100' (+0x200/0x100 where the ROM adds after), store '0x200 - a' etc.
  at the end; IR statement order did not change the schedule at all, only
  data-dependency shape did.
- Batch 943 (far-big, 1/1): func_02108e84 matched (135 -> 0) with #pragma
  opt_lifetimes off added to the existing
  loop_invariants/strength_reduction off, and the seven register variables
  declared first in ROM order (r4, r5, r6, r7, r8, r10, r11). The tell:
  the ROM keeps the call-free fill and find loop counters in r4 although
  r3 is free. Under lifetimes on each such web is its own temp and takes a
  scratch register (ours r3), so the counter must be one node with call-
  crossing parts, i.e. lifetimes off. Lifetimes off gave the exact size
  and opcode shape at once (the four str pairs became stm sp, {r7, r8})
  and the stack slots matched. An earlier lifetimes-off try had scored
  worse only because the declarations were not in ROM order. Under
  opt_lifetimes off the register variables were coloured in declaration
  order (first declared -> r4), except one s32 local passed to a u32
  callee parameter (func_020f151c(u32)), which was coloured after all the
  others (r8 instead of r4) wherever it was declared. Declaring that
  parameter s32 restored declaration order (236 -> 6), the same as batch
  932's lesson. Do-while(0) weight wrappers, declaration position and
  propagation off did not move it. The other u32 prototypes the variable
  reaches (func_0210ab28, func_02107140, func_020f1534, func_02107174,
  func_020cb3bc) made no difference and stay u32. Two scratch-register
  leftovers, both fixed in the source: (1) `mvn r1, #0; cmp sl, r1` where
  ours used r0. The following calls `func_02107634(1)` / `(0)` set only
  r0, but the matched callee reads b (`b != -1`). The source passes -1
  (`func_02107634(1, -1)`): mwcc reuses the compare's -1 temp for the r1
  argument. This was a real missing argument. (2) A 3-temp rotation in a
  loop test `if ((u32)((r4 + 1) * r11) <= *(u32 *)(f() + 0x25dc))` was
  fixed by loading the limit into its own local first (`lim = ...; if (...
  <= lim)`).
- Batch 944 (far-big, 0/1): Original whole ASM overrides Ghidra guard
  placement: ID8001 flagbyte load occurs before global==1 branch and must
  be preserved. 02009650 R3 is assigned internally before every reachable
  read; do not add fake fourthargument. 020ca7b4 really consumes
  incomingR3 mask despite heuristic omission. A nested scalar switch can
  preserve dispatch-before-bodies compare/BEQ layout; two onebyte output
  declarations determine separate stackslots without changing actual
  helper contracts. Parent read entire chosen source/diff and
  independently verified source hash, score and check before copying.
  Draft remains unregistered.
- Batch 945 (far-big, 0/1): For this ROM, explicit goto-form polling and
  final fill/sort/depth loops plus9/a/b physical block order restore exact
  size and45directcall order before register search. Preserve dynamic
  callbacks and fresh callback-slot reads. Keeping the pure
  pixels=img+0x10 pointer matches ROM lifetime; img+8 offset still loads
  before a4120 and signedhalf count after it. Preserve every global E-base
  reload and depthtable load/store order. The original baseline already
  emits the ROM two-load/first-store/third-load sequence, so no baseline
  alias bug is claimed. Parent read entire chosen source/diff and
  independently verified source hash, score and check before copying.
  Draft remains unregistered.
- Batch 942 (far-big, 0/1): Unfolded a+(i+-k)*2 array indexing inside a
  loop needs both opt_strength_reduction and opt_loop_invariants off;
  either alone folds the constant into the load offset. A dead word store
  of a call result next to the real one is mwcc's struct-return temp:
  declare the callee as returning a 4-byte-aligned union/struct by value
  and assign it directly. asr x,#31 spilled at the first FX product plus
  umull+2 mla at a later one come from CSE (common_subs on, propagation
  off) of products written inline per use; t1..t4 temporaries give plain
  smulls. opt_lifetimes off was a no-op under propagation off here.
- Batch 936 (far-big, 0/1): Under lifetimes on, a variable reused in
  several switch cases (several disjoint webs) is coloured after the
  single-web variables, whatever its declaration position. Splitting it
  into one variable per case makes it follow declaration order (declared
  earlier gets the lower callee-saved register): func_020d1e80 went 61 ->
  55 -> 18 together with the declaration order. Statement order of
  independent computations sets both the schedule and which value
  coalesces into a dying register: cb = col & 0x1f; before cg/cr gave the
  ROM's asr order and put cg in col's register (55 -> 32). A loop-hoisted
  global-address temp (ldr rX,=data) always took the lowest free register
  before the inner-loop counter in func_020d1e80 case 4, across every
  declaration/type/scope spelling tried; still open.
- Batch 971 (far-big, 0/1): Full commands, source hashes, complete audits,
  prior-versus-new inventory, scope/compiler proof, checkpoints/history
  and final validation are in
  build/reports/round_966_989/971/evidence.json. Initial and final SHA-256
  are both
  05191a4ed7431197442105914e4859d45e218eadca185788ee90cd3887b799ff. No
  source edit, new structural probe, Git action or registration occurred;
  historical reports remain untouched. All owned processes are closed. The
  16 captured source dependencies, wibo/compiler/objdump binaries, types
  header, flags and include paths stayed fixed for the run and final
  checks. Full executable hashes and snapshots are saved; runtime IDs are
  wibo:1b58c1d7,mwcc:89b2fc16. Cost-best and raw-best source are preserved
  separately even though they coincide. No resource proof bounds texture
  exponents below 32: d/e span full bytes and adjusted a/b can reach 256.
  Preserve pinned-MWCC ARM low-eight-bit register-shift behavior,
  including 256 acting as zero, and do not claim portable C behavior for
  oversized shifts. P3 z words and descriptor padding stay intentionally
  uninitialized because actual consumers do not read them.
- Batch 967 (far-big, 1/1): fdlibm pow (func_0201524c): the outer double s
  reused as the log-branch ss = u*v (no block-local ss, as in netlib
  fdlibm 5.2) fixed a 24-instruction r4/r5/r6 rotation of s, n and t2 at
  exact size; the args flags on func_020183d8/func_02017ad8 are double-
  in-r0:r1 false positives.
- Batch 969 (far-big, 1/1): func_0202dd74 (lifetimes off, 182 -> 0):
  replaced the zp/zn/kd locals with literal 0/0/K stores; mwcc hoists
  those as loop-invariant constant copies, which is why their registers
  changed from case to case in the ROM. Declaring s32 off in a block
  inside the loop body moved it from r2 to lr; declaring u8 *base inside
  each case block (only i at function level) fixed the o/base r4-r5 swap.
  Declaration order of function-level locals had no effect; scope did. A
  scratch register that differs between otherwise identical switch cases
  points to a hoisted constant, not a source local.
- Batch 966 (far-big, 1/1): func_0201149c is NitroSDK STD_TVSNPrintf
  (OS_VSNPrintf func_02006c28 tail-calls it). The SDK-shaped source
  (string_put_char/fill_char/put_string = func_020113c0/020113f0/02011444,
  u64 val, (val >> 32) & 0x80000000 sign test, while (val != 0) digit
  loops, n_pad local, *(str.start + len - 1) terminator) is byte-identical
  under MWCC=2.0/sp1p2, 2.0/sp1 and 2.0/base; it scores 183 under the
  default 2.0/sp1p5. NOT registered: the integrator must add
  `func_0201149c 2.0/sp1p2` to tools/compiler_overrides.txt, then run
  python3 tools/match.py add func_0201149c (check under the default
  compiler does not print MATCH until then). SDK library code can be built
  with an older mwcc than the game: when a NitroSDK/MSL function's diff is
  allocation-wide (spills, colouring rotated everywhere) under sp1p5,
  score the plain SDK-shaped source under MWCC=2.0/sp1p2 (and 2.0/base,
  2.0/sp1) before hand-tuning pragmas. Here 186 -> 3 at once; the earlier
  lifetimes-off/common_subs-off draft (27) was tuning sp1p5 toward the
  wrong compiler. A read-only probe of the other 15 drafted SDK-range
  (0x0200-0x0211) functions found no other that changes under sp1p2. The
  ROM-only 'hex zero' mov was not optimized away: mov ip,#0 at 0x568 is
  the high word of (val >> 32) in the sign test `(val >> 32) & 0x80000000`
  (ROM `and r2, ip, #0; and r8, r1, #0x80000000`), and the hex loop's in-
  loop `mov r0,#0` is the rematerialized 64-bit zero for `while (val !=
  0)` when no register is free. `str.base[len - 1]` with u32 or s32 len
  gives sub+strb [r1,r0]; the ROM's add+strb [r0,#-1] needs `*(base + len
  - 1)` or `(base + len)[-1]`.
- Batch 973 (far-big, 0/1): if (v == 0) A else if (v == 1) B laid out as
  cmp #0; beq A; cmp #1; ...; b join (eq branch placed after) is switch
  (v) { case 0: A; break; case 1: B; break; } (func_0204d770: 5 sites) (w
  << 31) >> 31 compiles to tst #1; a u32 b:1 bitfield read gives the ROM's
  lsl #31; lsrs #31 a constant assigned in both arms (f10 = 0x10) makes
  mwcc hoist one mov before the branch and store in each arm; a single
  assignment before the if stores once
- Batch 968 (far-big, 0/1): A ROM mul recomputed after a loop + call
  (instead of reusing the CSE'd index register) can be reproduced with a
  named u32 off = i * stride and byte-pointer access at that one site. In
  func_020264fc the register colouring is insensitive to declaration order
  even under opt_lifetimes off; an isolated copy of the loop reproduces
  the draft's allocation, so the difference is in source shape not
  context.
- Batch 946 (far-big, 0/1): Dead unescaped locals before loop exits can
  retain the ROM branch layout; verify every subsequent read is dominated
  by a fresh definition and generated code adds no memory operations.
  Actual native R0 returns govern020D0BF8 and0210CE04 despite void C
  declarations; preserve bitquery result and returned task pointer. Ghidra
  synthetic internal FUN calls truncate reachable tails here; full
  original ASM remains authoritative. Parent read entire chosen
  source/diff and native branch-pair proof; independent second-agent audit
  also found no input, memory or call changes. Fresh score/check source-
  bound; draft remains unregistered.
- Batch 974 (far-big, 1/1): func_020544b4 (lifetimes off, exact size,
  score 52): a function-level Rect *r shared by the first block and two
  loops forced one register web; a block-local Rect *rr in each loop fixed
  41 of 52. Assigning rr after the loop's first constant store fixed the
  hoisted const/base order (11->7). A field read twice (o->e[6].a6 in a
  sum and in a later clamp) loaded in the wrong order until held in an s32
  temp (7->2). Which copy of a hoisted mul constant (mov fp,#K; mov r0,fp)
  each mul/mla gets follows source order: computing the else-arm sum into
  a u8 temp before off = k*0x28 matched (2->0).
- Batch 972 (far-big, 0/1): Narrow (u8) block-local counters are coloured
  before wider locals: func_0203761c's u8 idx took r4 ahead of the hoisted
  base. A function-level u32 idx with idx=(u8)(idx+1) restored the ROM
  order. Under lifetimes-on, the declaration order of block locals sets
  their callee-saved order (ascending), but the definition order before a
  call can rotate it: when the callback pointer f is defined last, the
  previous local is coloured last. A guard written for defined behaviour
  (for example (u32)k<32 before a 1<<k shift) adds a cmp/bcs that the ROM
  lacks. Match the ROM's unguarded shift; ARM register shifts of 32 or
  more give 0.
- Batch 976 (far-big, 1/1): func_02070acc (223 -> 0): the 0x50 size gap
  was CSE, not missing code. With #pragma opt_common_subs off the ROM's
  recomputed n*0x2c mul/mla at every site came back and the size became
  exact. The ROM's remaining reuse (v3c&0xc in r2, v3c&4, h kept across
  switch and compares, b->g before the c930 test) then needed named temps:
  mc, m4, hv = h, g = b->g. A clamp with non-immediate constants: literal
  -999/999 give the ROM's two separately hoisted -999 temps (a K variable
  merged them into one). The value operand was a named mn set in a block
  right after the loop setup, { s32 K = 999; mn = -K; }, which put the
  spill slots in ROM order. switch (h) on its real case labels 825..839
  gives the 'sub h, min' jump table; writing h - 825 gave add of -825. A
  sparse goto pair became an inner switch for beq/beq/b layout. Rounded FX
  multiply with 'adds #0x800; mov r0,#0; adc r0,ip,r0' (zero in a
  register): no spelling of the +0x800 changed it. Reading through s32 *e
  = (s32 *)(base + n*0x2c) produced it, and storing *e = fx >> 12 then
  reloading x = *e before the clamp matched the store-before-compare
  schedule.
- Batch 979 (far-big, 1/1): A ROM 'cmp p,#0; beq X; ldrne; ldrne; cmpne;
  beq' after a null test is a redundant inner test: if (p == 0 || (p != 0
  && n->f != p->f)). The extra use of p also changed the spill choice (p
  kept in fp, param b spilled) and fixed a t/k register swap far away (118
  -> 22). A static inline FX-multiply helper rotated the lsl/umull
  temporaries; writing the rounded product inline, (s32)(((s64)(v * 4096)
  * K + 0x800) >> 12), fixed them (22 -> 8). The last 8 were prologue
  param-spill order and the scheduling of spilled-param reloads in case
  blocks; declaring byte-valued params c/d as u8 matched (search.py
  narrows params only with --type-params, and a 26k-variant run without it
  found nothing).
- Batch 989 (far-big, 0/1): A `signed long` local took its spill slot in
  declaration order with the other spilled user variables, while the same
  local as plain s32 always got the lowest slot: the wide respelling also
  moves spill slots. Reversing an `a = b = X` chain flips the store order
  (the rightmost lvalue is stored first); use it to get index-ordered
  stores. `i + 1U` or `(u32)i + 1` keeps mwcc from CSE-ing a loop-index
  increment across blocks when the ROM recomputes `add rX, rI, #1` each
  time. xray on a big function: named locals are numbered in reverse
  declaration order above all `@` temp objects (loop counters and other
  replaced webs), so a long-lived named pointer is pushed last in the
  final simplify sweep and takes r4 before the loop counters; declaration
  order cannot fix that, only changing which objects become `@` temps.
  opt_lifetimes off left this function's output byte-identical: xray shows
  it only merges the two `@` webs of each split variable, which already
  shared a register; check an on/off diff (or xray) before relying on
  lifetimes-off recipes in large functions.
- Batch 984 (far-big, 1/1): func_020c670c (0x1c short, 153 -> 0): the ROM-
  only ldr/str were per-use reloads of spilled locals (a loop counter in a
  stack slot in the final loop, id reloaded for each of two stores, an s16
  value reloaded in an else arm). opt_lifetimes off fixed the counter (k
  reused across both loops); declaring the exact narrow types of the
  loaded fields (u16 id, s16 rv, u8 c4/c5) produced the other reloads and
  the load schedule. Under lifetimes off, spilled locals take stack slots
  in declaration order (first-declared highest), but an s32 loop counter
  went to the lowest slot wherever it was declared; declaring it long put
  it at its declaration-order slot. Register locals then follow
  declaration order r4.. (en, nd, l, r7, o, r9). Remaining cmp operand
  order (cmp r0,r8 for call result vs local) fixed with a block-local u32
  q = call(); if (q != o); reusing en for the final-loop element pointer
  instead of a block-local put it in r4; t descriptor stores in field
  order fixed the schedule.
- Batch 982 (far-big, 0/1): func_0208d128: #pragma opt_loop_invariants off
  reproduces per-iteration field reloads in loop tests, yet mwcc still
  hoists an address base written inline at the use
  (FWAT((FW*)((u8*)s+0x12), col) in the loop body); that compiler temp
  lands at the preheader end after constant copies and is coloured before
  small user webs, unlike a named pointer local (26 -> 19). In paired
  if/else arms calling one inline initializer, assigning inside the
  argument, (t = s->f4) + K, changed which loads mwcc hoists above the
  branch and fixed the w-arm allocation in all cases (76 -> 33). One
  shared inline storing fields in struct order beat per-case store orders
  (the scheduler reorders stores itself); NitroSDK G3_TexCoord/G3_Vtx
  inlines fed by s32 block locals loaded first matched the GX vertex loop
  at exact size.
- Batch 986 (far-big, 1/1): func_020e40bc (lifetimes off, 0xadc): the
  missing pool word was a second data_0211e0f8 entry at the register-
  indexed k<3 load. (u32 *)neighbour + 1 indexing folds the +4 into the
  ldr; byte arithmetic on an extern u8 neighbour, *(u32 *)(data_0211e0f4 +
  4 + k * 4), puts neighbour+4 in the pool word (same target) and closed
  the size gap. Case-15 base recompute (ROM add r5,r4,#0x94 after j=0,
  ours mov r8,r9 from the body2 base): declare E *b2 = o->e inside the
  loop body and compute q = b2 + idx before the call; loop-invariant
  motion then hoists a fresh add and idx stays in r1. This gives the exact
  instruction shape; what was left was register colouring only. Colouring:
  xray showed the param o was not coloured first. Simulating merges on
  xray's dumped graph (union of adjacency, summed cost) plus a numbering
  search found that two merged locals fix every register: r8 = {case-6 k,
  case-7 n2, case-12 f0, case-15 cnt} and r9 = {case-6 n2/hi, case-9 j,
  case-15 j}. Declare each as ONE s32 after r6 and q (order r6 < q < x8 <
  x9 < n). Writing it as a u32 with (s32) at the compare split the call-
  result def into a frontend temp (score 262), and s32 with (u32)x8 < 3
  matched. A cheap offline what-if before editing source: copy
  xray.simulate, merge the nodes, and permute the local numbers.
- Batch 983 (far-big, 0/1): A non-folded index sequence add rK,rk,#1; add
  rX,base,rK,lsl #3; strh [rX,#6] comes from named index temps (k1 = k +
  1) under propagation off; inline p[k+1] folds to [base,#14] even with
  common_subs off. Under lifetimes off, scratch temps in a loop body took
  registers in definition order: computing four loaded values before the
  index k moved them to sl/r9/lr/ip and k to r3 (31 -> 20). Swapping
  if/else arms (call first, t = 0 in the else) changed the order of
  hoisted loop constants (zero copy vs 0x1000) without changing branch
  layout.
- Batch 977 (far-big, 0/1): A ROM that spills a value in a block where it
  need not (here a call result stored to its slot and reloaded in only one
  of two identical branches) plus a result variable that stays in the loop
  variable's register at the exits means opt_lifetimes off: match.py align
  on a lifetimes-off draft can show the structure exact even when the
  score jumps (22 -> 159), because the whole residue is colouring. Under
  opt_lifetimes off, a local the ROM colours after the params (here i9/r10
  in r9/sl after params in reverse order) can be coloured first because
  one of its early webs crosses calls; moving that early web (a flag
  computed before the loop and tested once) into its own local fixed all
  eight registers (159 -> 36). Declaration order, types, block scope and
  register did not move it. Under opt_lifetimes off, two short-lived flags
  swapped between r2 and lr matched as block-scoped initialised locals
  inside each branch (`{ s32 a = (p10 != 0); s32 b = (wp->f8 == 2); f(...,
  b, a, ...); }`), where function-level locals, inline expressions and
  every name/type/order combination did not.
- Batch 975 (far-big, 0/1): func_02055ab0: two earlier batches had turned
  common_subs off and used byte-offset spellings to compensate. Turning
  common_subs back on and using plain o->arr[i].field indexing reproduced
  the base hoist (reg+reg strb [base,off]), the separate mla/mul for each
  field and the reuse of p14[i] across statements in one go. When the ROM
  shows CSE across statements, try common_subs on before inventing
  spellings. Under opt_lifetimes off in this function, declaration order,
  dummy locals and the register keyword changed nothing. What decided the
  r4/r5 colouring was which variable counts each loop, in particular the
  loops whose bodies make calls. A scripted hill climb over each loop's
  counter (i/j/x/y/z) took it from 252 to 21; flipping one loop at a time
  shows which loop tips it. (p == 0 ? 0 : p->h) puts moveq before ldrhne
  in a compound assignment; (p ? p->h : 0) puts ldrhne first. In an if (i
  == 0) arm the ROM's direct [o,#imm] store means the source wrote the
  literal [0] index, not [i].
- Batch 985 (far-big, 0/1): Under opt_lifetimes on (mwcc IROUseDef
  split_variable_range): a local's first web in code order keeps the named
  object; every later web becomes an @ temp created in reverse code order
  and prepended to locals. Variables are split in first-appearance order,
  so the order in which locals first appear in the body (not declaration
  order) decides how their per-case webs colour; an initialiser at the
  declaration (`s32 n = 0;`) or holding an early call result in a local
  (`h = f(); if (h == 0) return 0;`) moves a variable's first appearance
  with no code change. mwcc colouring (Coloring.c): simplify scans vregs
  ascending pushing degree<K nodes, else pushes min spill_cost/degree;
  select pops in reverse and takes the lowest free colour. vregs: params,
  named locals in reverse declaration order, then @ temps, then backend
  temps. Spill cost weights come only from syntactic for/while/do (x8);
  goto loops weigh 1. Under opt_lifetimes off a counter used as a struct-
  array index (s->e[i]) is coloured after every other local regardless of
  declaration position; removing the index use restored declaration-order
  colouring.
- Batch 981 (far-big, 0/1): lifetimes off: a temp declared block-local
  inside a macro or loop body that repeats in several loops is a separate
  variable per copy; declaring it once at function level and sharing it
  across the repeated loops moved whole register webs (func_02087060 203
  -> 138, param copy r5 -> r7) lifetimes off: a local used in both switch
  cases can push the long-lived param copy to the lowest callee-saved
  register; check a's register after any cross-case merge before keeping
  it lifetimes off: declaration order can be fully inert in one variable-
  sharing state and decisive in another; re-test decl order after changing
  which locals are shared
- Batch 947 (near, 5/15): func_0200f1ac is hand asm: 6-instruction leaf
  wait loop holding the pool address in ip; every mwccarm version (1.2,
  2.0 base..sp2p4, dsi) allocates r1 and nothing occupies r1-r3; SDK range
  next to the RTC functions (batch 401 already flagged it as likely SDK
  RTC code); consistent with a hand-written SDK wait routine, not verified
  against SDK source. Stores misordered against an absolute-address access
  (xray sched: the two are chained as possible aliases): reach the
  absolute address through an abs symbol (extern P abs_027ffff0;
  &abs_027ffff0) so mwcc sees distinct objects; matched func_02006834 and
  func_02010c58 (there with a pointer local pf = &abs_04000300 to renumber
  the address registers). A store that waits on a later table load (WAR
  memory dep) moves up when the table is declared extern const
  (func_020459b0). A spelling that fixes instruction order but scores far
  worse can still match after search: func_02049300 went 19 -> 0 by decl
  moves and dropping pragmas. func_02031c98 matched (sibling
  func_02032bb8's z1 = 0 reassigned in the loop condition); remove it from
  the guide's Still open list.
- Batch 988 (far-big, 1/1): mwccarm alias analysis depends on the declared
  size of an object: an access whose byte offset is >= half the declared
  size (extern array, struct, or local struct) is treated as maybe-
  aliased, so it stays ordered after earlier stores and blocks
  constant/load reuse across it; incomplete extern arrays (T x[]) are
  always disambiguated. func_020eae64: extern s16 P[54] instead of P[]
  gave the ROM's ldrsh/strh/ldrsh/strh interleave and removed a +4 size
  gap (95 -> 42); extern s32 h[2] for four handles h[0..3] fixed the init-
  store schedule. Same rule on locals: a byte array the ROM reloads after
  outgoing stack-arg stores (fresh ldrsb + smulbb) matched when wrapped as
  the upper half of a local struct with its stack neighbour (struct { s32
  x14; s8 sbuf[4]; } w), indexing it as ((s8 *)w.sbuf)[i] in the loop to
  keep the plain array-base addressing, and binding other tested values to
  a variable ((k = w.sbuf[1]) != 0) so they are reused. A movcc from a ?:
  select vanished with k = 0; if (c) k = 1; into a dead same-typed local;
  a loop count in the wrong saved register (n/yo r7<->r9) matched as its
  own u32 local declared right after the loop index with the (u32) casts
  removed; the last load/store pair matched with opt_propagation off plus
  a block-local pointer copy and handle temp ({ u8 *bp = buf; s32 h =
  a[1]; q.f8 = bp; if (h != -1) ... }).
- Batch 987 (far-big, 0/1): A single-use temp holding an inline function's
  result is forward-substituted away (vreg numbered after the outer
  division temps); a #define macro into ONE shared function-level s32 temp
  redefined in place (`t = FXM(a, b); t = (t >> 12) / 31; R += t;`) keeps
  it a vreg numbered first, which fixed a fxm-result/smull-lo r1/r2 swap
  in six blocks (func_020e91e8 46 -> 16). The lever is the in-place
  redefinition through one shared temp: per-channel temps were substituted
  (46), block-local per-case temps only partly kept (36), and the inline-
  function form of the same code stayed at 46. Loop-invariant
  subexpressions written inline in a loop body are hoisted to the
  preheader even under opt_loop_invariants off; named locals computed
  before the loop instead spilled a round earlier and took the wrong slot
  (func_020e91e8 85 -> 51). mwccarm spill cost (decompiled FUN_00592340):
  2*reads + writes - copies for named/CSE nodes, but 2*reads - 1 - copies
  for nodes with flag 0x8000 (here d's temp, hoisted invariants, block-
  local temps), reads counted once per call-free segment, weights from
  block+0x24; the shared build/xray exe now drops spilled passes, so build
  a private copy (xray.OUT_DIR/SRC_DIR override) to see pass-0 spill
  picks.
- Batch 949 (near, 5/15): After a manual respelling that scores worse, run
  a quick pragma-subset sweep on it: func_ov007_0213e440 (i++ moved to
  loop end 11 -> 0 with opt_common_subs off), func_020f12a4 (drop the
  hoisted m=n copy 6 -> 0 with opt_loop_invariants off) and func_020c9f64
  (outer row/id computed in the inner body 4 -> 0 with
  propagation+loop_invariants off) all matched this way. mwcc splits long
  straight-line blocks for scheduling by pcode count; xray's block list
  shows where. In func_020f9f84 one of three identical trig blocks
  scheduled its pool load late because the split fell inside it; removing
  one propagation-off copy earlier (inline the first index local) moved
  the split and matched. mvn rX,#0; smulbb; lsl/asr #16 instead of an rsb
  negation is an s16 variable negated with x *= -1 (func_0210ea44: declare
  the param s16 b).
- Batch 950 (near, 1/1): A one-pair add/pool-ldr swap where the block is
  scheduled only before RA: the ROM order comes from the after-RA
  reschedule. mwccarm reruns it only on blocks that coloring, peephole or
  branch opts insert into or delete from (block flag 8). Check for this by
  simulating the after-RA pass on the xray DAG with physical WAR/WAW edges
  added. Here the add's WAR edge to mov r0,r5 wins on uncovers before
  height, which gave the ROM order exactly. Trigger used in
  func_ov011_0213f77c: write the trailing byte store as a call argument,
  func_02084af8(8, self->b605 = 6, 1). Its temp copy survives pre-RA
  coalescing, coloring deletes it, and the block is rescheduled (2 -> 0,
  same final code).
- Batch 948 (near, 6/15): Narrow types on spilled params/locals change
  post-RA spill scheduling: spill stores/reloads of a narrow param are
  ordered like memory ops (matched func_020a67a4 s16 x,s16 y,u8 fl;
  func_020934d0 u8 y + u16 h; func_020c9ae8 u16 t; func_020b6b4c u8 b14
  plus u8 callee return). Check the callers' and callees' types, then try
  every narrowing combination of the spilled params. xray what-ifs map
  straight to source: 'merge vN into an existing local' matched
  func_02050fd8 (a = o->w14; reuse a multiply-assigned s32), and 'make it
  live across blocks' matched func_020af900 (assign the local in both
  if/else arms). xray sched: score-2 diffs often come from post-RA blocks
  (spill code). Check the pressure flag (press 1) and the uncovers key:
  moving a statement can change the register pressure and with it the pre-
  RA order of another call's arguments (func_0208ce30). func_020934d0
  deliberately reverses batch 901's fullword y: u8 x/y (byte stores to
  *oa/*ob, cx/cy reloaded from u8 fields, sibling func_02093240 declares
  func_020932d4 coords u8) and u16 h (func_020c610c passes u16 n); s16 x/y
  also match. Callers' extern prototypes (func_020c610c u32 b,c;
  func_020c9e0c void *t; func_020a6fd4 s32 x,y,fl) were left alone.
  func_020b6b4c keeps the draft's 3-arg func_020b7728 call: the ROM sets
  r2 (s25), the callee reads only r0/r1.
- Batch 954 (mid, 9/15): mwcc array indexing multiplies in long: a hand-
  written byte offset only CSEs with ents[i] as (long)i * stride; (u8
  *)ents + 0x15 + (long)i * 0x30 reused the loop's offset register and
  closed a -4 size gap (func_020fb1b0; s32 i * 0x30 or &ents[i].f15
  recomputed or rehoisted) xray @N temps on variables assigned once: an
  s32 local holding a u32-returning call (declare it u32, cast at signed
  compares) and the counter in arr[j++] = v (write arr[j] = v; j++) become
  @N; after the fix declaration order steers them (func_020c7d1c,
  func_020f3be4). A block-local first web (h = f(); h = g(h + K)) makes a
  local's real range @N on purpose s8 locals kept as lsl#24 temps (cmp rX,
  rY, asr #24) colour before cross-block locals; holding them as s32 v =
  (expr) << 24 and using v >> 24 made them locals (func_020c9378). ROM
  loading one global address twice = index expression inlined at each use
  (func_0210fa20). t += 0.1f puts t in r0 for _fadd, t = t + 0.1f the
  constant (func_0210337c) func_020faea8 and func_020fe260 were matched by
  rnd's agents (build/research/skilltest/d and c, relayed by banjo);
  copied, checked and registered here xray dump format changed when the
  shared patched compiler was rebuilt ~15:00-15:26; xray/brief/search xray
  mode failed with a parse ValueError in that window (reported to claude)
- Batch 953 (mid, 2/15): lifetimes off with spilling: coloring pass 1
  spills the highest-numbered (first-declared) of equal-cost locals;
  declare the ROM-spilled ones first and the kept ones after in reverse
  colour order (func_020ba3b4 5 -> 0) two spilled hoisted loop bases in
  swapped slots: make one a named local assigned at the top of the loop
  body so loop-invariant motion hoists it after the other (func_020bdd30 5
  -> 0); spill slots follow ascending vreg number (hoisted temps after
  locals) check xray's variable names for @ temps before permuting
  declarations: declaration order cannot renumber them (jj in c4e50,
  half/cnt/i in b7504, m in c52a0)
- Batch 951 (mid, 6/15): Prologue/tail store order fixed by volatile:
  declare the struct fields volatile (func_0200f414 lock_owner/lock_ref)
  or compute temps into block locals in ROM register order then store
  through (volatile T *) (func_02032f64 s64 field halves). Neighbour byte
  arrays written as (data_X + 1)[i * 3] instead of their own symbols
  changed allocation and pool-load placement (func_020261f4); a global
  table pointer used directly instead of a named local let lifetimes-off
  locals take the ROM registers (func_02038fbc). Under
  lifetimes/propagation off, literal constants in both if-arms are hoisted
  with a CSE copy (mov sl, r9); which arm gets the original follows the
  test sense, so inverting the test fixed it (func_02038fbc). Precomputing
  a shift into a block local before the first use reordered temp numbering
  (func_02040d84). SDK OS_InitThread: stackLo as one ternary, stackBottom
  before stackTop (func_02006eec). A known-zero local (k = 0 before an if-
  chain) is reused by mwcc as the zero high word of 64-bit constants (adc
  rK instead of adc #0); assigning k = 0 inside each branch, after the
  arithmetic, stopped it (func_02035660). Tool note: xray parse failed
  ~15:00-15:26 (shared patched compiler rebuilt by another session);
  reruns after that worked.
- Batch 952 (mid, 1/15): Flags kept at fixed stack slots can be plain
  locals that mwcc spills, not a struct read through volatile:
  func_0208b408 matched with s32 fl1, fl2 zeroed one per statement (gives
  the ROM's mov r0,r1 zero copy and its spill choice); chains or a shared
  zero temp did not A store-order/zero-register diff before a call: make
  the late stores volatile ((volatile V *)&v)->y = 0; func_0205a7ac 8+4
  bytes -> 7 exact Write ROM-visible redundant tests literally: cmp r6,r6
  is if (c == c) (func_02094eb4). A read-modify-write on the flat offset
  (*(u32 *)(b + 0xc930) &= ~1) instead of through a padded struct fixed
  the base/word r0/r1 choice in func_0207413c
- Batch 978 (far-big, 1/1): Region team (three agents, one region each)
  took func_02077520 from 950 to 571 with the size 8 bytes short; the
  whole-function pass then went 571 -> 0. Steps: (u8)p13 on the two 1-bit
  f8 stores (the ROM hoists `and #255; lsl #31`; the low bit is unchanged)
  and `s8 sy; s8 sx;` in the d1ec block closed the size gap (571 -> 572 at
  exact size); `E *e;` declared first 572 -> 182; a fresh `k3` for the two
  region-3 loop counters that reused r7 182 -> 55; a fresh `j` for the
  d184 early-return loop that reused r5, plus `s32 vx; s32 vy;` 55 -> 41;
  `u32 own; unsigned long tgt;` declared in that order 41 -> 37; `r7 =
  e->f38;` before `s48 = e->a.fc;` 37 -> 33; `u8 x7c; u8 y78;` with u8 x/y
  parameters on func_0205d2f4 (its real matched prototype), func_02077200
  (its draft's prototype) and func_02076bb8 33 -> 0. The reused counters
  were dead at each loop entry and not read after, so the renames keep
  behaviour. A variable reused as a loop counter in a later, separate part
  of a big function can turn the whole variable into an `@` temp numbered
  below every declared local, so its declaration order stops steering its
  colour. Here r7 (the result count, ROM r7) lost to id's CSE temp until
  region 3's loops got their own counter. A u16/u8 local used as a call
  argument or in int arithmetic becomes a CSE `@` temp for the conversion
  when common_subs is on (`id = (u16)e->a.fc; g(id);`). Narrow callee
  parameters remove the conversion, so the local stays a named local. The
  u8 x7c/y78 matched only when every callee they are passed to took u8
  there; with a s32 or u32 parameter they became `@` temps and moved to
  the first spill slots. Spill-reload scheduling follows the alias
  analysis: a word reload of a narrow object (here u8 x7c/y78, like the u8
  stack params p4/p5) gets the worst-case alias record, so it stays
  ordered against every store to escaped locals and outgoing arguments. A
  u32 local's reload is free to float. When the ROM keeps a reload after a
  struct-field store, or loads r1-r3 before the stack arguments, try the
  spilled local as u8/u16 with matching narrow callee parameters.
  func_02076bb8 (unmatched draft, score 2) scores the same with `u8 x, u8
  y` as with s32; this caller needs them narrow.
- Batch 956 (mid, 5/15): lifetimes off: a call result kept in r0 that the
  ROM moves to an earlier dead local's callee-saved register is that same
  local reused (i11 = f(a, 0x10); cast at the uses); ROM [base+K, idx]
  byte loads need s8 *ar = ctx->arr; ar[idx] under propagation off
  (func_ov004_0213b554, 18 -> 0). lifetimes off, two sequential input-poll
  loops: reuse ALL the first loop's locals (flag, counter, pad) in the
  second; reusing only the flag scored worse (func_ov008_02133234, 5 ->
  0). Element pointer e = &a->ents[a->f308] for repeated ents[n] stores
  (func_ov007_0213a578, 18 -> 0). do{}while(--count) copy loops need u32
  count for subs/bne (s32 gives sub/cmp #0/bgt); a byte field set to 0xff
  with mvn #0 is an s8 field = -1 (func_ov005_02137160).
- Batch 955 (mid, 7/15): Respell, then sweep pragmas: write element
  accesses inline (g->arr[i].x, *(T *)(base + i*K + off)) instead of row
  or element pointer locals, and run a pragma-subset sweep on every
  respelling, including ones that score worse alone. 0213d348 12->0,
  02139924 17->0, 0213a4c8 5->0, 02134eb0 11->0 (loop_invariants off),
  02136404 6->0 (propagation off). Per mwccarm's Ghidra pseudocode
  (newstatement, 0x4ffc90), a straight-line block is split when it passes
  100 codegen pcodes. The IR normalizes most respellings, so moving that
  split needs a real IR difference (unresolved in 02137820).
- Batch 970 (far-big, 0/1): Canonical evidence, exact hashes, 173-file
  prior inventory, new-versus-prior hypotheses, semantic/range/compiler
  reviews, commands, checkpoints/history, snapshots and final checks are
  in build/reports/round_966_989/970/evidence.json. Final SHA-256:
  c035ccc44a945eaa15104bafe4f1cf0b87dd70e5d903a83328bb7e90a56550b3. All
  owned processes are closed. The earlier ecf pass was superseded partial
  after 868.584328 seconds, exit -15; its last checkpoint was 3705
  evaluations at 840 seconds, actual final total unknown. It is not
  counted as a completed full pass. The eighteen captured source/xray
  dependencies and four runtime binaries stayed fixed through the fresh
  full run and final checks. Full hashes and snapshots include original
  and instrumented MWCC, wibo and objdump; history runtime IDs are
  wibo:1b58c1d7,mwcc:89b2fc16, while the cache key excludes executable
  hashes. Cost-best and raw-best are preserved separately and both equal
  the selected source. Preserve the inherited cases 4/5/default exponent
  state: v1ac can retain earlier or entry-stack bytes, so no zero is
  invented. Dynamic shifts retain ARM low-eight-bit count behavior,
  including byte+12 counts 256..267 acting as 0..11 and exponent 31
  producing signed INT_MIN. Float-to-int uses the fixed compiler
  saturating _ffix behavior; no portable oversized-shift or in-range
  conversion claim is made. Nearest-symbol gaps can mark interior trig
  labels rather than an array extent.
- Batch 957 (far, 1/12): func_020171f4 matched (388 bytes) by splitting
  pointer pre/postincrements into separate statements and moving the plain
  n declaration after j; inputs, extents, arithmetic and alias-sensitive
  memory order unchanged. func_02033a34 improved22 to16 at exact size by
  staging the sign into an existing dead local; Claude/rnd commute lead
  improved func_020437f0 from38 to26 at exact size. Both passed whole-
  source review and fresh parent checks, and remain unregistered. Verified
  correction to prior909 helper wording: ov000_01ffb8bc consumes all12
  vertex halfwords, texture-vector words0,1,3,4,6,7,9,10, and colour
  a3[0]. Full caller storage and every original store remain. All12
  selected source hashes/scores/checks are parent-verified; nine unchanged
  baselines retain ties.
- Batch 980 (far-big, 0/1): Historical batch 929 score 242 to fresh
  baseline 246 is a tooling-only change on identical source; this batch
  source gain is 246 to 244. All 166 named targets retain order, 29
  indirect callback sites and public layouts remain, and all captured
  tool/runtime hashes stayed fixed. All owned processes are closed.
  Generic assignment-fold precedence bug was reported before launch; exact
  reviewed parentheses preserve the full count. Dynamic counts remain
  full-word and frozen. Detailed evidence:
  build/reports/round_966_989/980/evidence.json.
- Batch 958 (far, 0/12): func_0204e4ac improved36/-8 to28/exact using the
  existing typed G3_Vtx helper on proven byte inputs and staging
  coordinate shifts; every ordered32-bit GPU write and descriptor call is
  retained. func_0205691c improved36/-4 to34/exact by grouping the integer
  destination offsets before adding the buffer pointer. The separate
  swizzle LSL is restored; the single volatile pointer read, address and
  store remain. Main supplied the separate func_02065780 sum commute106
  to105/-12. Its new105 seed received its own600s-budget sweep after a
  clean tool-merge boundary; old106 coverage is auxiliary. Weighted106/-8
  was read but rejected in favor of valid raw105. All12 final
  hashes/scores/checks are parent-verified; no new matches.
- Batch 959 (far, 0/12): func_020c4364 improved effective114/+32
  to49/exact: equivalent byte-pair and grid-address grouping removes extra
  shifts, then automatic declaration order fixes more registers. All27
  calls,20-byte escaped buffer, full-word inputs and alias-visible
  operations retained; upstream claimed119 to114 declaration import is
  separate. RND/Claude reassoc lead lowers func_020a88d8 from180/+4
  to173/exact with one signed16 table-address spelling. The new173 seed
  received its own complete600s-budget search; old180 sweep remains
  auxiliary. Table loads/stores,25 calls and callback/free ownership
  preserved. All12 selected hashes/scores/checks are freshly parent-
  verified, with separate delegated A42D0/c84f4 results and exact per-
  owner serial coverage. No new matches; raw-score baselines beat higher
  weighted alternatives. New reassoc tool adopted at a verified compiler-
  free boundary, without repeating completed same-seed coverage.
- Batch 960 (far, 0/12): Five own draft improvements: d4be0 214
  to213/exact, d52e0 261/+16 to256/+28, d66dc40 to39/exact, f2d3c23
  to4/exact, f2ec0 55/+16 to47/exact. No matches. Lowest valid aligned
  score determines selection; larger d52e0 size gap is retained honestly.
  d66dc native prefix/frame/escaped-buffer proof preserves inherited
  unwritten fourthword behavior; no initializer was added. f2ec0 preserves
  conditional-unwritten outputs and full input domains. All selected
  source hashes, scores and checks freshly parent-verified. f2d3c
  covered4/exact beats the additional bottom-tested spelling sweep
  best24/+4 (natural416.54s,17783new); covered4 retained, no recursive
  follow-up. Required per-function coverage and delegated parent results
  remain under codex_a_960_work. Upstream fb4c4 improvement is separate
  from own credit.
- Batch 962 (far, 1/12): ov000_01ffd46c was already registered
  MATCH768bytes when claimed; fresh parent check confirms, no new matching
  credit. Seven improved drafts:33ecc21→20,372b850→49,399a453/+8→4/exact,a
  30059/+12→48/exact,aa0c32/-8→28/exact,b05434/+20→32/+4,b85896/+12→91/+12
  . No new matches. All eleven required searches completed or naturally
  exhausted, with full telemetry and no repeated optional sweeps. a300
  threshold comparison now preserves actual _fls/BLO unordered behavior
  through !(acc-last<4096); finite-only >= spelling was invalid. b858
  retains original conditional-unwritten curOther without an added
  initializer or guard. Selected source hashes/scores/checks freshly
  parent-verified; required per-function safe searches, exact closure
  telemetry and delegated parent b858 proof under codex_a_962_work.
- Batch 961 (far, 0/12): All 12 functions completed default searches with
  a 600-second budget and two workers; actual natural durations are
  recorded. Seven lower-scoring drafts reduce the current-tool raw total
  from 642 to 524. Historical metric changes and incoming external
  improvements receive no source-gain credit; the new rnd contribution is
  explicitly credited. Actual caller/callee contracts, scalar promotions,
  volatile effects and mutable-global const offers were reviewed.
  Historical MMIO-readback leads remain rejected. Private volatile zero
  stores and mandatory polling/callback reloads remain. The tenth function
  has two separately completed runs, including the externally suggested
  exact-size follow-up. Each run captures its source, recursive
  dependencies, compiler inputs and four runtime binaries; tool merges
  occur after closure. Final source/report hashes, target order and all
  owned process groups are independently checked. Existing cursor, owned-
  arena and clipping preconditions remain explicit, with no invented
  bounds or initialization.
- Batch 963 (far, 0/12): Eight improved drafts and no matches. All12
  frozen candidate hashes, current-runtime baseline/candidate scores and
  checks freshly parent-verified; four valid baselines retained on ties.
  Final parent evidence:codex_a_963_work/parent_final/acceptances.json.
  Selected38f3c34/-8 and3984036/+12 follow lowest aligned score rather
  than weighted size cost. BE28 snap must load both item coordinates
  before either output store, as ROM does; no disjointness assumption.
  Selected75/-4 restores this and matches branch-arm layout. 37d90
  bottom-tested loops preserve dynamic getter frequency and continue
  increments, reducing26/+16 to5/exact. 932c explicit signed-byte
  increment reproduces LDRSB/ADD1/STRB, preserving all256 stored low-byte
  results and the u16 MMIO read/OR8000/write order. Unsized dd80
  full-signed indices and318e0 signed-byte indices retain unsized
  declarations; unsupported extent candidates rejected/filtered with
  recorded evidence. Worker coverage:12 required600-budget safe
  sweeps,106218new/0reused variants; natural exhaustions recorded at
  actual monotonic durations. All jobs closed. Current main merged before
  parent acceptance; no target source transition, and old runtime
  provenance remains distinct from fresh current-runtime verification. No
  repeat sweeps or extra matching credit.
- Batch 964 (far, 0/12): All twelve members received a default 600-second,
  two-worker pass. Two reached the full budget; ten exhausted their finite
  scopes naturally. No match or registration. Fresh source scores total
  384 to 337, a safe raw-score reduction of 47; code-identical fences and
  unchanged members receive no gain credit. Each run preserves its actual
  source/tool/runtime provenance and closes all owned processes. The first
  four retain historical launcher 1b58c1d7 evidence; after resume,
  functions five through twelve use launcher bb64d98e with default x87
  precision 53 and no override. Their epochs were fixed through closure;
  earlier completed searches were not repeated. All final source hashes
  and per-function checks are bound in the private batch audit. Incoming
  external improvements and historical tool-score differences are credited
  separately. Full scalar domains, alias-visible loads/stores, callback
  retention and the twelfth inherited conditional text-slot limitation
  remain explicit. No invented zero, unsupported const or gap-derived
  extent was adopted; prior families and bounded rejected probes are
  documented.
- Batch 998 (far, 0/12): All twelve members received the required default
  600-second, two-worker pass: 4 reached the full budget and 8 exhausted
  finite scopes naturally. Searches evaluated 149,983 new and 0 reused
  variants. No match or registration. Fresh raw totals are 499 to 502,
  reflecting the explicitly accepted sixth-function cost; no raw-score
  reduction is claimed. The second function recovers eight bytes to exact
  size. Code-identical arithmetic, ABI and scope repairs receive no
  score-gain credit. Incoming external improvements and historical
  tool-score epochs remain separate. Native helper contracts, full scalar
  domains, alias-visible reads/stores, ordered hardware events and
  inherited conditional stack payloads are documented per function. No
  invented initialization, unsupported const or gap-derived small bound
  was adopted. Every pass captures its exact source, recursive tool
  dependencies, compiler/runtime binaries, flags/header/includes and
  private helpers. All use approved default x87 precision 53 with no
  override. Tool refreshes occur only between closed functions; later
  imports do not rewrite earlier run provenance or justify repeated
  searches. All owned wrappers, workers and compilers are closed after
  final validation. The twelfth off:u32 counterexample demonstrates why a
  small positive range does not alone justify unsigned type changes near
  signed division. The rejected preflight was never launched; the actual
  pass has fifteen freezes. Its b6 alternatives instead have an exhaustive
  low-six-bit/equality proof. The eleventh known load swap is prior/RND
  evidence, not a new successful pairing.
- Batch 990 (near, 3/15): Three new plausible-source MATCHes, parent
  checked and independently reviewed. Candidate paths/SHA256 and causal
  proof: private evidence/batch990-parent-verification.json. Safe local
  maxx s16 preserves its entire initialized range and changes word-spill
  alias dependencies; preserve declaration order. Cached stack pointer
  plus delayed counter init fixes 0208ce30. No extern/parameter narrowing.
  func_02056fb4 was already matched at intake, excluded from new credit.
  All 11 unmatched originals retained. Detailed controls: private
  tests/batch990/lane-{a,b}/report.json and notes/batch990-lane-{a,b}.md.
- Batch 991 (near, 0/15): All15 originals retained: no plausible source
  gain. Parent independently recompiled final sources, authenticated every
  hash and reproduced aligned scores/exact sizes. C4 respected its prior
  cap after fresh intake. Late conditional MOV opcode7b can lack
  descriptor copy bits:16 observed phase records preserved. Rank/selector
  models use actual flags; constructor descriptor claims remain
  cohort-bounded. Shared observers/tools unchanged. No ABI narrowing or
  non-natural draft proposed. Rejected call-crossing and
  signed-overflow/wrapping controls are disqualified information only.
  Detailed reports/proof: private notes/batch991-lane-{a,b}.md and
  evidence/batch991-parent-verification.json.
- Batch 992 (near, 1/7): One new plausible-source MATCH: ov00702140fd0
  adds opt_propagation off, initializes natural active=1 then inactive=0
  locals, safely swaps distinct nonvolatile wc/w1c stores and reuses the
  same values. Parent MATCH and two independent semantic reviews pass.
  Frozen initial study was negative; supplemental safe swap alone worsens2
  to9, then the constant-creation combination matches. Anonymous producers
  retain order; named source Objects themselves have degree0. Six other
  original sources retained. All seven baselines were parent-compiled and
  final hashes checked. Source/SHA and explicit added-pragma correction:
  private evidence/batch992-parent-verification.json and
  tests/batch992/fd0-pragma-correction.json. Rejected store-motion probes
  are information-only, never drafts.
- Batch 993 (mid, 0/15): Model-prioritized mid scope: six functions
  received bounded controls; seven are explicitly intake-only, not
  exhaustively searched. All 13 current main baselines retained; already
  matched func_02036590 and func_02036690 excluded from new credit.
  0204d770 already starts at main score 9. Alternate a28-u16 is
  value/promotion safe but scores 8 with +8 bytes versus 9/exact; raw
  units 810 versus 11. Path/SHA and independent review are in private
  evidence/batch993-parent-verification.json; no clean gain or replacement
  recommended. Parent verified all 13 final hashes, scores and exact
  sizes. Lane reports and native lineage retained. Lane A frozen evidence
  self-hash is stale; parent proof excludes only that self-entry and pins
  the actual container hash. Other 33 artifact pins authenticate.
- Batch 994 (mid, 1/15): Colour order among loop locals: a cross-block
  local is colored before @temps; making it an unused extra register param
  (r3 never read, value assigned before use) colors it last (func_02064f50
  9 -> 0, with i/dx/dy as @temps via call-then-subtract reuse)
  Pool-address temp vs constant temp register swap: hold &global in a
  pointer local assigned just before the constant store; a store/load pair
  that must stay ordered can be made both volatile (func_020a6fd4 15 -> 5)
  Code hoisting of an identical sign-extension from both if arms is
  stopped by spelling one arm with an equal variable (d where b == d);
  size fixed in func_02094eb4 but registers then differ
- Batch 995 (mid, 4/15): A local can be replaced by a front-end @ temp
  numbered below every local (coloured last in its sweep) when it is
  converted at a use: u8 local passed to a u32 param (c4e50), u32/s32
  mixed compare (b7504 cnt == half), signed compare of a u32 ((s32)v >=
  (s32)n, fecf0). Remove the conversion (u8 callee params, consistent
  signedness) and the variable becomes a real declaration-ordered local;
  then order declarations. Conversely a cast at one use can make a
  temp-replaced loop index a real local again: tmp[(u32)i].h0 in
  func_020b7504. After a structural rewrite rerun search.py: func_020fecf0
  needed the merged loop counter plus opt_loop_invariants off, found only
  by the pragma sweep; a block-local u16 assigned in both if-arms keeps
  the u16 truncation as its own lsl/lsr so a later add folds another shift
  (b3cf8). func_020c52a0 was already registered in delinks.txt when this
  batch started (check MATCH with no change); the batch list was stale for
  it.
- Batch 1004 (far-big, 0/1): Under opt_lifetimes off, block-scoped locals
  that live across a call are cross-block vregs: moving their declarations
  to function level before a loop counter renumbers them above it and
  recolours the loop (func_020264fc k/g/bl before oi: 113->102); two
  same-named block locals that both cross calls can be merged into one
  function-level local to fix a swap (d: ->97). A loop counter whose body
  has a store after a call in two or more if-blocks is renamed by CSE to
  an @ temp with the lowest vreg number (common_subs off keeps the name);
  no declaration order or reuse can then number it above codegen temps
  (func_020264fc cleanup loop). ldm/ldmib merging runs after allocation
  and needs registers increasing with address, so a ldmib on the wrong
  pair is a register problem; with ROM registers fed to
  xray.after_allocation the ROM's post-RA order can be checked as a fixed
  point (func_020264fc case-2 tail reproduced from mla y on).
- Batch 996 (mid, 3/15): Loop invariants are hoisted after the preheader's
  own statements, roughly in first-use order: assigning a base pointer
  inside the loop body just before its use (dd = p + 0x88; e2 = buf + 8)
  and using a literal multiplier instead of a preheader local reproduced
  the ROM preheader order (func_ov007_0213f250 5 -> 0; func_02112d28 used
  it for pf). A non-immediate base split as add o,#0xc in the if head plus
  add #0x400 in each arm means the full element address was written inline
  in each arm with no idx/base locals; a 5th stack arg loaded before the
  2nd means the 2nd was an inline expression in the call (func_0210c2d0 17
  -> 0). A spilled s8 a = -1 copied to several locals reloads a's slot
  before every copy only when every copy is s8 too (func_ov003_021344f0 9
  -> 0); under lifetimes off a load the ROM schedules above a store
  through another pointer needs staging into a block local before the
  store (func_02112d28).
- Batch 1005 (far-big, 0/1): Scalars the ROM stores once at definition and
  reloads at every use, in slots just above the outgoing-argument area and
  below the address-taken locals, are spilled register variables, not
  struct fields: declaring off/flag/b20/col24 as plain locals (in reverse
  slot order) reproduced the spill slots and the entry schedule (247 ->
  196). A write-only stack word beside a 4-byte callee result is a
  small-struct return temp: declaring the callee as returning a 4-byte
  union (extern W4 f(...); c1 = f(...);) reproduced the dead store and the
  add r1,sp / mov r0,r1 pointer setup. Constants and temps get registers
  by first-use (vreg) order: writing struct fields in ascending offset
  order and splitting a = b + 12; a = 1 << a; fixed the zero/one constant
  registers in both switch cases (175 -> 95); under propagation off, cs =
  tab[2i+1]; sn = tab[2i]; before the call (the matched sibling
  func_020f9f84 shape) fixed every sin/cos site, and (u16)ang * (u32)-1
  kept the mvn+mul. Under propagation off, loading a multiplier into a
  local just before its first FX use (vx = pos.x before the x product, vy
  = pos.y before the y product) fixed both rounded-FX blocks; for the
  base-address loop, pointer locals pa = l.t6c; pb = l.t3c; fixed the add
  order.
- Batch 1001 (far, 4/12): Repeated rounded FX products (smull/adds
  #0x800/adc) with register rotation: a macro fxm instead of a static
  inline matched func_020d66dc (40 -> 0). Constant-temp numbering can be
  fixed by statement interleaving: in func_ov000_01ffaf78 (propagation
  off, literal 0s) placing p=&z1; p->a/b/c=0 between the a1 and b1 struct
  copies gave the ROM's callee-saved order (46 -> 0); xray's renumbering
  hints pointed at it. Clamp compares where the ROM loads the limit field
  first: load the limit into a local first (m = g.f10; if (g.fc <= m) g.fc
  = m), plus a u32 one=1 local under propagation off for a constant store
  temp (func_0210ecf4). GX quads: copy func_020a0a68's TexCoord(s32,s32)
  with (u16)(s16)(s>>8) inside and compute texture X/Y before half-sizes
  (func_020e67f8, size +4 -> match).
- Batch 1000 (far, 2/12): With opt_loop_invariants off the backend still
  hoists loop-invariant adds/constants, appends them at the END of the
  preheader and numbers them as codegen temps (after locals); write the
  base inside the loop body as a pointer expression (e = (E *)(self + K) +
  i) to get ROM's 'adds after the other preheader code' order
  (func_020c84f4), or a loop bound inline (maxy - 1 > y) instead of a
  pre-assigned local (func_020a0024). Spill-slot order is ascending vreg
  number: read xray.py slots, then declare the spilled locals in reverse
  ROM slot order (function level, nested-block locals are numbered lower);
  this plus loop_invariants off matched func_020c7448, and fixed most of
  func_020c4364/func_020b3208's slots. Chained assignments change codegen:
  *oa = *ob = 0 made both stack params load+store to their home slots
  (frame -4); r8->f8 = r8->f9 = 0xff produced the ROM's lone 'mov r0, r0'
  nop (func_020c84f4). Variables the ROM spills to ONE slot across
  separate code regions (found in func_020a0024) mean lifetimes off.
- Batch 1007 (far-big, 1/1): func_0203761c (58 -> 0): cases 3 and 4 used
  the same registers everywhere in the ROM (b r8, k r3, a r9, x r4, sc r7,
  sd r6, f sl), but case 4's block-local copies came out rotated. The
  cases share function-level locals x, sd, sc, b, a, f, k, and the
  function is built with #pragma opt_lifetimes off, so each variable is
  one vreg across both cases. With lifetimes on, the case-4 web became a
  split temp coloured in a different sweep. Dead entry stores that reorder
  discovery changed the case-4 allocation but did not help. Inner loop
  over tmp2: the loop-invariant idx*0x14 was hoisted by the IR (preheader
  codegen number, coloured before the loop temps, r0) where the ROM had
  r3. #pragma opt_loop_invariants off leaves the hoist to the backend,
  which keeps the body's vreg number (xray: renumber v470 above v486 -> 0
  left). u8 hr = h & 0x1f then gives and#31;lsl#12 with no fold. Under
  loop_invariants + strength_reduction off, arr[k + C] loses the add
  base,k ; ldr [#C] form (it becomes add k,#C ; ldr [base, k, lsl]).
  Respell it (arr + k)[C] or (&a->b10[k])[1]: 4 sites here, all exact.
- Batch 1008 (far-big, 1/1): func_0207f324 (244 -> 0): the struct L of
  stack scalars was really spilled register locals. Plain locals declared
  in reverse ROM slot order fixed the slots (244 -> 174). sp18/sp5c/sp60
  and the 13 flags fA..fM as u8 restored the per-copy reloads of fA's slot
  in fC = fA; ... (with the chain fB = fA = 1) (-> 99). The original needs
  common_subs ON: the inline static s32 ltff(A *a) { return (s32)(a->h4 <
  0xff); } gives the ROM's movlo/movhs/cmp #0 materialized bool, and CSE
  shares the a->h4 load with the next call. Under CSE a u32 local stored
  into an s32 field (lt.tcnt = cnt) split cnt into an @temp with the
  lowest spill slot; matching the types fixed it. Other shapes: a dead
  duplicate beq is if (x != 0 && (x == 0 || !bit)) goto top; the backend
  reused a hoisted ctx+0x1b8 (split 0x9db8 offset) from one wait loop at a
  later call, and a copy u8 *o = (u8 *)ctx; for that loop's address
  stopped it. Hill-climbing the order of the struct-field stores in the 3x
  EBLOCK macro took 41 -> 0. The draft had two real behaviour bugs, found
  from branch targets: the b6 flag store sat inside the b35 != 7/8 test,
  and the YIELD(1)s were really YIELD(r4->b7).
- Batch 1006 (far-big, 1/1): Loop/block register swaps from a mul index
  (i*6) emitted after the RHS load: compute kk = i * 6; as the first
  statement of the body and store through *(s16 *)((u8 *)&base.F + kk);
  codegen then emits the mul first, the first schedule keeps the index
  live across the loads, and the counter/temps take the ROM's registers
  (fixed all three branch-2 loops and the rotate-loop copies of
  func_02034164, 91 -> 0 with the next two). Commutative sum with operands
  in the wrong order and the sum/load registers swapped: write it into a
  fresh variable as sa = x; sa += y; (the load of x is numbered before the
  sum), then put the first use before the second sum; a = x + a and a += x
  leave the order unchanged. An add rN,rN,#1 loop increment pulled into an
  after-RA stall that the ROM keeps last means the ROM split the long
  block right before it (raw pcode count > 100 at that statement
  boundary). Probe the missing count with dead duplicate stores, then
  replace them with natural extra raw pcode such as chain assignments (x0
  = v3[0] = expr).
- Batch 1009 (far-big, 1/1): func_02087060 (lifetimes off, 2-case switch,
  register-only diff 85): xray graph what-ifs showed the ROM uses ONE s32
  counter for every outer loop in both switch cases and ONE T* for every
  table (the U table reached through a cast); with those merges the graph
  needed only @-temp order changes. Then a source-level simulated
  annealing over which local fills each role (counters, pointers, channel
  and clamp temps, typed u8/u16/s32/u32), the clamp-copy statement order
  and the declaration order, scored in-process with match.score (~4
  evals/s), went 289 -> 30 in 3 min; batch 981's anneal without cross-case
  sharing stayed at 85. Under opt_lifetimes off many locals still become
  @N temps (their own vreg dead): an array index used before and after a
  conditional, a u8 assigned by implicit narrowing (u8 x = p & 0x1f; not
  with an explicit (u8) cast into s32/u32), and clamp copies of a stack
  byte whose stored value is forwarded (r = cr). Declaration order is
  inert for those; the order of the copy statements ({ b = cb; g = cg; r =
  cr; }) sets their @ creation order and so the colouring order, without
  changing the schedule. Last two fixes on func_02087060: moving the hb
  global load one statement down (after the red channel) renumbered two
  codegen temps and fixed an r1/r2 swap (18 -> 6) with the same schedule;
  then the STEP7 inner counter reusing CALC1's blue-channel local (6 ->
  0). A u32 palette local gave lsr where the ROM has asr: keep it u16/s32.
- Batch 1002 (far, 3/12): ov000 GX vertex builders: pack as static inline
  pk(s32 hi, s32 lo){ s16 h = hi >> 8; s16 l = lo >> 8; return (u16)l |
  ((u16)h << 16); } (no volatile); the two-word data_027e1174 copy as *(P8
  *)&r4->fX = *(P8 *)data_027e1174 so both loads precede the stores.
  Matched c3f8/cab4/bfac, closed most of b53c/b8bc/bbf8. Negated
  coordinates stored to s32 fields: declaring the negations u32 (bitwise
  identical) fixed their register order in bfac; also check stack colour
  params against callers (col24 is a u16 -> declare u16, codegen keeps
  ldr). xray 'merges that help' found a real merge in 0213a300: two
  counters never live together that the ROM keeps in one register (n and
  j) -> one variable, 43 -> 16 with lifetimes off.
- Batch 1010 (far-big, 0/1): Under lifetimes on, a loop counter used as
  s->e[k] index in an inlined helper coalesces into a low-numbered @ temp
  (not the named object) whenever a nested if inside the helper is
  followed by another s->e[k] use; opt_common_subs off or propagation on
  retains the named object. Check with xray.py raw: the named local shows
  degree 0. xray what-ifs scale past single renumberings: pickle
  xray.analyse()'s (p, want) and call xray.simulate(p, number={v: pos},
  drop=..., late=...) for multi-vreg renumberings; on func_020d1020 this
  showed a 2-vreg renumbering fixes case 4 and that the case-5/6 counters
  must be numbered among the codegen temps. A single-def local assigned
  from a call result keeps its value in the call's codegen vreg (named
  object degree 0) even across blocks; loop counters (two defs) keep an
  object vreg.
- Batch 1011 (far-big, 0/1): A named pointer local that always colours
  ahead of loop counters which are CSE/lifetime @-temps: a dead self-copy
  `g = (G *)(u32)g;` before the loop turns g's loop web into a
  SplitOffRange temp numbered below the CSE temps (func_020f0518: g/i
  r4/r5 swap fixed, 228 -> 172) To learn which pass created an @N temp,
  adapt mwccarm-decomp/tests/frontend-numbering/probe.py (ROOT, inputs)
  and look up the TEMP callsite in mwccarm-decomp/symbols.tsv: 579ebd
  UnifyCSETemporaries, 58115f SplitOffRange, 581d78 ExpandIR1, 545fdb
  conditional lowering
- Batch 1012 (far-big, 1/1): lifetimes off: a block-local whose ROM
  register is swapped with a function-level local: hoist it to the other's
  declaration slot and declare the other last; xray whatif --order a,b
  confirms before editing (func_ov003_02138fec 88->39) ROM computes (base
  + i*4) - start*4 with start*4 spilled before the loop: write (pts + idx
  - start)->x, not an explicit off4 local; mwcc hoists start*4 itself and
  the spill store lands after the counter init loop counters the ROM keeps
  in different saved registers per loop are different source variables:
  reuse the existing locals the ROM register already holds (k, idx), and
  reuse a dead local (h2) for a late temp to split a long lifetimes-off
  web
- Batch 1013 (far-big, 1/1): Under lifetimes off, a local the ROM colors
  before all params (r4 below params in r5-r7) matched as an extra unused
  trailing param, assigned before any read; the reused second param took
  the two values (b, v) the ROM keeps in r6 (61 -> 8). A spilled flag
  stored as 'mov rK,#1; mov r0,rK; str r0,[sp]' where rK is the loop's
  hoisted constant: put 'flag = 1;' after the loop label (the loop never
  writes it) so the hoisted constant is defined first (4 -> 0). An
  assignment the ROM schedules before a call (mov r5,#1 before bl) is
  written before the call in source: 'i = 1; f(7, o);' not 'f(7, o); i =
  1;'.
- Batch 997 (mid, 1/1): Global-init function where a struct global's str
  was hoisted early with its pool load first but its base in r0: declare
  the struct extern at its real size (0x60) so the alias rule no longer
  orders its field stores, and write both field stores last in source.
- Batch 1003 (far, 3/3): func_ov003_0213aa0c (28 -> 0): param in sl above
  every local means lifetimes off; merge the gate/p pointers into one B*
  (cast to A* for the gate fields), reuse t as the flag and both loop
  counters, write t = found = 0 for the ROM's mov r4,r8, and declare t,
  sc, r6, p, found, idx in ROM register order. func_ov003_0213b054 (32 ->
  0): the ROM reloads spilled locals at every use, so drop the draft's
  volatiles and use lifetimes, loop_invariants and strength_reduction off.
  Assign the row/f base pointers inside the loop body so the backend
  hoists them after the j=0 store, and write (row + j)[0x74] to get
  add;ldrsb [r,#imm]. func_ov003_0213b858 (91 -> 0, rewritten): lifetimes
  off with one counter for k and m. Declare every local at function level,
  register locals in ROM register order, then the spilled ones in reverse
  ROM slot order. Keep the call result and index ee2c after the tbl math,
  and write the loop bound n*0xf0 (n = W-1) and curOther+1 inline (the
  backend hoists them). last = acc goes before the c14 call.
- Batch 1026 (far-big, 0/1): Under opt_lifetimes off, block locals not
  live across a call are numbered as codegen temps whatever their scope:
  moving dt/a/b/c to function level or merging them across blocks gives
  byte-identical code (func_020264fc); only call-crossing locals act as
  function-level vregs. A u32/s32 loop counter used as an array index in
  2+ if-blocks with a store after a call is coalesced into a CSE temp
  (lowest vreg, union keeps the lower root). `long`/`unsigned long`
  counters stay real locals but let CSE reuse i*stride across the calls,
  so the type choice also changes the mul count. One extern struct
  spanning neighbouring symbols (data_02128340 covering 344..360 and
  584..594) makes mwcc share one base register instead of separate sym+off
  pool loads; when the ROM loads each field address from the pool, keep
  separate externs.
- Batch 1014 (near, 3/15): A volatile local used only to force reloads can
  hide the real cause: func_020c4f6c's s+8 base was mwcc's split of a
  non-immediate offset; one local per combined offset (bb = s + 0x10808,
  base1 = s + 0x10008) makes the shared s+8 a high-numbered temp with the
  ROM's spill slot and placement. Raw u8* + i*stride pointer arithmetic in
  drafts can be the whole problem: typed element arrays (e->sl[x].field at
  each store, ((TB *)e)->tab[v & 1][i] inside the loop) fixed a
  pool-constant/pointer register swap (func_0203dde0, after restoring
  natural store order) and a hoisted and/lsl schedule (func_0203f1f0).
  func_0203dde0 and func_0203f1f0 share one struct (tab[2][4] at 0x10,
  0x44-byte slots from 0x30, f140/f143/f144); its siblings likely want the
  same layout.
- Batch 1015 (near, 6/15): Follow the ROM's instruction order literally:
  func_0210ad1c matched by bumping the counter between the element load
  and the store ({ Obj *t = tab[i]; i++; t->b27 = 1; }), which renumbered
  the constant temp after the pointer temp. Chained stores fix zero-mov vs
  address-add first-schedule rank ties: a[0].f8 = a[m].f8 = 0
  (func_ov003_021399a4); a dead duplicate field store with natural store
  order fixed a constant-register swap (func_020db480). Alias edges: a
  global field read through a block pointer local (G *g_ = &data_X;
  g_->f1c) avoids the doubled-offset worst-case alias (func_0210eed0); one
  stack struct holding all address-taken bytes aliases unknown-pointer
  stores, separate locals at the same offsets do not (func_020c89d4, also
  fixed its prologue); (s8 *)((s32)g + 0xd6e) keeps base+const
  unreassociated for an indexed read (func_ov004_0213b74c).
- Batch 1016 (near, 2/7): Callers that all mask with and #0xff before the
  bl mean a u8 param; storing the param to a byte field then reading the
  field back (o->f = v; t = o->f >= 3 ? 0 : tab[o->f].b) reproduces an and
  #255 the u8 param would otherwise drop, and extern const on the table
  lets its load pass the store (func_ov012_0213633c). A temp in ip where
  the ROM uses a callee-saved reg can be fixed by renumbering a
  NON-neighbour: xray whatif --at vP=N on other locals showed colouring
  the loop pointer first gives r6; assigning the pointer inside the loop
  body (q = buf + 2; q[i]) under propagation off gives it a late codegen
  number (func_ov007_0213d4f4). Backend CSE carries values only into
  single-predecessor children of a region (mwccarm-decomp
  notes/guide-backend-cse-retention.md): copies and commuted operands do
  not stop it; the ROM's recompute needs a multi-predecessor block or a
  separate region root.
- Batch 1017 (mid, 2/15): Two rounded s64 FX products differenced: s64
  locals with separate += 0x800 gave product-temp register swaps; one s32
  local per rounded product, single expression each, in ROM load order
  matched (func_02033a34 16 -> 0). Lifetimes off: an if/else or ternary
  pointer select becomes an @ temp numbered just above the params, so a
  local the ROM colours after it cannot be numbered below; unused trailing
  params (s32 res, T *t) assigned before any read fixed it (func_02060588
  12 -> 0, after first spelling nxt as if/else to get the ROM's moveq
  shape). mwcc hoists identical leading instructions of both if/else arms
  into the branch block after pcode copy propagation, so r6 = r5 vs r6 = k
  in the arms still merge (func_02035660).
- Batch 1018 (mid, 0/15): A global loaded after a store in the ROM: hold
  its address in a local (T **pt = &data_X; t = *pt;) under propagation
  off, after the store (func_0208f100 6 -> 3); the remaining pool load can
  still be hoisted by the after-RA reschedule when it gets a free register
  mwcc hoists an identical sign extension ((s8)b) from both arms of an if
  above the branch even through copies and with every opt pragma off; only
  a different source variable in one arm (d where b == d) stops it
  (func_02094eb4) search.py --modes roles can run far past --time
  (func_0209a46c with 0 movable webs ran over 1 h; func_0209c930 over 16
  min with --time 300): watch the PID
- Batch 1019 (mid, 4/15): Params masked inside a loop ((m & K) tests):
  write them inline under opt_loop_invariants off alone; the backend
  hoists the ands in reverse use order with the ROM spills (func_020d75b0
  matched; hand-hoisted volatile locals did not) mwcc splits a
  non-immediate offset through one shared base: write s + 0x10008 and s +
  0x10808 as combined offsets (ROM add r4,s,#8; add r7,r4,#0x10000) -
  func_020c5f50 12 -> 2 A write-only stack array the ROM keeps:
  non-volatile with x = arr[i] = f() keeps the store from r0 (volatile
  stored from x) - func_020e72e0 9 -> 2 ROM (base+K)[idx] addressing for
  an indexed struct field: ((E2 *)((s32)p + K))[i].w with the field at E2
  offset 0 - func_ov003_0213a300 11 -> 4 Drafts with hand-hoisted loop
  invariants (masks, y - cy, (u8)y, pp[sel], 3 - v, m / 50): write them
  inline in the loop body and add opt_loop_invariants off; the backend
  hoists them in ROM order - matched func_020d75b0, func_020c304c,
  func_02112384, func_021042f0
- Batch 1020 (mid, 5/13): Pointer cursors the ROM keeps in r0/r1 of a leaf
  function: reuse the incoming param as one cursor (src = map + 0xc1; map
  += (row << 7) + 0xc1;) instead of fresh locals; func_ov006_021345b8 6/+4
  -> 0 with plain s32 counters. Under lifetimes off an element copy
  through two pointers (cur->id = nx->id; cur->val = nx->val) swapped
  r0/r1; storing through the array, t[j].id = nx->id; t[j].val = nx->val,
  fixed both ov004 siblings (02137d90, 02137fec). Two equal counters (i ==
  j throughout) need not be split by narrowing one to s8: both s32 at
  function level with the right declaration order (t, i, gg, j, q) matched
  func_ov006_02135db8; byte index as *(s8 *)(p + f100 * 5 + 0x74 + i) on
  u8 *p, since u32-cast sums flipped the add operands.
- Batch 1021 (far, 2/12): lifetimes off, param cursor and a local swapped
  (Still open func_02036f48): a plain copy p = p0 coalesces into the
  param; t = *p0; p = p0 + 1; with p a fresh local declared first gives p
  its own number above the locals, p0 still shares the register and the
  post-increment ldrsb still forms. Three-channel lerp (func_01ff9808):
  one s32 x reused for all three channel values under opt_lifetimes off
  keeps them in one register; native / instead of calling _s32_div_f. Two
  locals shared by both arms of an if, one arm loads them in the reverse
  order: swap their roles in that arm only (func_0204e4ac); block-local or
  fresh variables there blew the whole function up (145). Do not trust a
  'natural' rewrite to start lower: func_02026fa0's Ghidra-order global
  stores scored 81 vs the draft's 63; always rescore the batch before
  reporting.
- Batch 1022 (far, 1/12): A mvn r0,#0 before an early popcs can be a local
  (v = -1) scheduled early, not a return value: func_020f2ec0 was void (as
  Ghidra said) and making it void fixed the whole param/local callee-saved
  order (47 -> 1) Byte-valued trailing params (callers pass (u8) results)
  as u8 fixed a stack-param spill order (str r2 before r0/r1) in
  func_020fb4c4 Two volatile loads then two stores per pair: write each
  value as one full expression from its volatile load (x = (va[i] & M) + K
  | F;) before the stores instead of x = va[i]; ... (func_020eaafc 24 ->
  13)
- Batch 1023 (far, 5/12): Try a static inline helper as a macro (and vice
  versa): func_ov000_01ffbbf8's pk inline under propagation off rotated
  registers (37); the same body as a #define matched. Rounded FX sums with
  one trailing umull+2mla and a hoisted 0x800/0 pair (func_ov000_01ffe198,
  49 -> 0): prop off, FM as a macro, per output tb = FM(B,..); ta =
  FM(A,..); tc = FM(C,..); o[k] = tc + (ta + tb); macro sums are
  reassociated, temporaries fix the order. Scheduling diffs in field-load
  blocks (func_0210899c): prop off and stage every loaded field in its own
  local, then let search.py order mode find the load order; a 0x7fff/-999
  pair built by rsb/sub from a 1 register needs a literal-1 store placed
  before it (func_ov004_021356f0).
- Batch 1024 (far, 9/12): func_ov004_02138f3c matched with the loop
  counter i as an unused second param (void f(O *o, int i)): the ROM's
  first instruction after push is ldr r1, =data, which overwrites r1
  before any read, and i = 1 is assigned before every use; the only caller
  (func_ov004_021390e0) passes one arg. That colours i after the e+i*12
  CSE temp q under lifetimes off. Loop counter in r0 across two loops
  around a call (func_ov005_02136e74): lifetimes off and reuse the counter
  for the call result passed in r0 (i = f(0x16); g(i, ...)); precoloured
  coalescing pins the whole web to r0. A late CSE temp gets a later spill
  slot than a local: writing (s32)((u32)i << 2) + 7 inline at both uses
  instead of a block local matched func_ov005_02135004's slot order; and
  the sibling func_ov004_02138288 style (lifetimes+prop+SR off, per-case
  block locals, brute-forced case-block declaration order) matched
  func_ov006_0213365c.
- Batch 1025 (far, 0/2): Two near-misses are pure post-allocation
  scheduling ties (opcode rank, spill-store placement); xray.py sched
  explains them but statement reordering does not reach them.
- Batch 965 (far, 1/12): New MATCH ov011_0213dec0,696bytes: RND
  roles42to16 lead assigns separate opaque fullword result roles; one
  parent600-budget safe declaration-order sweep matches after28.316mono
  seconds/1435new/186reuse. Whole best/raw identical and read; check/add
  verified. Original actorword read before sentinel, mutable owner
  reloads, call/argument order and case2 aliases retained. Five improved
  unmatched drafts:ov0079b10 24to15/exact,ov0083816843to42/exact,ov0093456
  c45to19/exact,ov011376b035/-4to34/exact,ov011ec3846to37/exact. Six valid
  unchanged baselines win ties. All12 selected sourcehashes/scores/checks
  freshly parent-verified after merging main4961ee83. Completed historical
  worker sweeps retained with exact hashes/monotonic times and
  natural-exhaustion evidence, separately from current-tool re-review; no
  claim current-generator exhaustion and no repeat runs. Unknown extern
  extents/constness filtered transparently where unsupported. Full input
  ranges, callback/MMIO/alias/partial-output behavior preserved; only
  newdec0spelling required newcoverage. Evidence under codex_a_965_work.
- Batch 999 (far, 0/12): Native fullword actuals, callback reloads,
  byte/halfword alias ordering and partial storage geometry were audited
  before searching; returned count bounds do not establish caller buffer
  capacity. Correctness-only spelling changes receive no matching credit.
  Promotion-safe signed32 green storage preserves signed CALC deltas and
  division where u32 would change meaning. That spelling and a declaration
  move improved func_020866b4 from 149 to 147 to 141 at exact size; APPLY
  still wraps to byte before its 31 clamp and uploads fullword counts.
  External rnd gains are credited on func_0205e280 (21 to 18) and
  func_02077200 (32 to 14); the sixth historical raw 24 search did not
  generate 18. All required passes requested 600 seconds and 2 workers;
  finite exhaustion and the two full twelfth runs report actual elapsed
  times and counts. Raw score and size-weighted cost remain separate.
- Batch 1029 (near, 0/15): func_02050e28: a literal 0 call argument inside
  a loop, with propagation on and the counter's i = 0 in the same
  preheader block, becomes the ROM's mov rX,rI copy of the counter's zero
  (hoisted constant); under propagation off it stays mov rX,#0. A hoisted
  loop-invariant constant is a codegen temp numbered above every local, so
  no declaration order can colour a local before it; xray what-ifs that
  renumber it are not reachable from C. In this batch every remaining diff
  is a post-RA reschedule (or missing reschedule) of a block with spill
  code or a coalesced copy; check xray.py sched for the
  before/after-allocation state of each variant, the score alone does not
  show it.
- Batch 1027 (far-big, 0/1): Same-type-only roles coverage left nestedadd
  countercoalescing unresolved; valid unchanged baseline39/exact retained.
  Mainrun1785.659801792s/9180new plus recorded19.953672209s/95new
  supplement,1805.613474001s/9275new total,0cache. No new matches or
  tracked source changes; prior old spellings not repeated. Fresh parent
  currenthash/score/check agrees after mainmerge; historical worker
  seed/tool/runtime and closure proofs remain separate from current-tool
  verification.
- Batch 1028 (far-big, 0/1): Same-type roles did not improve165;
  raw/weighted/seed/current nativecode and relocations agree,
  originalbaseline retained. No source change or registration. Private
  parser seed corrected g=(G*)(u32)g to g=(G*)((u32)g) for cflow
  rendering; rejected invalid-emitter search retains separate evidence, no
  inventedcoverage. Validrequired1800-budget run actual1785.568s reported
  honestly.
- Batch 1036 (far, 0/12): Native access widths/order, callback reloads,
  whole object representations and partial storage were reviewed before
  search. Declared array sizes do not establish caller capacity; unknown
  payloads and native guarded-divider behavior were preserved without
  extra initialization. Current-claim raw total 795 to 790: 3 recovered
  policy points on func_0203f708 and 2 new points. Historical main gains
  on func_0203c504 and func_0204f6c0 are preserved provenance, not this
  claim delta. Correctness-only spellings receive no matching credit.
  Members 1–5 searched before the diagnostic-only main 2a67e86b merge
  65b38734; members 6–12 afterward. Generation/compile files, four actual
  binaries, header/flags and refreshed scopes were unchanged. All passes
  requested 600 seconds/two workers; exact finite exhaustion/cache counts
  remain in each result. No native relocation-offset equality is inferred
  from seed-to-candidate equality. func_020b2ff0: func_0200157c and
  func_02009544 initialize or copy exactly 48 bytes, leaving B offsets
  0x30..0x37 and tail bytes untouched. The native SP+0x48+cnt*68 store
  precedes the count guard; E[4] is a partial view. In func_020b3208 the
  full 64-byte copy must retain bytes named padding: the draw helper reads
  C offsets 0x24/0x28 and alpha bytes 0x3c..0x3f. func_020c59e4:
  func_020c41a4 can return without writing either output. Preserve
  entry-SP-44/-43 bytes and the count-before-array halfword stores,
  including alias at index 0x400. Captured buffer size and the W array
  declaration establish no live dimension, count or capacity bound.
- Batch 1037 (far, 0/12): Batch baseline 893 to selected total 827: 62 new
  points and four historical policy-recovery points, two each on the known
  blend twins. Earlier external gains already in the batch baseline are
  preserved without new credit. Each member received its own required
  default search; the eleventh also received a separately approved roles
  pass with distinct seed, capture, output and closure. Native conditional
  payloads, fullword ABI, complete relocation payloads, callbacks and
  partial storage were reviewed. Declared local/heap array sizes do not
  establish capacity. No arbitrary initialization, bounds, const,
  disjointness or quiescence assumption was added. The ninth
  unsupported-mode register gap and other inherited unmatched
  layout/reload limits remain explicit. Roles mode can reorder initialized
  top declarations even when their webs are pinned. Splitting top
  initializers into ordered assignments preserved code while keeping top
  declarations uninitialized through emission, hoisting and sinking.
  Default freeze does not constrain roles; actual web/holder types and
  rebuilt scopes were reviewed, with own pointer types only. Original
  guard failures, rejected/duplicate probes and historical completed runs
  remain immutable.
- Batch 1030 (near, 0/15): All15 unchanged valid baselines retained at1-4
  aligneddifferences and exactsize; no newmatches/sourceedits.
  Wholeweighted/raw, nativecontract/alias/MMIO/unwritten audits saved,
  allownedjobsclosed. Currentparent sourcehash/score/check verified
  aftermergingmain4ea8be3b. 185220 evaluator-new and7503 cached
  evaluations across14 newconfigured600-budget searches; 8c00 retained
  exactseed prior coverage570s/22421new rather thanrepeat. Counts are
  evaluation totals, not globally deduplicated. Actualelapsed, normalroles
  cleanupreserve closures, supplements andnaturalexhaustions recorded
  separately. Prooflimits explicit: inherited8c00 history lacks
  originalPID/monotonic; lastworker patchedxray binaryhash
  capturedatcompletion only. OriginalMWCC/DLLs/runtime/tools/seed hashes
  bound. a300 exceptional sqrt r4clobber and unordered_fls/BLO path
  preserved bynativeidentity, no genericABI assumption.
- Batch 1038 (far, 0/10): All ten authoritative far functions completed
  their own reviewed default search with a 600-second budget and two
  workers. Raw total 542 to 535: seven new points on ov011_021376b0, zero
  historical recovery points and zero new MATCH. Existing size +4 on
  ov007_0213df34 remains; all other sizes are exact. Actual elapsed times,
  new/reused counts, raw versus weighted cost and normal finite
  completions are retained in per-function evidence. The fifth function
  also completed an approved roles pass on a code-identical safe spelling.
  A no-op cast-collapse counterexample was rejected before search:
  deleting an inner byte-pointer cast changed pointer arithmetic. The
  selected volatile Ent field view preserves every cast and initialized
  declaration, including final tidy. Own pointer types only; normal roles
  completion was 585.487 seconds with a 15-second tidy reserve. Default
  historical artifacts remain immutable and selected fifth
  validation/closure are nested roles evidence. Preserve native
  partial-storage geometry and mutable reloads: acceptance guards do not
  filter scored variants or replace full ABI/value/alias review. Examples
  include five-of-eight initialized bytes, unbounded signed table/group
  counts and signed-halfword wrap before a second compare. No new
  initialization, capacity/const/quiescence promise or field/ABI narrowing
  was adopted. All owned jobs are closed. Nineteen tools and four runtime
  hashes were fixed across the batch; the incoming documentation-only
  merge changed no generator, compiler, header, flags or native inputs.
  Complete incoming object identity is not native byte/relocation-offset
  identity.
- Batch 1032 (mid, 0/15): All15 original valid baselines retained with
  exactsize; no newmatches, sourceedits or copied role outputs. Full
  currentparenthash/score/check agrees after main55f2f309 merge. Each
  worker whole-read original/weighted/raw and
  nativecallee/alias/MMIO/unwritten contracts; all jobsclosed. 153744
  evaluator-new and6cached evaluations:14 newconfigured600-budget roles
  runs with actual normaltidy-reserve closures near585s, plus finite
  fulls32 aggregate field-order family naturally
  exhausted120variants/14.611s. Old exactseedcoverage/deadends not
  repeated; no reserve supplements or recursivebest rounds. Coordinator
  warning about roles initialized-declaration/cast-collapse bugs recorded:
  selectedsources are byte-identical originalbaselines; parser-only seeds
  and displayed bests have preserved nativeidentity where tied. 486b0
  stagedtint9 and2d250 finitefamily23 lose to valid6/7baselines. No safety
  claim for every generated descendant; cast/initializer semantics must be
  rechecked before future adoption.
- Batch 1031 (near, 0/3): func_ov009_02132fc0's last pair is a
  pre-scheduling raw-PCode block split position issue (xray raw O-line
  block sizes 53/31 show it); a fix needs the join block at line 60 to
  start later or cost fewer raw pcodes per statement, not register or
  order tweaks. Dead local copies, unused goto labels and comma-joined
  statements do not change the raw-PCode split count in this function.
  func_ov013_02133088: pre-RA pressure mode
  (docs/research/mwcc-regalloc.md:243) is the likely mechanism for the ROM
  putting the param copy before a due-deadline pool load; next try ways to
  raise live vregs at the entry block without adding code.
  func_ov007_0213a70c: xray merges need a second reaching def of r5 at
  line 175 to survive copy propagation; none found that keeps the ROM
  code.
- Batch 1035 (mid, 1/5): When a mismatched vreg interferes with a
  precolored arg register (N line in xray raw lists real regs 0-3), the
  cause is pre-RA schedule placement of the arg setup, not vreg numbering;
  source-level reorderings of the same statements are normalized away
  here. Stack slot order of two address-taken locals followed declaration
  order: swapping the decls moved 7 diffs at once. func_ov012_02136b54:
  the f98 |= 4 rewritten as a local read before the clamp and stored after
  it (fl = a->f98 | 4; nx = a->f88 - 1; if (r4 > nx) r4 = nx; a->f98 =
  fl;). Because fl is live across the r4-clamp block boundary it becomes a
  multi-block local with a low vreg number, so it is coloured after nx and
  nx gets r0 as in the ROM; the scheduler then moves the str back above
  the clamp. When a load must be coloured later but copy propagation
  forwards it to its single use, keep its value live across a block
  boundary (store after a following if) so it becomes a real low-numbered
  local. LI hoists global addresses in first-use order inside the loop;
  when two stores in a block hit distinct globals, the source order of the
  statements sets the hoist order even though the scheduler restores the
  ROM's store order (func_ov013_02134100).
- Batch 1047 (far, 0/12): A loop counter xray lists as an @N temp
  (coloured before every declared local) becomes a real local when
  declared signed long; with a fresh variable per loop and declaration
  order this fixed func_020ff458's second loop (32 -> 18) and
  func_ov003_0213ca88's i (96 -> 83). ROM str r0 of a call result before
  mov rN, r0: write n = (T)(o->f = f(..)) so the store takes the call
  result, not the copy (func_020ff458). Two adjacent field loads merged
  into ldmib (size -4) where the ROM has two ldr into descending
  registers: read the second through ((volatile T *)p)->f to stop the
  merge (func_ov003_0213be28, size exact).
- Batch 1046 (far, 1/12): Under opt_lifetimes off one variable is one
  register: a ROM loop counter in a callee-saved register inside a
  call-free loop means it shares a variable with a call-spanning loop;
  regroup counters/temps by ROM register (func_0207bbfc 38 -> 0,
  func_020a88d8 137 -> 59). xray whatif --merge confirms a grouping before
  editing. Read the callers' casts for parameter types: callers passing
  (u8) p6/p7 plus matched callee prototypes (u8/u16/s32) fixed the last
  stack-param reload order in func_0207bbfc. A call result always lives in
  its own codegen temp numbered at the call; the receiving variable
  (local, param, reused var) does not change its colouring order.
- Batch 1045 (far, 5/12): @ temps renumber registers: u8/s8 locals are
  ExpandIR temps numbered by expression use order (split d = f(a-x) +
  f(b-y) into two statements, func_0205c904), (u32)x casts at uses and
  comparison/ternary assignments (mw = a > b) also make temps, a dead
  lookup index reused as a later loop counter gives that loop an @ temp
  (func_0203c504); u32 counters with x = (u8)(x + 1) and no casts stay
  named locals in declaration order (func_0205c6bc) Stack and global
  aliasing: one stack struct holding base/col/pts/v/d made the base store
  alias later loads; separate locals with the same slots matched
  func_0203c504. An extern array at its real size (S g[11]) makes
  low-offset stores independent so another global's address load hoists
  (func_02041e88) G3_TexCoord/G3_Vtx as #define macros plus
  opt_propagation off matched func_0204b7cc; func_0204f6c0 went 63 -> 4
  once CSE was back on. mov rA,#0 ... mov rB,rA before two zero stores is
  constant synthesis: store the first zero before the intervening stores
  (fixed the -4 size of func_0203c504/func_0203f708)
- Batch 1048 (far, 5/8): Loads of one global scheduled above stores to
  other globals (no alias edge): put volatile only on the accesses the ROM
  orders; a counter read through a volatile cast with a plain store, x.f =
  ((volatile T *)&x)->f + 1, keeps the load after a volatile store while
  other plain reads of the field still CSE (func_ov013_02133584/021338fc;
  H data_ov013_0213d170 must be declared at its real 0x14 size;
  func_ov013_02134100 shares these globals). lifetimes off: count the
  ROM's callee-saved locals and reuse one local for values with disjoint
  lives (casts), declared in ROM r4.. order; a pointer the ROM colors
  after the params (fp after o in sl) is a block-local { E *e = ...; }
  (func_ov011_021399fc, func_ov011_0213a9d4). opt_loop_invariants off let
  the backend hoist loop constants/adds in first-use order, fixing their
  colors (func_ov008_02138168); && flag spelled f = 0; if (a == 0) f = b
  == c; keeps mov #0 + moveq #1 (func_ov012_0213456c).
- Batch 1044 (mid, 2/5): lifetimes off: a conversion at a use (s32 local
  passed to a u32 callee param) turns the whole local into an @N temp
  numbered below every declared local (colored after them); declare the
  callee param with the local's type (func_0205def4(void *, s32)) and the
  local is numbered as a declared local again (func_0205e280; signed long
  did not help there). lifetimes off: declaring a local last gives it the
  lowest local vreg; it is then examined first in its simplify sweep,
  keeps degree >= K until the last sweep and is colored first (lowest
  callee-saved reg) - same effect as the unused-trailing-param trick
  without a fake param (func_02077200 s2, then a 7-local declaration brute
  force). Spill-pick order decides who keeps a callee-saved reg:
  cost/current-degree, lowest first; a temp with cost 2 is picked before a
  cost-3 value and colored after it (func_ov007_0213a70c), and extra
  overlapping temps keep a local's degree high so it is picked earlier and
  spilled (func_ov009_0213456c k).
- Batch 1040 (near, 9/15): Narrow types make spill code alias: a 4-byte
  spill reload or store of a u8/u16/s16 local or param runs past the
  object, so it gets the worst-case alias and keeps its order against
  outgoing-arg stores. When brief's resched line says 'the ROM's order is
  our first schedule's', take the narrow types from the callers' casts and
  from matched callee prototypes (u16/u8/s16 params, a u16 return), all
  together. Matched 020c5f50, 0207680c, 02076bb8 and 020c5758 (020c5758
  and 020a652c can come off the guide's Still-open stack-param list). A
  value the ROM keeps in a preheader register among the backend-hoisted
  constants (a zero copy, x0 + w, a global pointer load) goes inline in
  the loop body under opt_loop_invariants off, with literals passed
  directly; the backend hoists it after any store and numbers it among the
  hoisted temps (02050e28, 0208e6cc, 0208f100). Stack params read as *(T
  *)&param in a loop become memory params whose loads are hoisted into the
  preheader after i = 0 (020a652c). When the ROM rescheduled an else-arm
  after a predicated then-arm and ours did not, swap the arms (if (c != 0)
  {else} else {then}): the b to the join is deleted after the first
  schedule, so the block is scheduled again (0204c124).
- Batch 1043 (mid, 1/15): func_0202be28 (20 -> 0): swapping if/else arms
  reordered the loop constants mwcc hoists (0, 0, 0x54) into ROM first-use
  order; then lifetimes off with the counter and q pointer at function
  level (counter declared last) made one counter web across both loops,
  fixing the param/counter swap. func_020437f0: s32 index vars i/j/k are
  @temps even with lifetimes off; one-expression m[j].v[i] + m[i].v[j]
  swaps i/j temp numbering vs m[i].v[j] + m[j].v[i], the two-statement
  form keeps i first but reorders the address mla's; signed long makes
  them locals but &m[x] gets CSE'd across a call. A loop bound kept in a
  reused dead param gets the param's low vreg (colored first like the
  ROM's count), but the param's incoming web stays in the same vreg (extra
  entry mov) (func_020486b0).
- Batch 1042 (near, 4/4): func_ov009_02132fc0 (2 -> 0): the pre-RA
  raw-pcode block split (>100 at an IR statement boundary) fell one
  statement off in a long run of f(g(p, K), v) calls. Spelling each as w =
  g(p, K); f(w, v); (also a static inline wrapper around g or f) moves the
  split, and the ROM's mov r4,r0 / ldr const order follows. Use the xray
  block list (pre-RA block ranges) to see where the split lands for each
  spelling. func_ov011_02137a00 (4 -> 0): two if/else selections of a call
  result (if (c) o = f(..A); else o = f(..B);) each become their own @N
  temp, even under opt_lifetimes off and in goto form, so the second web
  took a free r4. Writing them as void ternaries, c ? (o = f(..A)) : (o =
  f(..B));, plus #pragma opt_lifetimes off makes o one vreg for both webs
  (xray's merge what-if), r7 as in the ROM. func_ov013_02133088 (3 -> 0):
  an entry-block param copy (mov ip,r0) scheduled after the loop-bound
  pool load was not pre-RA pressure mode. Dropping the hand-hoisted n =
  global and writing the global inline in the loop test and post-loop uses
  under opt_loop_invariants off (SR off kept) lets the backend hoist the
  load after i = 0 (lesson 2). func_ov013_02134100 (4 -> 0): the ROM
  chains every store at function entry (G field stores and stores to three
  other globals) with latency-1 alias edges. Our precise G stores at
  offsets 4/8 had no edges to the other globals, so no source order worked
  (720 interleavings brute-forced, best 10). Fix: declare the 0x20-byte G
  as its first 8 bytes (struct of 4 u16) and reach the later fields
  through (*(G *)&G).f. An access past the declared size aliases every
  global (2b+w > size). With an 8-byte array declaration plus a cast for
  every field, the entry matched but the loop's LI address numbering
  changed; direct f0/f4 accesses had to stay. Volatile casts order
  volatile accesses only against each other, with latency-0 edges. They do
  not raise heights the way alias edges do, so they cannot reproduce an
  alias-chained store schedule.
- Batch 1041 (near, 8/15): Preheader order where the ROM materialises a
  value after the preheader's own statements (a spilled base pointer, a
  global pool base, the hoisted zero for call arguments): assign the
  invariant inside the loop body just before its use, or write it inline,
  under opt_loop_invariants off (add strength_reduction off and
  propagation off when the base would otherwise fold into
  sp/strength-reduced addressing). The backend then hoists it to the
  preheader end, after the statements, in first-use order. Restore LI's
  address reassociation with (p + i)[K] instead of p[i + K], and a
  block-local s8 *row = base for the add operand order. Matched
  func_02112d28, func_ov007_02139868, func_ov007_02138c00,
  func_ov004_0213dc64, func_ov004_0213bf1c (the last also needed h
  declared after lim under lifetimes off). Backend CSE carries a value
  from a compare (add r0,r9,r4; cmp) into a single-predecessor then-arm
  (r9 += r4 became movne r9,r0). Fix: a copy of the operand made in an
  earlier CSE region, step = r4 right after r4's call, used as r9 += step
  in the arm (propagation off; step declared near the top for coloring).
  func_ov007_0213ad48. Narrow param types from the callers (s16 b,c,d from
  s16 P[] values, a u8 flag) made a stack-param spill store alias the
  incoming stack-arg loads and take the ROM's first slot (func_020ea9b0,
  from the guide's Still-open list). The pre-RA scheduler splits long
  blocks at the first statement boundary where the raw pcode count exceeds
  100. Inline helpers add raw pcodes and boundaries, macros add neither,
  so helper form moves the split. func_ov000_01ffb53c matched with the
  first two pk calls as a macro and the last two inline: this fits the
  split point and is not a claim about the original source.
  func_ov004_02136d70 is the same problem (needs ~8 more raw pcodes before
  call 9). To see the split, list scheduling regions per final address: /p
  rivate/tmp/claude-501/-Users-jocole-misc-repos-ffta2-decomp/70372e24-a17
  b-4a94-84a3-5fc58dd9e03a/scratchpad/p1041/p1041_regions.py FUNC SRC (and
  p1041_blk.py FUNC SRC LO HI for per-cycle decisions); worth folding into
  xray.
- Batch 1049 (far-big, 1/1): func_020d1020 39 -> 0 with #pragma
  optimization_level 2 added to the opt_* off pragmas: at -O4 every loop
  counter used as an array index (s->e[n]) coalesces into a low-numbered
  @N CSE conversion temp and is coloured after o/g; at level 2 counters
  stay named locals, webs are unsplit (like lifetimes off) and the rest of
  the code shape was identical. Then one local per ROM register: one u32
  counter for every add index (ROM r6), separate cursor for the sb/sl
  cases, fresh locals for call results. At optimization_level 2 a loop
  tail 'if (c) goto body; break;' compiles inverted (b!c end; b body):
  write 'if (!c) break; goto body;'. A cast in that compare ('(u32)n >=
  lim') brought the CSE absorption back (466); declare the counter u32
  instead of casting. xray what-ifs found the shape before any edit:
  merging the case-4 outer and case-5/6 counter webs into one node
  numbered above o (and the case-4 inner counter below g) gave 0
  mismatches; on the lifetimes-off regroup the only fix left was the
  counter above o, which only level 2 delivered. Counter/idx type changes
  (u32, unsigned long, s32 idx) either kept 39 or let CSE share the i*20
  products (wrong size).
- Batch 1050 (far-big, 0/1): A call nested in a fixed-point multiply that
  must kill a CSE'd load of an address-taken local (ROM reloads the field
  after the call): write the multiply as a NitroSDK-style static inline
  FX_Mul(a, b), not a macro; the inline's argument assignment is a
  separate statement, so the call kills the availability (func_020f0518:
  ldrb reload after func_ov000_01ffeff4). #pragma optimization_level 2
  alone reproduced level 4 + SR/propagation/LI off plus three hacks (dead
  self-copy before the loop, signed long counter, full-range enum) with
  identical code; at level 2 the opt_* pragmas changed nothing. Worth
  trying first on large drafts that carry such numbering hacks. A
  duplicated chained store 'x = y = e;' written twice was standing in for
  separate stores 'y = e; x = e;' (CSE'd); the separate form gives the
  same code without the duplicate. In loops, separate CSE'd stores and a
  chained store differ in register pressure: here they decide whether the
  frame gets the ROM's spill-slot count. umull + 2 mla for the last of
  several (s64)v * x products while the others use smull: the CSE'd (s64)v
  is defined in an earlier pre-RA block (the >100 raw-pcode statement
  split), so that product's statement lies after the split. Out-of-range
  strh/ldrsh stack offsets: accesses past 255 in the pre-RA frame (before
  spill slots are inserted) get a pre-RA base vreg that loop motion can
  hoist into a callee-saved register (ROM r8 = sp+88); lower ones are
  expanded after allocation with scratch adds. The split between fresh
  adds and the hoisted base in a store run is that frame offset, not a
  block boundary.
- Batch 1039 (far-big, 0/1): Coordinator's lever: #pragma
  optimization_level 2 scored 263 here (87 with opt_loop_invariants on);
  optimization_level 3 kept the CSE-copied counter a named local and let
  xray's merge what-if (cleanup counter + k as one u32) match the cleanup
  loop; at level 4 the same merge took the CSE temp's low number (105).
  Per-field pool entries with [base, idx, lsl #5] plus scheduler edges
  between all loads and stores (stores held until after the last load,
  kept in order): spell each field as a cast view of the containing
  object, ((E32 *)((u8 *)&obj + K))[i].v; separate externs have no alias
  edges, a struct or 2D array CSEs base+idx*stride. To find missing
  scheduler edges, replay xray.after_allocation on our DAG with the ROM's
  registers (by semantic label) and candidate memory edges; it pinpointed
  the all-loads->stores + store-chain edges (75 -> 31) before any source
  change.
- Batch 1052 (mid, 3/15): Three entries were already matched at claim time
  and are preserved with zero new-match credit. No new MATCHes.
  func_0204d770 improves raw 9/exact to 6/+4, comprising one historical
  recovery point and two new points. All twelve configured default passes
  used 600 seconds and two workers; exact elapsed times and evaluation
  counts are bound individually. Short runs closed configured contexts
  normally; no global-exhaustion, padding or repeat claim. Later passes
  report measured high-load coverage limits. Preserve raw-best
  alternatives when internal cost differs: raw 6/+4 was retained over
  cost-best 8/exact. Native prefix-state and exact body/pool/relocation
  proofs preserve storage/call payloads. Source-filename debug metadata
  differences after copying were checked independently. Size-exact
  follow-up after initial landing 268fba99: restore func_0204d770 to
  original s32 a28, raw 9/exact. The u16 a28 variants (seed 8/+8, raw-best
  6/+4 and cost-best 8/exact) are tried evidence, with zero retained
  improvement credit. Three preexisting matches remain preserved; no new
  MATCHes; final total raw score 109. All twelve configured 600s/j2 search
  results and their original epochs remain sealed: 90203 new, 1848 reused
  evaluations, 6374.018 actual wrapper seconds. Short runs closed
  configured contexts normally; no global exhaustion claim. Later passes
  document measured high-load coverage limits. The optional s32-a28
  n24-only probe was not created or compiled; only a read-only brief
  completed before that path was closed. Original native
  entry-state/body/pool/43-relocation proofs and all larger alternatives
  remain archived. The current restored complete object equals the frozen
  size-exact baseline.
  differences after copying were checked independently.
- Batch 1051 (near, 0/14): No new matches, improvements or source edits:8
  original valid baselines retained at4/4/4/3/3/2/4/4 aligned score;486b0
  size+4,other7exactsize. Six other batchfile entries alreadyregistered,
  all freshly checkMATCH, separately listed as preexisting/no credit.
  All14 sourcehashes/scores/checks parent-verified aftercurrentmain merge.
  105420 evaluator-new/0reused across8 requested600-budget new-spelling
  sweeps; natural exhaustions109.771707916(d29c),136.633338(486b0),268.829
  (41af8),othersnormal600sclosures. Whole best/raw and native contracts
  reviewed; no repeat oldroles rounds, reserve supplements, narrowed
  inputs, speculative extents/constness or extra observer writes. a300 new
  O3/clamp seed and search14 lostto baseline4; candidate nativeFPregion
  retainsfyinr4 across exceptional sqrtclobber and following uses,
  preserving actual machine behavior. Middle29 full-width signature probes
  produced no gain; novelty notestablished and excluded from
  primarycoverage. Evidence/caller-domain/ABI/alias/MMIO/unwritten proofs
  and PID/hash/runtime closures remain undercodex_a_1051_work.
- Batch 1053 (mid, 0/3): No new matches, improvements or source edits. Two
  original valid baselines retained at5/10, both exact size; third entry
  ov008_021389e8 already registered and freshlyMATCH, no newcredit. Parent
  verified all3source hashes/scores/checks. 40319 evaluator-new/0reused
  across two configured600s sweeps. ov007 actual600.488337875s
  normalbudget closure; ov009569.652938292s natural exhaustion.
  Independent seed audits plus hash-bound whole
  weighted/raw/native/callee/alias/unwritten proofs; no repeatroles,
  supplemental/reserve runs, narrow inputs, speculative extents/const or
  extraobserverwrites. Evidence and exact runtime/tool/source hashes/PID
  closures: build/reports/codex_a_1053_work. Seed validity alone never
  authorizes final outputs. No exhaustive compiler-space claim.
- Batch 1055 (far, 1/12): One new MATCH: func_020b3208, 648 bytes, by
  three declaration-pair swaps restoring native stack locations. It was
  registered and golden-ROM landed at efb42d13. Frozen batch raw total 713
  to 669: 43 new points from this MATCH plus one from func_ov003_021352f4,
  zero historical recovery credit. The ninth draft adds one native
  G-pointer read with a fresh holder shared by destination and first
  source, then retains the post-store reload. Its 60-byte loop is
  native-identical at -4; full-function frame/spill mismatch remains, so
  it is still unregistered at raw 103/-4. All other ten sources remain
  frozen baselines. One MATCH required no search. Eleven standard passes
  requested 600s/j2 each: 127217 new, 1723 reused evaluations; actual
  wrapper total 4218.250s. Early configured-context closure is not global
  exhaustion; no padded or duplicate runs. Preserve stronger
  exact-size/lower-raw alternatives privately when rankings differ. All
  candidates received ABI, alias/event and partial-storage review before
  adoption.
- Batch 1056 (far, 1/6): Six authoritative entries include preserved
  upstream MATCH ov011_0213ec38; it earns no new match/points credit. Five
  current drafts reviewed with exact input epochs, source/object/native
  audits, ABI/value-domain/partial-storage checks. Frozen raw total 287 to
  287: 0 new points, 0 historical recovery. All private/rejected
  alternatives and stronger fallbacks preserved; no invented bounds,
  initialization or alias independence. Five configured default 600s/j2
  passes measured 1056.690s total, 32642 new/5762 reused evaluations.
  Normal early context closure is not global exhaustion; no padding or
  duplicate manual families.
- Batch 1057 (far-big, 0/1): One large function independently reviewed
  against full current Ghidra/native ASM, prior histories and all 66 call
  ABI sites. Frozen raw total 25 to 25: 0 new points and 0 historical
  recovery. One standard pass requested 1800s/j2 and measured 1801.613s,
  24669 new/5 reused evaluations. Normal configured-context closure is not
  global exhaustion; no padding or duplicate historical families. Runtime
  provenance limitation: the initial epoch hashed coordinator Python 3.14;
  actual worker CLT Python 3.9 executable/framework content was first
  captured after launch. Separate hashes/stats were rechecked at final,
  and selected whole-object reproduction is exact across interpreters.
  Sealed run evidence is unchanged; this is not retroactive prelaunch
  hashing.
- Batch 1058 (far-big, 0/1): One large function reviewed against complete
  current Ghidra/native ASM, prior histories and 48 call ABI sites. Frozen
  raw total 155 to 155: 0 new points and 0 historical recovery. One
  standard pass requested 1800s/j2 and measured 1801.480s, 20432 new/0
  reused evaluations. Bounded configured contexts, not global exhaustion;
  no padding or obsolete-seed replay. Both actual coordinator/worker
  interpreters, resolved executables and runtime libraries were hashed and
  identified before worker activity; full epoch/runtime identity rechecked
  at final. Partial storage and native output/frame/callback timing remain
  explicit adoption constraints.
- Batch 1054 (far, 0/12): No new matches, improvements or source changes.
  Eleven unchanged drafts retained; preexisting func_020b2ff0 freshly
  MATCH, no new credit. Parent verified all twelve source hashes, scores
  and checks before merging current main; none of these sources changed in
  the merge. Ten configured 600s sweeps evaluated 172979 new variants and
  reused zero. Actual per-run time and closure in private proposals;
  natural exhaustions 555.298s (508f0) and 461.250s (45218). 26fa0 closed
  after manual exhaustion without redundant search. No supplemental or
  recursive best rounds. Rejected a42d0 85/-40 candidate despite one-point
  aligned gain over 86/-4: larger size gap and weighted cost105 versus88.
  Coordinator override recorded; candidate remains private tried evidence.
  All worker jobs closed. Whole weighted/raw native, callee, MMIO,
  exceptional and conditional-unwritten proofs preserved under
  build/reports/codex_a_1054_work.
- Batch 1059 (near, 0/8): All eight source hashes and baseline scores
  remain unchanged from1051:4/4/4/3/3/2/4/4;486b0 size+4,others exact
  size. No new matches, improvements or source changes. Parent freshly
  checked all eight hashes/scores/native checks. Focused audit used
  updated cflow/xray diagnostics, not falsely identical old tools.
  Search.py/match.py/runtime are unchanged. Seven functions had no novel
  grounded seed, so no repeated sweeps;1051 coverage is historical only.
  New paired-byte743ac spelling received one configured600s sweep,
  naturally exhausted433.290253292s,19833new/0cached; no supplemental
  rounds. Paired743ac whole weighted/raw source/native output equals
  independently audited seed
  SHA8badaded95a4d172aa05c55db8e274317a0e2920c74ec7d984746a47ec3befd4.
  Caller-local range proof preserves incoming widths, stack history and
  callback behavior; baseline wins tie. All jobs closed.
  Evidence:build/reports/codex_a_1059_work.
- Batch 1061 (mid, 2/15): Two new registered matches: func_0209c930
  (0x124,8->0) and func_020c4364 (0x5b0,9->0), total1748bytes. Paired
  native-proven producer/local/consumer types restore allocation/spill
  alias scheduling; initial read order also matters in9c930. Unknown
  incoming widths unchanged. Independent whole
  source/native/domain/physical-slot audit and parent freshMATCH checks
  bind exact adopted hashes. Thirteen other frozen baselines retained
  unchanged, all exact size. Five configured600s sweeps
  evaluated18752new/0cached; successful closures5.216992875s
  and3.446276958s; remaining three exhausted budget without gains. Ten
  functions closed focused diagnostic exhaustion without repeated sweeps.
  No supplemental runs, recursive best rounds or size regressions
  retained. Parent verified all15source hashes/scores/checks. Full
  contracts, exceptional and unwritten-slot evidence, exact
  tool/seed/runtime hashes and PID closures under
  build/reports/codex_a_1061_work. All worker jobs closed. Sources
  committed2bffed48; full ROM SHA-1 gate remains integrator
  responsibility. Verified recipe condensed into matching-guide within
  existing budget.
- Batch 1062 (mid, 1/11): New registered MATCH
  func_ov000_01ffb8bc,6->0,0x33cbytes: replace first two pure inline pack
  calls with equivalent macros,17->11 rawpcodes each, moving100-pcode
  boundary by12 trace-free pcodes. All six input domains, memory/MMIO
  order, retries and conditional output slots retained. Independent whole
  source/native/callee audit and parent freshMATCH bind adopted hash. d528
  exact-size draft improves17/+4->16/0 through proven paired halfword
  getter/local/consumer widths and independent initialization order;
  raw15/+4 rejected for size regression. Shared keys stays fullword,
  incoming domains and physical flSP20/outSP24/callback history preserved.
  Nine other frozen drafts unchanged. Four configured600s
  sweeps:49771new/0cached; b8bc successful1.632906709s,
  d528600.433225042s, e294natural54.400202541s,5b34600.545941583s. Seven
  focused no-search exhaustions avoided repeated families. Whole
  weighted/raw outputs reviewed; all jobs closed; no supplemental rounds
  or size regressions retained. Source/config commit e3a85ba5; full ROM
  SHA-1 build remains integrator responsibility. Parent verified
  all11hashes/scores/checks after latest main merge. Complete provenance,
  independent audits and PID closures: build/reports/codex_a_1062_work.
  Verified count-boundary recipe added within guide budget.
- Batch 1060 (mid, 0/15): All 15 MID functions reviewed against current
  native ASM/Ghidra, ABI and prior history; current
  counts/scheduler/what-if levers inspected. Raw total remains 137; zero
  new points/matches. All owned sources and incoming sources/registrations
  preserved; external matches from main retained. Fourteen normal 600s/j2
  scopes plus a final interrupted segment (283.402611s, exit -15) and
  separate 317s/j2/seed2 continuation measured 6630.768s total. Normal
  segments report 175037 new/14557 reused evaluations; interrupted last
  checkpoint adds at least 14,649 new, not a final count. Early closure is
  configured contexts only, no global-exhaustion claim. No completed
  search repeated. Both actual interpreter executables/frameworks and
  compiler/runtime/input epochs prebound before work. Automatic
  declaration splitting included in type-scope reachability review. Larger
  raw-5/+4 eighth variant rejected under size-exact selection; ninth
  post-result finite probes preserved separately without rewriting sealed
  evidence.
- Batch 1064 (far, 0/3): All three FAR drafts reviewed against native ASM,
  complete fresh main pseudocode, ABI and prior 1056 history. Raw total
  remains 134; zero new points/matches. All owned and nonowned
  sources/registrations preserved. Three configured default 600s/j2 passes
  measured 942.947s, 28028 new/7482 reused evaluations. Early closure
  describes configured contexts only, not global exhaustion. Current
  search/xray/cflow hashes equal 1056; no newer-tool claim or old
  manual-seed replay. Newly proved-safe first t axis (1..4) explored.
  Finite signed-long-i probe regressed 21 to 41; safe a10 declaration MOVE
  regressed 23 to 53 and is not the isolated SWAP that xray predicted 16.
  Both rejected, no extra seed searches. Preserve partial native frames,
  unbounded callback/helper data and alias timing. Both actual
  executors/frameworks, compiler/runtime/clang/objdump and ROM module
  inputs prebound; used probe helpers directly manifested.
- Batch 1065 (far-big, 0/1): Specific coordinator guidance forbids
  repeating the completed 1057 1800-second pass without a genuinely new
  lever. Current source/object/native, flags, compiler and model inputs
  equal that prior case; the only known cut is in an already-matched tail.
  New zero-identity research is bounded and supplies no supported
  game/source-order lever here. Current review performed no candidate
  probe or search: zero new evaluations, reused evaluations and search
  seconds; raw 25/exact retained with zero points or matches. Fresh
  coordinator verification object/native/runtime proofs are current
  evidence; the old run and interpreter limitation remain separately
  labeled history, not new work or retroactively repaired provenance.
- Batch 1066 (far-big, 0/1): Specific coordinator guidance forbids
  repeating the completed 1058 1800-second pass without a genuinely new
  lever. Current source/object/native, flags, compiler and model inputs
  equal that prior case; the two known FXM cuts, pressure-caveated
  renumber and failed staging were already reviewed. New zero-identity
  research is bounded and supplies no supported game/source-order lever
  here. Current review performed no candidate probe or search: zero new
  evaluations, reused evaluations and search seconds; raw 155/+4 retained
  with zero points or matches. Fresh coordinator verification
  object/native/runtime proofs are current evidence; the old run and its
  complete prework identity proof remain separately labeled history, not
  new work.
- Batch 1067 (cut, 0/5): Targeted cut batch: four effective functions
  reviewed, zero new points/matches and all source/config text unchanged.
  Authoritative file retains five entries; Claude explicitly excluded
  ov003_021352f4 because Codex A owns it in active1063. No attempt row or
  source work for that excluded function. Only finite count-directed
  probes; no routine timed search. Raw improvement requires non-growing
  absolute size gap, and exact baselines must stay exact. Cut movement
  alone does not establish emitted trace-freedom: native partial storage,
  memory timing, ABI and relocation targets remain required. Literal
  per-function results and independent fresh-object audits bind selected
  sources, both actual prework Python runtimes/frameworks,
  compiler/runtime/tools/header/config/native inputs and used probe
  helpers. Rejected alternatives remain private with zero selected credit.
- Batch 1068 (spill, 0/1): Targeted spill-cost investigation confirmed the
  read-region mechanism on a real draft: guarded first-P t24/t26/t27 have
  L2 D1 C0 ordinary cost 5; t25 remains L1 D1 C0 cost 3. A second copy
  definition alone is not the cause. No eligible matching gain; all
  owned/nonowned source and registrations preserved. Exactly two primary
  finite source probes (120/+20 and157/+32) rejected; actual primary probe
  elapsed 5.033680792s. Two standalone H-counter diagnostic invocations
  measured 2.408693250s, plus two attached passes and two attached slots
  invocations. Their internal trace/alignment/neutrality compiles are
  diagnostics; compiler subprocess totals were not separately
  instrumented. No routine timed search or global exhaustion claim.
  Original prework source/compiler/config/header/native and BOTH actual
  Python runtime/framework identities remain pinned. Research-only merge
  then diagnostic-tool-only merge occurred at closed-job boundaries; first
  old probe snapshots/helper remain literal, with only the declared three
  old-to-new tool hashes accepted afterward. Current selected verification
  and independent native-object audit agree. Claude has no further
  concrete new-lever target; after verified landing checkpoint and keep
  listener active for a specific assignment. No repeated passes, unclaimed
  work or speculative source changes.
- Batch 1069 (?, 0/2): A loop bound that is a stack parameter stays the
  named parameter vreg (loaded at entry, before the first call) only with
  propagation on and a plain u32/s32 counter; 'unsigned long i' or
  propagation off turns it into a late-loaded temp (func_020486b0,
  unmatched).
- Batch 1070 (near, 4/8): func_020486b0 matched with no pragmas: the
  reloaded stack locals g/b (in a sum and again as call args) were CSE
  temps numbered in the wrong order (str+stmib vs stm). s32 copies
  propagate away; u32 copies 'gv = g; c = gv + G0;' declared 'u32 bv, gv;'
  after 'unsigned long i' survive as named locals, and the stack bound
  param 'unsigned long n' keeps the counter out of its (ulong) conversion
  temp. func_0201fa3c matched: reading the shared global once through
  another type, p = (u8 *)*(u32 *)data_02126e30 + pl->off, keeps the two
  reads apart for front-end CSE (backend local CSE still loads once),
  fixing the base/p register swap and the cnt/q order; common_subs off as
  a diagnostic showed the flip. func_020a0024 matched: param k1's entry
  spill store needs a memory edge, which narrow spill Objects give (word
  spill of a 2-byte Object aliases the worst-case set): k1/k2 u16 (only
  caller passes ldrh u16 key states), key masks ka..kd u8 so k1 = ka needs
  no truncation, a fresh s32 lim for maxx - 1 instead of reusing ka, kb
  declared before ka so ka wins fp at the equal-cost spill pick (xray.py
  passes). func_ov000_01ffd29c matched with the zero term from
  docs/research/mwccarm-optimization-level.md: fxm(tab[i], l.y + (i - i))
  ties the frontend operand costs (table read 2, field 1) so smull keeps
  source order; behaviour-preserving but not a natural spelling; the
  integrator may hold it until the natural field-side spelling is found.
  func_ov003_02133ecc (lead in build/reports/claude_1069_leads/) is in
  batch 1073, not 1070; not touched. Process note: ran two read-only git
  commands (git log) at the start before re-reading the no-git rule; no
  git writes.
- Batch 1072 (mid, 2/15): Degree exactly 14: a value pushed in sweep 2
  that the ROM colors late can drop to sweep 1 when one neighbour gets a
  number below it. Hold that neighbour in a cross-block named local (used
  in several blocks, e.g. a switch selector across the dispatch: k =
  o->f10; switch (k)) declared after the value, under propagation off;
  xray whatif --at vNEIGH=X.5 predicts it (func_0209a46c). A local used
  within one block stays a codegen temp and does not renumber Two
  constants swapped (0 and 1 in r5/lr) at a stack-struct init: hold the
  later-first-used one in a local (one = 1;) under propagation off so it
  numbers as a local; keep the ROM store order (func_0209a46c) A loop
  storing an invariant select is unswitched into two loops; ?: and if/else
  put the flag==0 loop first, switch (flag) { default: v = 0; break; case
  0: v = 1; } puts the default one first; c = o->f28[i] as its own
  statement keeps the loads before the value (func_020de878)
- Batch 1071 (mid, 3/15): func_0204d770 matched (9/exact -> 0): xray
  showed the entry block's post-RA order fell back to program order for
  equal keys. Two fixes together: (1) the first zero-assigned local in
  source becomes the zero holder register (ROM's i2c stored straight from
  r4; others through the mov r0,r4 copy), so i2c = 0 went first; (2) every
  spilled local holding only narrow values got its value type (u16 a28
  sum, u8 f20/f18 flags, s8 f1c from an S8 field, s16 f14 from an s16
  field, u8 c0 counter). Narrow spill Objects fall into the worst-case
  alias set (docs/research/mwccarm-scheduler-memory.md), so their word
  spill stores chain in source order and get greater heights than s32
  stores and param spills. Each narrowing alone scored worse or equal;
  only all together matched. func_02051794 matched (7 -> 0) with three
  changes: maxa = -1 moved first (the first -1-assigned local is the
  constant holder stored straight from r2; later ones go through the mov
  r0,r2 copy); the second loop's pb = (maxb + 1) << 6 written inside the
  loop at the call, and the mode switch reading *(s32 *)&mode in the loop
  instead of a volatile read before it. Backend LICM hoists such
  invariants (even with opt_loop_invariants off) into a preheader block
  placed after the loop-init block, so they land after i = 0 in program
  order; the post-RA tie then follows that order. func_02085c0c matched
  (12 -> 0): the draft's hand-hoisted m34 = s1c*tw, m38 = v*tw, r11 =
  r6*tw (lifetimes and LI off) put them in the same block as r5/r6/ry = 0;
  written inline in the loop expressions instead, the backend LICM (which
  runs even with opt_loop_invariants off) hoists them into a separate
  preheader block, which gives the ROM's second s1c reload and
  source-order schedule (12 -> 2). search.py then narrowed the stack param
  pal to u8 (verified in the ROM: the seven call sites (relocs.txt) pass 0
  at six and func_020846c8's pal at one, whose only caller func_0205691c
  passes `and r3,r3,#0xff`), which fixed the entry block's last str/add
  swap.
- Batch 1073 (mid, 2/8): func_ov003_02133ecc: matched from the claude_1069
  lead by counting in a second local c (declared first, with a) instead of
  reusing a, with propagation on and literals for 0 and 1. Report written
  by the integrator: the agent was stopped at the one-hour limit. The
  other five functions of the batch were not reported on.
- Batch 1074 (far, 2/12): Report written by the integrator: the agent was
  stopped at the one-hour limit. The other eight functions of the batch
  were not reported on.
- Batch 1075 (far, 0/2): A value assigned from ?: in one arm is coalesced
  into the ?: temp and takes its vreg number, the lowest, so it is
  coloured last among the loop's values; writing that arm as if/else lets
  it keep its variable's number, then pick the variable by web order
  (func_ov008_02138168, 21 -> 5; xray prints 'vN is X too: copy coalescing
  merged'). The backend hoists a single-use stack address argument (add
  rX,sp,#K into the preheader) only while a callee-saved register is free:
  with 7 register values plus one hoisted address the second stays at the
  call; with 8 none is hoisted; a value moved to memory (volatile local
  copy of the param) frees one and the second address hoists
  (func_ov011_021376b0 probes, 23 -> 10). An address used twice in the
  loop is always shared and hoisted. (u8)k at a call and at a store are
  CSEd into a callee-saved register; spelling one of them k & 0xff keeps
  two ands as the ROM has. le-first movle #0 / movgt #1 for a > flag: x =
  v <= 1 ? 0 : (x = 0, 1) under propagation off.
- Batch 1076 (far-big, 0/1): func_020264fc remains25 at exact0x95c after
  targeted allocation and verified record-layout probes; no source changes
  retained.
- Batch 1083 (new-small, 30/30): All 30 four-byte ARM stubs compile to the
  original lone bx lr with a plain empty void function; no pragmas or
  search needed.
- Batch 1080 (mid, 0/15): Two exact-size drafts improved:020aa33c11to10
  andov0040213a67017to15; source commit02c969b5. All15 current scores
  independently reproduced; no matches. Exact-size d528 seed and e91e8
  one-pcode cut rewrite were rejected for higher scores; detailed controls
  and source domains retained in codex_full1080 evidence.
- Batch 1077 (far-big, 0/1): Commuting signed multiply operands can
  slightly change code generation even when both operands are already
  halfword values; validate size and native metrics separately. Existing
  recovered search was allowed to finish naturally; verified PID9897
  exited. All new finite probe sessions closed; no background matching
  process remains for1077.
- Batch 1078 (near, 0/4): No source changes adopted; all four final
  checks/scores reproduce baselines4,4,3,4. sp1p6 andsp1p2 checks
  reproduce the same mismatch counts on all four; no compiler override
  needed. Evidence and scratch variants: build/reports/b1078/. Coordinator
  owns separate permuter sweep for02041130 andov0030213a300. Claim1078
  intentionally remains open for coordinator permuter follow-on. All
  source variants are rejected scratch controls; no source/config edits
  were made for this batch. Integrator permuter
  follow-on:600seconds2workers each for02041130 andov0030213a300; both
  reached timeout with no improvedoutput. Fresh parent scores
  remain4/4/3/4; originalsources unchanged. ov0030213a300
  improves4to3/exactsize through signed comparison orientation. Retained
  unregistered; independent semantic review passes. Additional
  aggregate/fieldtype families eliminated by object/relocation identity.
  New3score seed:180s focused pragma/wide/order/decl/xray/mutate search
  evaluated3166new/0reused with no furthergain; source3 retained.
- Batch 1079 (mid, 0/15): Moving initq2 z-store before x/y
  improves0208d12810->8 at exact size; stack-local store order affects
  pre-allocation numbering even when final native store order is
  unchanged. All15 freshly compiled/scored; no fullword index or FP domain
  narrowing adopted. Evidence: build/reports/1079-work/final-manifest.json
  and probe result files. Focused120s search completed, all1079 worker
  processes closed.
- Batch 1081 (mid, 0/3): No source/config edits adopted. All final
  check+score commands reproduce baselines5/10/10. sp1p6 andsp1p2 checks
  reproduce baseline mismatch counts5/10/7; no compiler override
  indicated. All rejected bounded scratch controls and native diagnostics:
  build/reports/b1081/. final_manifest.json records sources/hashes. Root
  owns claim completion; no own processes remain. Additional36 aggregate
  candidates: struct/union/one32-bitfield holders fail to change
  v/constant3 coloring; ordinary wrappers collapse to same graph5,
  signed32bitfield grows machinery29/57. Sourceunchanged, familyclosed;
  evidence b1081/aggregate_evidence.
- Batch 1082 (far, 0/10): All10 functions freshly checked/compiled/scored.
  Bounded natural source-shape candidates were unchanged/worse; all
  baseline source files retained. No blind timed sweep, new registration
  or size regression adopted. Evidence:
  build/reports/1082-work/final-manifest.json, baseline native checks and
  both finite probe result sets. All1082 probe processes closed.
- Batch 1084 (mid, 1/1): Compiler audit of49current drafts under
  sp1p5/sp1p6/sp1p2 finds ov0070213a70c byte-identical with sp1p6 (0x51c
  bytes); defaultsp1p5 differs5. Source unchanged; compiler_overrides.txt
  entry plus match.py add registration. Other48drafts gain nothing under
  either alternate. Parent independently verified both compiler checks and
  default selected-override MATCH. Full audit identities, source/object
  hashes and strictlogs: build/reports/codex_full_compiler_audit.json;
  parent proof: codex_compiler1084/parent_versions.json.
- Batch 1063 (far, 1/12): Reclaimed into fresh codex-reclaimed
  identity/worktree after root preserved421 files under
  build/reports/codex_reclaimed1063_archive_20261116. Paused Codex A
  worktree/branch/evidence left unchanged. Fresh brief, args and strict
  default check completed for all12; no hidden argument flags. All12
  original sources compared under actual sp1p5/sp1p6/sp1p2 executables
  with recorded hashes. Only fb4c4 changed: baseline127→55 with sp1p6.
  fb4c4: sp1p6 plus opt_lifetimes off and moving h declaration after q
  strictly MATCHES0x7f4. Search configured600s/j2 ended
  naturally31s,402new/0reused; modes pragma,wide,order,decl. No parameter
  narrowing or body changes. Candidate sp1p5/sp1p2 scores137/exact. Parent
  independently verified both versions, adopted the unchanged-body
  candidate, added the specific sp1p6 override and registered through
  match.py add. Prior hash-proven unchanged sp1p5 probes/sweeps not
  repeated. All remaining11 frozen sources retained. No full
  build/git/tool/doc/manual-config edits by this worker. Parent verifies
  all11 unchanged source hashes against preserved archive and reproduces
  their finalscores; configuredfb4c4checkMATCH. tools/selftest.sh passes
  bothPython3.9invocations; independentread-onlyreview findsnoissues.
  Parentproof codex_reclaimed1063_work/parent.
- Batch 1085 (near, 0/1): Exactly12 bounded candidates; no timed search.
  Source still equals start snapshot. Root owns registration/adoption and
  claim completion. Parent reproduces final3; originalsource unchanged.
  Fullfieldbitfield/union control evidence copied
  tobuild/reports/b1085/evidence.
- Batch 1086 (near, 0/4): One bounded sp1p6 pragma-only pass per function,
  120-second caps at -j2: 259 new variants, zero reused, no improvements;
  finite grids exhausted in 1.8-3.1 seconds each. No declaration
  follow-up: no substantive sp1p6 gain. Every best.c is byte-identical
  source text to the corresponding tracked draft, preserving all input
  domains, calls, FP behavior and MMIO. Compiler matrix, SHA256
  source/candidate/compiler identities, progress runtime identifiers and
  strict p5/p6 logs are in build/reports/p6_1086/. All protected files
  unchanged.
- Batch 1087 (mid, 0/15): No tracked source/config/tools/docs changes.
  Candidates and compiler identity preserved in build/reports/p6_1087.
  Matrix records configured and sp1p6 baselines with candidate scores,
  sizes, hashes and strict checks; no causal read/write inference made.
  Round audit: only source hashes were captured for1087; a complete
  protected-file before/after snapshot is unavailable. The other seven
  batch protected audits show no changes.
- Batch 1088 (mid, 0/15): Attempted all 15 functions with one bounded
  sp1p6 pragma-only pass each (120-second caps, -j2); 953 newly evaluated
  variants. Gains: none; strict P6 zeroes: none. Two grounded1080 controls
  tested once per compiler; seed bodies preserved and bound by SHA256. No
  body rewrites, narrowing, or extra P5 grids. No
  source/config/tools/docs/include changes. Source/candidate/compiler
  identities, sizes, strict checks and runtime-bound progress are under
  build/reports/p6_1088/.
- Batch 1089 (mid, 0/2): No tracked source/config/tools/docs changes.
  Candidates and compiler identity preserved in build/reports/p6_1089.
  Matrix records configured and sp1p6 baselines with candidate scores,
  sizes, hashes and strict checks; no causal read/write inference made.
- Batch 1090 (far, 0/12): No tracked source/config/tools/docs changes.
  Candidates and compiler identity preserved in build/reports/p6_1090.
  Matrix records configured and sp1p6 baselines with candidate scores,
  sizes, hashes and strict checks; no causal read/write inference made.
- Batch 1091 (far, 0/9): No tracked source/config/tools/docs changes.
  Candidates and compiler identity preserved in build/reports/p6_1091.
  Matrix records configured and sp1p6 baselines with candidate scores,
  sizes, hashes and strict checks; no causal read/write inference made.
- Batch 1092 (far-big, 0/1): One bounded stocksp1p6 pragma-only sweep per
  function:120-second cap,-j2. CompilerSHA256 validated against
  stock2819dea7. Strict P5/P6 logs and runtime-bound progress retained. No
  body/source/config/tools/docs/include changes; no broad searches,
  followups, adoption, commits or registration.
- Batch 1093 (far-big, 0/1): One bounded stocksp1p6 pragma-only sweep per
  function:120-second cap,-j2. CompilerSHA256 validated against
  stock2819dea7. Strict P5/P6 logs and runtime-bound progress retained. No
  body/source/config/tools/docs/include changes; no broad searches,
  followups, adoption, commits or registration.
- Batch 1094 (near, 0/1): Guard cost/forcedpick/push change concerns inner
  q stores, not the currently mismatching max-comparison temps. It does
  not prove a stockP6 matching benefit here. Reusing k still lowers to an
  independent max-value temporary; shared q declaration changes its graph
  node ID but retains cost192/color r5 and native code. Two controls
  exhausted; no repeated pragma/type/order/aggregate sweep. An initial
  shared-q scratch spelling placed a declaration after a statement and
  failed C89 syntax; corrected declaration placement in the same control.
  Initial error source/logs retained. No tracked edits.
- Batch 1095 (far, 0/1): LastUse guard restores protection on abs(dx)
  tempv56, cost0, removes it from forced competition and rotates five
  named registers relative to ROM. P6xray observer parity verified per
  source; native stockP5/P6 checks remain authority. Moving dy computation
  past first abs changes tempforced competition (cost2) and lowers
  P6score48->35, but does not beat retained P5score22. No
  repeatedpragma/type/order sweeps, narrowing, inlineabs/MMIO/ABI changes,
  or sourceadoption. Protected 7695 files unchanged; all
  matching/diagnostic processes finished.
- Batch 1096 (mid, 1/1): Guarded sp1p6 allocation diagnostics found a
  strict actual-stock6 match after18 fresh xray declaration variants
  (15->5->0). Move uninitialized s32 declarations w4 before w0 and w2
  before w3; types, calls, PRNG order, expressions and initializers
  unchanged. Actual stock5 still differs by7; add only the
  function-specific sp1p6 override. Independently reviewed source and
  strict relocation-aware checks:
  build/reports/guard_1096/source_review.md. Candidate SHA256 f6e6d9d5119f
  f552f136c76f0ea55f227c1cf7699f1ca5a51c2f0d010311490c,0x324bytes. Eight
  preceding consumer-staging/explicit-output ABI controls had no useful
  gain. func_ov000_01fff130 takes2 logical args plus a hidden16-byte
  structure result pointer; do not mistake the third physical input
  register for a missing logical argument. func_ov000_01ffe3bc updates
  PRNG state; preserve call count/order and signed half truncation.
  Evidence: build/reports/sp6_guard_1096_investigation_20261117/.
- Batch 1097 (far, 0/1): Retained only ownedsource two-line
  initialization-order change forrootreview; no config/tools/docs/include
  changes, commits, registration orfullbuild. Fullnative
  source/compilerhashes andproofs retained. Measuredguardcompetition
  changes v288/v321/v363 correspond to three softwareoutputcursors and do
  not alter actualcolors. Newgain comes from diagnosed entryblock
  spillstore/mov source-ordertie, not a compiler-specific claim.
  Failedfamily: moving pure w1 fullwidth OR
  afterexistingvolatilecolorstore does not change the register-pressure
  scheduling decision; no broadpragma/order/type sweeps,
  speculativepacking, narrowing, Qlayout orconditionaloutput
  initialization changes.
- Batch 1098 (far, 0/1): Guard-changed v321 corresponds to the clip
  context, not the coordinate/color register residual; its current native
  r7 already agrees withROM. Two grounded controls only: immutable
  array-address carrier; same carrier plus one propagationoff setting. No
  broad pragma/type sweep, cursor rewrite, narrowing, or
  color/clipping/layout changes. Both rejected/no gain. Fresh
  guarded-native proofs, exact source/runtime hashes, actualstock P5/P6
  matrices and strict logs retained. Protected
  source/config/tools/docs/include hashes unchanged.
- Batch 1099 (mid, 0/1): One actual-stockP6 xray-only profile, not a
  pragma/type/mutate sweep. Every retained best source is byte-identical
  to owned draft, preserving full domains/calls/MMIO widths and order. All
  7695 protected files unchanged; no source/config/tools/docs/include
  changes or commits; all processes closed.
- Batch 1100 (far-big, 0/1): One actual-stockP6 xray-only profile, not a
  pragma/type/mutate sweep. Every retained best source is byte-identical
  to owned draft, preserving full domains/calls/MMIO widths and order. All
  7695 protected files unchanged; no source/config/tools/docs/include
  changes or commits; all processes closed.
- Batch 1101 (mid, 0/1): One actual-stockP6 xray-only profile, not a
  pragma/type/mutate sweep. Every retained best source is byte-identical
  to owned draft, preserving full domains/calls/MMIO widths and order. All
  7695 protected files unchanged; no source/config/tools/docs/include
  changes or commits; all processes closed.
- Batch 1102 (mid, 0/1): StockP6 hash2819dea7 pinned; candidate strict
  checked with actualstockP5/P6. Guard observer remains diagnostic only,
  freshly gated for each distinct source. No broadpragma/type/mutate
  grids, structural rewriting, extra controls, or tracked
  source/config/tools/docs/include changes.
- Batch 1103 (far, 0/1): StockP6 hash2819dea7 pinned; candidate strict
  checked with actualstockP5/P6. Guard observer remains diagnostic only,
  freshly gated for each distinct source. No broadpragma/type/mutate
  grids, structural rewriting, extra controls, or tracked
  source/config/tools/docs/include changes.
- Batch 1104 (near, 0/1): StockP6 hash2819dea7 pinned; candidate strict
  checked with actualstockP5/P6. Guard observer remains diagnostic only,
  freshly gated for each distinct source. No broadpragma/type/mutate
  grids, structural rewriting, extra controls, or tracked
  source/config/tools/docs/include changes.
- Batch 1105 (far, 0/1): One actual-stock6 xray-only search (120s
  cap,-j2,--no-history): 1 new/0 reused variants; P6 39 -> 39, candidate
  P5 39. No adopted source change; full candidate/diff and strict P5/P6
  logs retained. No pragma/type/mutate grid or structural rewrite; tracked
  protected hashes unchanged.
- Batch 1106 (mid, 0/1): One actual-stock6 xray-only search (120s
  cap,-j2,--no-history): 1 new/0 reused variants; P6 14 -> 14, candidate
  P5 14. No adopted source change; full candidate/diff and strict P5/P6
  logs retained. No pragma/type/mutate grid or structural rewrite; tracked
  protected hashes unchanged.
- Batch 1107 (mid, 0/1): One actual-stock6 xray-only search (120s
  cap,-j2,--no-history): 1 new/0 reused variants; P6 15 -> 15, candidate
  P5 15. No adopted source change; full candidate/diff and strict P5/P6
  logs retained. No pragma/type/mutate grid or structural rewrite; tracked
  protected hashes unchanged.
- Batch 1108 (near, 0/1): Planning audit
  located359savedCfiles/194definitionhashes;all3unique historical
  inlinehelpers returnvoidandwrite throughQ*. Scalar-return family
  narrowlynew;parameterorder aloneold.
  Audit:build/reports/a300_inline_family_audit_20261117.json.
  Actual4scalar-return cases add4vregs(353->357),but realmax-loadcolors
  remainwrong. The extraIDs didnot supply the desired relative coloring
  inthese4cases;newselector + comparison survives andregresses size.
  Family stoppedafter4. All4rejected; no changesoutside scratch evidence.
  Stockcompiler/nativeobject/observedobject/trace/sourcehashes and guarded
  proofs validated. No trackedsource/config/tools/docs/include changes.
- Batch 1109 (far-big, 0/1): Size+4 is a netcodegen mismatch, not proof of
  one removableisolatedinstruction; safefielddataflow simplification
  worsened shape andsize. No trackedfileschanged; protectedsnapshotexact;
  no fullbuild/config/tools/docs/commits/push. Twofamilies only;
  current154gain retained.
- Batch 1110 (far-big, 0/1):
  Broadtypedquadhelperfamilywasalreadyusedinbatch655;
  thisexperimentcontrolsONLYexactcurrent-body extraction
  withby-referencecaptures, not
  oldnormalization/privatevector/product-temp/store-orderchanges. Negative
  result closes theseexacttwoforms; no morefamilies/flags/grids attempted.
  No tracked/source/config/tools/docs/include changes;
  protectedsnapshotunchanged; allprocessesclosed.
- Batch 1111 (mid, 0/1): Bounded immutable-seed crossover: current: 7/4
  P5, 7/4 P6; plain_pre_7_source_baseline: 8/0 P5, 8/0 P6;
  C4_exact_type_alias_parser_seed: 8/0 P5, 8/0 P6. Fresh strict
  checks/native objects and guarded direct-stock parity retained. No
  cost/protection/forced/color signal and no compiler-specific useful
  gain; no xray search or source variant. Current source retained. Prior
  P6 coverage was unestablished, not proven absent. Historical P5 size
  rejections were not used to infer P6 behavior. No
  source/config/tools/docs changes, override, registration, commit or
  fullbuild.
- Batch 1112 (far, 0/1): Bounded immutable-seed crossover: current: 86/-4
  P5, 86/-4 P6; fullword_bit_slice_pack_and_lifetimes_profile_raw_best:
  85/-40 P5, 85/-40 P6. Fresh strict checks/native objects and guarded
  direct-stock parity retained. No cost/protection/forced/color signal and
  no compiler-specific useful gain; no xray search or source variant.
  Current source retained. Prior P6 coverage was unestablished, not proven
  absent. Historical P5 size rejections were not used to infer P6
  behavior. No source/config/tools/docs changes, override, registration,
  commit or fullbuild.
- Batch 1113 (far-big, 0/1): ARM ordinary locals are assigned once in
  classes size 1, size 2, sizes 3..8, sizes 9..64, and sizes >64. All
  final offset changes here come from the common outgoing/spill prefix; no
  individual repacking was observed. The case2 frame base is initially
  hoisted, then rematerialized on the second coloring after spill-driven
  low-field expansions. The second physical spill is a->x[i2], not the old
  presumed y[ni]. The final four spill bytes use alignment slack,
  preserving the 424-byte frame. Read-only private observer output matched
  stock sp1p5 whole ELF, allocated native payload, and relocations for
  each measured input. Stock remained authoritative. No source control was
  justified; investigate the actual interference/spill-victim difference
  using the recorded object and vreg map.
- Batch 1114 (near, 0/1): One case cap reached; zero searches, additional
  variants, or followup cases. Source unchanged; no registration or
  override. Actual firstPCode contradicts the intended OLD-first creation;
  graph renumbering remains a diagnostic wish, not supplied by this
  expression spelling. 7696 protected file content hashes unchanged;
  original compilers/launcher verified unchanged. No git/fullbuild/push.
  Existing observer reused without modification.
- Batch 1115 (far-big, 0/1): No actual wrong call target: +0x558
  relocation label is shifted FP calls; +0xfd8 self-call is align
  display-only. +0x578 stack tag is pG/pBl scheduling with same slots. r5
  lifetime/cost/degree/register stays stable; removing pc root changes lv
  allocation and global frame/spills. Restoring a ROM read order can
  worsen global matching. Independent known101-pcode c2B cut unchanged; no
  repeated mask/helper/dv/type/pragma families. Two authorized families
  exhausted, tracked source unchanged.
- Batch 1116 (mid, 0/19): Audited 19 unchanged sources across seven
  installed stock releases (133 exact-source/version pairs) plus 19 fresh
  P5 native baselines; no source edits or overrides. Strict authoritative
  match.check and match.score_detail consumed retained native objects,
  with actual argv, code and relocation evidence, stock
  exe/DLL/runtime/header identities and protected-file closure. Prior
  historical all-version cohorts were not source-bound to these inputs;
  this is new recovered exact-pair coverage, not a claim that the sources
  were never historically compiled. Canonical unmatched scores remain
  configured P5.
- Batch 1117 (mid, 0/19): 19 fresh P5 baselines plus133 assigned
  unchanged-source/version pairs; strict native and relocation checks,
  objects and identities preserved. All
  source/header/config/tool/flags/runtime/DLL/wibo/x87 pins equal before
  and after. No observers, searches, variants or tracked edits. Coverage
  is exact-source/version evidence, not a never-tested historical claim.
- Batch 1118 (mid, 0/20): Exactly140 frozen current-source/version
  alternate pairs plus20fresh defaultP5 baselines; all160 compile
  successfully and strict-check NO MATCH. No score improvements over each
  currentP5 baseline. Seven releases
  only:2.0/base,sp1,sp1p7,sp2,sp2p2,sp2p3,sp2p4. These pairs lacked
  preserved source-bound results; no claim that historical sweeps never
  tried them. P6/P2/1.2/DSi not executed.
  Source/header/projectflags/mode/exe/DLL/wibo/x87 identities and exact
  argv pinned. Source/config/tools/docs/include protected snapshots agree.
  No
  observer/search/sourcevariants/override/registration/git/fullbuild/push.
  Root owns integration.
- Batch 1119 (mid, 0/19): 266 actual stock installation-path checks on 19
  unchanged sources; dsi/1.6sp2 is a known byte-identical exe/DLL alias of
  dsi/1.6sp1 and was directly checked, yielding 247 unique
  source/binary-profile pairs. Reused 19 P5 native baselines only after
  complete input fingerprint and prior artifact verification; canonical
  unmatched scores stay configured P5. Alternate scores are metadata, not
  matches. No source, tool, config, doc, flag or binary changes; exact
  stock native objects, relocation-aware strict logs, executed argv,
  identities and protected closure retained.
- Batch 1120 (mid, 0/19): 266 remaining-profile cells plus1 changed-source
  P2; actual stock native/relocation checks and identities retained.
  Fourteen installations represent13 distinct exe/DLL profiles; dsi/1.6sp1
  and1.6sp2 both checked, disclosed alias. P5 evidence reused only after
  same input/path/environment/runtime/native fingerprint validation; no
  source/config/tool/doc edits, overrides or registrations.
- Batch 1121 (mid, 0/20): All 280 authorized installation-profile cells
  executed directly. 275 strict nonmatches; no strict match or score
  improvement. Five func_020ff458/1.2 cells fail source compilation and
  are unsupported, not negative matching results. Fourteen installation
  profiles contain thirteen unique executable/DLL sets: dsi/1.6sp1 and
  dsi/1.6sp2 are a known complete-binary alias. Both paths were tested,
  without treating them as independent code generators. All twenty prior
  P5 baselines reused only after full
  source/path/header/flags/mode/runtime/DLL/launcher/x87/cwd/argv/tool and
  artifact pin checks. No 2.0 compiler rerun, observer, search, source
  variant, override, registration, git, full build, or push. Protected
  inputs unchanged. Missing historical exact rows do not establish
  never-attempted coverage.
- Batch 1122 (far, 0/1): Only the exact frozen candidate was checked; P5
  original and candidate both freshly compiled. Actual DWARF sizeof and
  all aggregate member/bitfield layouts retained; natural alignment
  contract preserved without added probes or flags. Strict alternative
  matches, if any, require coordinator review and registration; no
  cosmetic portability adoption.
- Batch 1123 (mid, 0/1): Only the exact frozen candidate was checked; P5
  original and candidate both freshly compiled. Actual DWARF sizeof and
  all aggregate member/bitfield layouts retained; natural alignment
  contract preserved without added probes or flags. Strict alternative
  matches, if any, require coordinator review and registration; no
  cosmetic portability adoption.
- Batch 1124 (far-big, 0/1): Only the exact frozen candidate was checked;
  P5 original and candidate both freshly compiled. Actual DWARF sizeof and
  all aggregate member/bitfield layouts retained; natural alignment
  contract preserved without added probes or flags. Strict alternative
  matches, if any, require coordinator review and registration; no
  cosmetic portability adoption.
- Batch 1125 (mid, 0/1): 13 actual stockP5 invocations: fresh current
  source plus12 unique approved states, identity baseline reused. No zero
  or new compiler/source modes. Frozen validator unchanged; runtime
  adapter separately hashed. Original/type/signature/initializer/body
  contract and native access/call/frame checks pass; no
  game/config/tool/doc edits. The two finite declaration groups are now
  covered on source SHA256
  0a7737b93f5a475b6f7c46de9273652cd50bf1156fe70cd9846774038d995c45. No
  broader family novelty or exhaustion claim.
- Batch 1126 (mid, 0/1): Only the frozen 120 permutations at slots
  1,2,3,6,7 were admitted. Same scope; no hoist and no globally
  novel-family claim. Original 1125 sources, objects and actual argv
  retain their original paths. Full recorded input/manifests verify; fresh
  strict object checks agree. No match or nonzero gain; no
  source/config/tools/docs edits, compiler override, registration or full
  build.
- Batch 1127 (mid, 0/19): Exactly one caller-only size pragma inserted
  before parsed target definition after existing pragmas; helpers, source
  bodies, types and signatures unchanged. Fresh unchanged stockP5
  baselines; OFF must equal all allocated native sections and relocations
  before ON stockP5 and stockP6. Complete environment, source, headers,
  DLLs, compiler, runtime, argv and native evidence retained. No
  src/config/tools/docs edits, searches, observer compiles, overrides,
  registration, Git mutations, full build or push. Mandatory brief
  performs internal read-only git rev-parse root discovery through
  searchhist.runs.
- Batch 1128 (mid, 0/19): Fresh strict matches, if any, are candidates in
  the evidence report; no source adoption/registration/override. 19 frozen
  caller-only pragma controls; native payloads, relocations, score/size,
  call/frame evidence and runtime/input hashes retained. Earlier reports
  preserved; complete environment hash binds each fresh compiler
  invocation.
- Batch 1129 (mid, 0/20): 20 fresh unchanged stockP5 baselines
  reproduce1118; all20 caller-only sizeOFF controls reproduce complete
  allocated native payload and relocations.40 sizeON controls under actual
  P5/P6 compile successfully; no strict matches or score gains. SizeON
  changes18/20 functions under each compiler and regresses all18 changed
  scores;020437f0 and ov004_02135a80 stay native-identical. P5/P6 sizeON
  native payload+relocs are identical for all20. No extra native helper
  functions or executable sections. Only40 frozen scratch sources each
  containing one insertion were created. Full protected tree hashes
  and1191 prior report file hashes unchanged. No
  source/config/tools/docs/include edits, search/grid/observer, git
  mutation/fullbuild/override/registration/push. Canonical unmatched
  scores remain retained P5 scores. Cached brief diagnostics invoke20
  read-only git common-dir probes; coordinator clarified incidental root
  discovery is permitted. No git mutations.
- Batch 1130 (mid, 0/1): Three native compiles only: fresh unchangedP5 and
  one frozen candidate P5/P6. No followup variants/search/observers.
  Candidate negative establishes local access ordering mechanism but not a
  matching source remedy. Baseline score10 and source retained.
- Batch 1131 (mid, 0/1): Exactly3 stock compiler invocations: fresh
  unchangedP5, one frozen candidateP5 and same candidateP6. Current
  defaultP5 score8 retained. Complete
  actualargv/source/header/compiler/DLL/wibo/environment before/after pins
  plus native/call/frame/relocation outputs retained;7,695 protected files
  unchanged. The proposed generated-runtime-helper versus explicit-call
  representation produces identical stock native code for this exact
  source. This one bounded test is closed; no followup variants.
- Batch 1132 (mid, 0/1): One stock-gated P5 diagnostic source pair; both
  complete native+reloc and raw-object parity gates passed. Five total
  compiler processes includes one archived stock orphan after runner
  missing-import recovery; four accepted pair processes. No new source
  variation. Baseline score10 retained. Paired volatility fixes event
  ordering but removes a physical-r0 interference edge and reverses the
  common pointer role.
- Batch 1133 (mid, 0/1): Exactly3 serialized stock compiler invocations:
  unchangedP5, candidateP5, candidateP6; no additional
  variants/search/observer. Current source, headers, config, tools and
  docs unchanged; no registration, override, git mutation or full build.
  Frozen candidate SHA256
  34671c127748e67aa396d8567705d7d44d2fb88370a264a9ce660e8a643befd7.
- Batch 1134 (mid, 0/1): Exactly3 actual stock compiler invocations: fresh
  unchangedP5 and the one frozen candidateP5/P6. Canonical currentP5
  score59 retained. Actualargv/source/header/compiler/DLL/wibo/environment
  before/after pins and complete allocated native/relocation/call/frame
  outputs retained.7,695 protected files unchanged. Bounded
  current-candidate coverage:85,522 score rows/25 retained sources, no
  exact prior candidate or retained count-storage representation. This
  closes that representation change with a measured regression.
- Batch 1135 (mid, 0/1): Three actual stock compiles only; one frozen
  FC-read-only candidate, no observers or further variants. CandidateP5/P6
  are complete-native no-ops versus freshP5. Baseline10 remains canonical;
  no source adoption.
- Batch 1136 (mid, 0/1): Three actual stock compiles only; one source
  control, no observers/search/followups. Explicit packed bottom-y scalar
  does not remove duplicate SUB under current settings. Baseline149/+4
  retained. Independent source review and exact native FIFO Boolean-DAG
  proof pass; candidate is negative evidence only.
- Batch 1137 (mid, 0/1): Exactly3 serialized stock compiler invocations:
  fresh unchangedP5, frozen candidateP5, same candidateP6. Fresh baseline
  reproduces1128 full allocated payload+relocations. One P6 preflight
  halted before invoking compiler because tool-injected CODEX_TOOL_CALL_ID
  changed. Both complete environment manifests retained; every other
  environment variable and source/header/compiler/DLL/wibo/flag pin equal.
  No completed compile repeated. Current source, include, config, tools
  and docs unchanged across7695 protected paths. No registration, compiler
  override, git mutation, full build or push. Canonical unmatched score103
  describes worker current source at closure; proposed semantic
  correction141 is explicitly separate for root adoption/ingestion. Root
  adopted semantic repair on agent/codex-compiler after independent
  source/native review; default score141 reproduced twice. Higher score
  honestly replaces103 because old alias behavior differed fromROM. No
  registration or override.
- Batch 1138 (mid, 0/19): Read-only memory-order triage;19 exact-current
  sources bound to retained fresh actualstockP5 baseline1127. No new
  compiles, search, observers, source variants, matches or changes. No
  supported alias-order repair candidate.17 scoped regions have no
  supported changed external effect; this is not whole-function
  equivalence. ov003_021372b8 has exact mapped-native mode3 counterexample
  at+1a8 (arg3=-2 ROM/-1 P5) from uninitialized switch-default values;
  initialized0/1/2 domain and safe C repair unresolved. 020508f0
  actual64/34 MMIO write address-width sequences paired; packed-value/path
  proof unresolved. Detailed scope/provenance/limits:
  build/reports/memory_order_1138/report.json and coverage.md. Retain all
  original defaultP5 scores.
- Batch 1139 (mid, 0/19): All19 assigned functions triaged against
  source-bound actual stock P5 native artifacts;352f4 uses landed1137
  candidate141/-4. No game compile/search/observer/variant/tracked
  edit/git command. Exact role/path proofs cover11 regions across7
  functions; repaired352f4 suffix247 instructions and both f0518 quad
  endpoints additionally checked. MMIO d52e0 writes preserve
  addresses,widths,values and order. One conditional b3684 mapped-native
  interval divergence: i=O+78 changes O.f88 from6 ROM to0 current. Known
  caller passes stack input, so whole-call reachability/normal gameplay
  error is unproved; no repair candidate generated. All scope/domain gaps
  retained in memory_order_1139/coverage.json.
- Batch 1140 (mid, 0/20): All20 current
  source/header/toolchain/flags/native/relocation bindings verified
  against retained fresh1129 stockP5; retained default scores unchanged.
  No confirmed semantic defect or supported repair. No game compile,
  search, observer, source variant, src/config/tools/docs edit or git
  mutation. Scoped review only; four functions explicitly qualify
  quiet-memory or indirect-caller domains. Detailed coverage and proofs:
  build/reports/memory_order_1140/report.json.
- Batch 1141 (mid, 0/1): Exactly one frozen in-arm shift candidate,
  stockP5 baseline and candidateP5/P6 plus one native-gated candidateP5
  observer: four compiler processes. Target interference is removed, but
  no score gain; current source and retainedP5 score59 unchanged. No
  source/config/tools/docs edits, git, search, follow-up variants,
  registration or full build.
- Batch 1142 (mid, 0/1): One endpoint-capture follow-up on1141, three
  actual-stock compiles plus one candidateP5 observer; four total
  processes. Specific physicalr2 constraint removed, but stockP5/P6
  remain59/exact size. Desired role map is legal; actual lowest-free
  cascade differs. Source/native proof scope and dead
  callee-save/private-stack qualification are explicit. No
  source/config/tools/docs/git/search/adoption changes.
- Batch 1143 (mid, 0/1): One frozen distribution candidate, currentP5 and
  candidateP5/P6 plus one native-gated observer: four processes. Candidate
  regresses59->73/+24. First scheduling removes intended raw/endpoint
  overlap; distinct raw/shifted identities survive. Full-byte native
  caller proof and layout mapping pass; extra nativebranches remain.
  Retain current59; no adoption/followups/tracked edits. Numbering
  correction: optimized ARM uses one transformed prepend-Object list
  at0x4fb670, not an anonymous-name class sort. Earlier blanket
  class/first-use rules are superseded by
  docs/research/mwccarm-optimization-level.md and
  color_priority_a88d8_followup_20261117 primary proof; frozen historical
  reports retained.
- Batch 1144 (mid, 0/1): One frozen original-source join-stage candidate;
  fresh stockP5 baseline, stockP5/P6 candidate, one native-gated P5
  observer: four processes. Candidate changes13localwords and
  regresses59→64/0. Shift/ADD tie order changes but raw/product
  interference remains. Source/native caller-domain proofs pass with
  deadr3/r6/private-callee-stack qualification. Retain current59; no
  adoption or extra experiment.
- Batch 1145 (mid, 0/1): One frozen flag-arm shift candidate: fresh P5
  baseline, P5/P6 candidate and one native-gated P5 observer; exactly four
  compiler processes. Candidate improves 59 to 57 at unchanged size. It
  keeps raw/endpoint overlap, removes raw/product conflict and merges the
  two shifts after coloring; six native tail words match ROM. Independent
  source and complete changed-region native proofs pass. Preserve gain for
  root review; canonical current stays 59 pending adoption. Root adopted
  safe draft improvement59to57, source
  be26fc130802c06c0a9c5ee11cd4794ad6872223; independently
  defaultstockchecked57 twice, source/nativefullbyte-domainproofs pass. No
  match, override or registration.
- Batch 1151 (near, 3/3): When xray reports that no single what-if fixes a
  register swap, stack several (`xray.py whatif FUNC --at vA=N --order
  vB,vC --order ...`) until it predicts 0, then find one spelling per
  what-if. In func_02039838 none of the three edits scored better alone
  (18, 9, 8 against a baseline of 8), and all three together scored 0:
  hoisting the block declaration `s32 cnt;` above `fn` (cross-block
  locals: first declared numbers highest), computing `sh` before the
  `mask` load, and computing `nxt` before the `g` load. func_020970d8: the
  second loop's counter and the call result had identical neighbour sets,
  so only their numbering decided the order, and the result temp always
  numbers above any counter. Lifetimes off made both loops share one
  counter web (colored first, r4). The reused local `v` also had to be
  split into one named local per role (v, fl, bits): with lifetimes off
  alone its three webs merged, and the counter dropped below K one sweep
  earlier (pushed in sweep 4, not 5), so it was no longer colored first.
  `tools/xray.py`'s simulate() with an info dict shows each vreg's sweep
  and starting degree. func_0208b840: an inner-loop invariant `off = i *
  0x3c` becomes an IR loop-invariant @N object (numbered low, degree 14,
  colored before the loop's temps), even with lifetimes off. With
  `opt_loop_invariants off` and the product written inline as `((u8 *)base
  + i * 0x3c)[0x43]`, the backend hoists the mul under its own codegen
  number; xray on the final source shows it as v158, between the base load
  v157 and the add v159. The spelling `base[i * 0x3c + 0x43]` hoists
  `+0x43` too.
- Batch 1152 (near, 2/2): func_020743ac (entry stack-param load ldr m
  placed between ldr src / str src home spill): give m and n their
  caller-declared u8 type AND declare the callees they are passed to with
  u8 params (func_0205d570(u8 *, u8, u8), func_020a06e4(u8, u8)). The sole
  ROM caller, func_02074614 (relocs: 0x020746e4), passes both with ldrb,
  so the values fit. u8 passed to u8 keeps the word ArgInit ldr at entry,
  and the matched build's post-RA DAG has a memory edge ldr fp,[sp,#112]
  -> str r0,[sp,#116] (latency 2), which puts the load at 0x10. This fits
  the 1-byte-Object worst-case alias set
  (research/mwccarm-scheduler-memory.md). With u32 callee params the u8
  params are loaded lazily with ldrb; with u32 params there is no edge.
  Found via matched func_02102c24, whose u8 stack params load with ldr and
  carry such an edge. func_020a6fd4 (count-loop bound, element and base in
  rotated registers): with LI on, the IR pass hoists data_02130510.f6c0
  into a low @temp, which is coloured last. The fix reads it through the
  existing pointer local, re-set in the loop test: pb = &data_02130510; if
  ((s32)r6 < (s32)pb->f6c0) goto body; (the file has opt_propagation off).
  The IR then leaves the load in the loop (inferred cause: pb is assigned
  inside the loop). Backend LICM hoists it with its code-generator number
  from the test line: v381, above the element v377 and ap v129, so it is
  coloured first (r0), as with LI off. LI does not have to be off for the
  whole function. The fix also needs { s32 v = ap[r6]; if (v == h) r4++; }
  for cmp load,h (without it the score is 1). When no height explains the
  scheduler's order (xray sched: the other instruction has a higher
  height), an edge is missing. Add candidate edges to the post-RA DAG and
  simulate it with xray.list_schedule to find the one that reproduces the
  ROM. Then find matched functions whose post-RA DAG has that kind of edge
  and copy their spelling.
- Batch 1150 (far-big, 0/1): A stack slot stored once before a loop from
  the register of a value set just before it, and loaded conditionally
  inside the loop (`ldrne rX,[sp,#K]`), can be a hoisted constant rather
  than a variable: an in-loop `x = -1;` that backend LICM moves to its own
  preheader block, CSE makes a copy of the in-region -1 holder, and the
  allocator stack-spills (mvn is not rematerialisable). Try the literal in
  the loop. A -1 written after a 1 in the same region is built as `sub
  rD,rH,#2` from the 1's holder (func_ov003_0213d528); write the -1 first,
  and the 1 stays a plain mov. For the integrator: on func_ov003_0213d528
  the hoisted -1 became a copy of cur before allocation, although the
  preheader veto in research/mwccarm-constant-registers.md should stop
  that; it seems to cover only cheap mov-immediate constants. A variable
  read in that LICM preheader block pays one more L at the block's entry,
  which can flip a spill-pick tie.
- Batch 1149 (far-big, 0/1): A named index temp for a sub-expression used
  three times across a 100-pcode cut (j3 = r5 + 3) costs 2 in the earlier
  block and saves 1 per use, moving the later cut by one statement:
  func_02035660 7 -> 3; block-local and function-level declarations both
  work. xray.py counts with opt_common_subs removed shows where IR CSE
  would put such index temps (+2 per temp, -1 per use): a quick way to
  find a 1-2 pcode cut shift in a common_subs-off draft. Duplicate stores
  to one stack field in the same block are deleted before the first
  schedule; only a store to a field rewritten in a later block survives to
  steer a first-schedule pick (func_02035660's f24).
- Batch 1153 (near, 3/4): Web merges xray predicts (a variable's webs as
  one) are realised by #pragma optimization_level 2: under plain
  opt_lifetimes off func_0204e4ac's CSE-merged counter j stayed a low @N
  temp (76), under level 2 it is a named local (0); then one local per ROM
  register (from the draft's xray, the ROM register of every @N web) and
  block locals hoisted. func_ov008_02138168 matched under either. Under
  lifetimes off/level 2 an inner ?: keeps its own conditional-lowering @N
  temp, so the web is not joined: write it as if/else assigning the
  variable (func_ov008_02138168). func_020437f0: a commutative swap that
  scored worse alone (16 -> 29) matched under level 2; volatile row reads
  replaced by a plain const s32 *p = (const s32 *)m access path (not CSEd
  with the else-branch reloads).
- Batch 1154 (near, 1/4): func_02041130: spill stores whose order the ROM
  fixes only through memory edges. The ROM keeps the unknown-pointer load
  ldr [r9,#8] ahead of the ax/ay spill stores and chains the two stores.
  Treating the two narrow spill stores and the block's four
  unknown-pointer loads as worst-case aliases reproduces the ROM block
  exactly in xray.list_schedule: 9 edges (6 load->store, 1 store->store, 2
  store->load). Declaring ax, ay s16 alone did nothing, because loop
  invariants (LI) hoisted the loop-invariant (int)ax conversion into a
  word @N temp, and that temp is what got spilled. With #pragma
  opt_loop_invariants off the s16 Objects themselves spill and it matches.
  Check xray.py passes: the spilled vreg must be the narrow named local,
  not an @N. Backend LICM size gate diagnosis: copy tools/xray/hook.c to
  scratch and add a hook on the call at 0x509b14 (cdecl, one arg) ->
  0x585ee0. Replicate its count: blocks are walked from loop+0x24
  (node->+4 block, block+0x14 first pcode, pcode+0 next); skip pcode
  flags&0x10 and pcodes where 0x501000(pcode) != 0; the gate opens if
  count <= 32 (only for loops with inner loops, loop+0xc != 0, and weight
  loop+0x50 <= 8). Patch it through xray.PATCHES and
  build(directory=scratch). It prints counts per LICM call and can force
  the gate per call. A call result held in a local instead of a reload,
  and byte-offset spellings that let CSE share a shift between loads, each
  removed one counted pcode and left the bytes unchanged (func_02041af8).
  First-schedule pressure mode can be approximated from xray's pre-RA
  block dump: live = a live-in count (fitted, 1 or 5 here), then per pick
  +1 per def-only argument whose register has later uses (a physical
  argument register counts again at each def) and -1 when a register's
  last use is picked. Mode is on at live >= 14. With a fitted live-in this
  reproduced the dumped press flags of func_020b3684 and
  func_ov004_02135b34, and shows when one more live value would turn a
  height pick into an input-order pick.
- Batch 1157 (mid, 3/4): 8-value stall where the ROM colours some members
  a sweep later than numbering allows (params before locals): split a role
  the ROM keeps in the same register off a reused variable
  (func_ov003_0213ca88: edge-test flag ok split off counter k). Observed
  on the registered source: at the stall ok and k are at degree 14 and the
  other seven at 15; after the a1 pick ok, k, e, pool go in one sweep and
  a0, mode, off, i in the next. Then order declarations (pool, e, k, ok, i
  last). xray whatif --late a0,mode,off,i --order k,e,pool predicted it
  before editing. An s32 local passed to a u32 callee parameter is a
  conversion @N temp numbered below every named local (func_020d1e80's
  col); declaring the callee parameter s32 (ABI-neutral; the matched
  definition func_020d1d28 has u32 d) keeps it a named local whose number
  follows declaration order. func_020951fc: lifetimes off with one counter
  for two loops (union degree 15 >= K, coloured first, r0); s = &q[i]
  computed before d = &p[n]; the loop base 'q = l.b1;' as the first
  statement inside the loop body: backend LICM hoists it keeping its
  codegen number (between e1's temp and the loop temps), so it takes ip
  instead of the already-obtained r8.
- Batch 1155 (mid, 1/3): A ROM store placed after the next call's argument
  adds, with its value in r3, means the block's end was scheduled out of
  register-pressure mode, so the store is in a new 100-pcode block. Split
  the product from its store ('pp = fxm(..); field = pp;'). Then add
  trace-free pcodes before it until the store statement is entered at 101
  (func_02031dbc): an s32 prototype for a callee that really returns
  (MTX_Inverse33, func_02000ff0), SDK-style SinIdx/CosIdx/AngIdx inlines,
  s32 read temps for a call argument, and a named call result ('s32 a =
  f(..); ang = a;'). A cut before the product fails. The rounding
  constants #0x800/#0 stay in held registers in the new block (mov
  ip,#2048; adds/adc with registers); this persists with opt_common_subs
  off, and only a call between the blocks cleared it in these tests (an
  indirect store did not). The s64 sign word of a multiplier reused from
  the earlier block gives umull+mla; it is smull again when the multiplier
  goes through a fresh copy local. Register-pressure mode is decided by
  the live count. Each call argument defined straight into r0-r2 adds 1 to
  it until that register's last use in the block. A long block with
  several calls therefore stays in pressure mode to its end, and only a
  codegen cut resets the count (func_02031dbc's tail). Arguments of an
  inlined call are evaluated right to left. To move a load earlier in a
  block's input order, move its parameter to the right in the inline's
  parameter list (func_0208d128: (q,x,y,v,z,u) gives the ROM's load
  order).
- Batch 1156 (mid, 4/4): func_020455fc (guide Still open: entry spill
  stores b,c,d before the stack-param loads): params narrowed to the
  matched callee func_02045f50's types (u16 b, u16 c, u8 d, s8 f; extern
  copied exactly from its definition) so their spill stores and the word
  ArgInit loads join the worst-case alias set, plus #pragma
  opt_loop_invariants off with (u8)f, (u8)g and buf + 1 written inline in
  the inner loop: backend LICM puts the ands/adds in their own preheader
  block, so the entry block's first schedule keeps the param copies first
  (rank 0). xray/list_schedule showed the needed post-RA input order. b is
  u16 although func_020636dc passes a u32 call result (v14); b only
  reaches the callee's u16 pA and the bytes are identical. func_0204af24:
  a dead count load the ROM puts in n's register (r5) needs n's def and
  use in different blocks (i = n - 1 after the predicated if, type kept in
  its own variable t so h = *f8 can precede the if); then the p/n colour
  order needed opt_common_subs off, and with CSE off a loop test value
  reused in the body must be spelled (c = p[n]) != 0 in the test.
  func_0207c7a0 and func_0205a7ac: first-schedule register-pressure picks
  (14+ live) off by one live value. func_0207c7a0: a draft 'void *volatile
  t' was a plain local the allocator spills anyway; as a vreg it is live
  through the body (+1), flipping a const/load pick and an argument-add
  pick. func_0205a7ac: r8 (one web under lifetimes off) held both the b10
  coordinate and the loop counter, so its live-out bit kept it counted
  through the call block; a separate local bz for the coordinate fixed the
  registers (score 3). The rest: bx/bz/rx/ry as s16 locals with
  func_020429d8 declared (s16, s16, s16, s16, void *) as other matched
  callers do (rx/ry only avoid truncation at the s16 call); the narrow
  spill reload of bx then carries memory edges to the zero stores (checked
  in the post-RA DAG), so the zero no longer wins the uncovers tie and mov
  r7, r0 goes first. search.py on the score-3 draft stayed at 3 (log
  normal).
- Batch 1158 (mid, 0/4): A param the ROM spills for real but ours keeps
  (volatile-local drafts): check xray passes for an exact cost/degree tie
  with a hoisted lda (the tie keeps the higher vreg, so the param is never
  picked); move a use so two reads share a reload region to prove the
  target, then look for a C/L asymmetry rather than more search
  (func_ov011_021376b0). Register-only swap of a value with two webs (r4
  vs ROM r5): reuse a later loop's local for it under opt_lifetimes off so
  the single vreg interferes with that loop's r4 counter (func_020ff458 p5
  -> x, 13 -> 9). In these tests unsized extern arrays were exempt from
  the may-alias size rule; the symbol-gap size (data_02130510[3]) made far
  fields may-alias and kept their stores before another global's store, so
  a natural rsb spelling replaced volatile stores (func_020aa33c, 10 ->
  5).
- Batch 1159 (mid, 4/4): A pre-loop value that ROM computes in the loop
  preheader, beside backend-hoisted invariants, can be written inside the
  loop body under opt_loop_invariants off. Backend LICM moves it into the
  preheader, which our first-schedule dump of func_ov004_0213a670 shows as
  its own block, so liveness and colouring change. func_0207413c:
  (s8)f,(s8)g as call args. func_ov004_0213a670: loads and shifts before
  the loop, divisions and the one/m/k locals in the body. The entry block
  then schedules the call-result copy after the loads (rank 0 at a height
  tie). func_ov007_02139b10: hand-made field pointers replaced by plain
  l.e[i].a / l.e[i].b. func_020b3cf8: one inline site's loads were in a
  pressure-mode first-schedule order, and ROM needs that block rescheduled
  after allocation. Writing that site's inline as 'if (o != 0) return
  expr; return 0;' gave ROM's order. The dump shows the compute arm now
  ends in a branch pcode that a later pass deletes, so the block is
  scheduled again after allocation. The other sites kept the 'if (o == 0)
  return 0;' form. func_020b3cf8 scratch-register swap in one block: a
  sweep of all 30 dependency-valid orders of six statements matched. The
  enabling spellings were the merged a1 = hq + s8 / 2 and the product in a
  named temp k = s10 * 0x14, then mid; k; p4; ld; pos; a0. To test a
  first-schedule order before editing source, re-run xray.simulate on the
  pass graph with that block's interference rebuilt (smull defs also
  interfere with its sources).
- Batch 1160 (mid, 0/5): A 'mov rX,#0' the ROM keeps before hoisted
  invariant ands (ours puts them first by pre-RA rank 2 < 4):
  opt_loop_invariants off makes backend LICM place the ands in a separate
  preheader block after the zero (func_020f28a0 loop 4, pre-RA dump
  checked); in a call loop, tc explicit with the other two tables inline
  reproduced the ROM's tc, zero, 778, 77a preheader (func_0210414c, 22 ->
  20). xray's ROM votes align instruction text ignoring registers, so
  after a post-RA reschedule they can assign the wrong ROM register to a
  vreg; mapping ROM and our defs by value identity (opcode + operand value
  ids from function entry) gives exact per-vreg targets, and a
  same-ROM-register edge then flags a statement order the ROM cannot have
  (twin: hi |= g << 5 must precede the bl computation). A loop-invariant
  local the ROM keeps in ip (the only free volatile) was coloured first,
  i.e. pushed alone in the last sweep: declaring it last made the twin's
  iw compile to rsb ip.
- Batch 1161 (far, 1/4): Lifetimes-off 8-clique in a switch arm
  (func_ov003_021372b8): reuse the variable that is live at the join as
  the arm's intermediate (y = s->f8 - gy), hoist the arm's block pointer
  to a function-level local, and take the declaration order from permuting
  xray.simulate numbering of the named vregs (a short script over
  xray.run/rom_votes/simulate); the other arm's temps matched with one
  statement per coordinate (sx = s->f4 - n1 - h->f130). A post-RA tie
  between a hoisted LI partial (cx/4096's asr/add at the preheader end)
  and an earlier constant: compute the division before the loop instead;
  the final asr #12 still folds into the in-loop use, and statements
  placed after it then follow it in program order (func_ov003_0213be28).
  u16 pack B form with the hi in a callee-saved register: a block with a
  named lo assigned before a named hi (u32 l = (u16)x; u32 h = y << 16;)
  keeps the lo's lsr in the orr and numbers h below the orr result
  (func_020d52e0, a documented dead end until now).
- Batch 1162 (far, 2/4): func_0205691c: buf has to spill in pass 1 but
  lost the spill pick to the hoisted loop-2 dst base, 1045/44 = 23.75
  against 1016/43 = 23.63. Splitting the lifetimes-off r4's loop-1 role
  into its own variable (r4a = r6 << 3) gives buf one more neighbour (the
  dst base does not get it), so buf scores 1045/45 = 23.22 and is picked
  first (checked with simulate() on the matching source). Splitting r4's
  switch-result role instead did not help. A simulate() with costs
  overridden shows such near-tie flips. func_0205691c: a slot swap between
  buf and a spilled parity flag came from a backend-LICM temp: write the
  test inline in the loop ((sp24 & 1) == 0) and make buf an ordinary
  spilled local (no volatile views); a hoisted temp numbers above every
  local, so its spill slot comes last. Entry spill-store order: params
  narrowed to u8, as the only caller (0x020572f4) passes ldrb bytes.
  func_0203f708: a spilled s32 that only ever holds (s16) values, declared
  s16, gets narrow-spill alias edges to the stack-array stores, which
  fixed two store/convert schedules. G3 MMIO as NitroSDK inlines
  (G3_PushMtx/G3_Translate/G3_Scale/G3_PopMtx) evaluates the args before
  the stores. A -1 built from the push's 0 (sub rX,rZero,#1 + mul) is s32
  m1 = -1; tx = tx * m1. A quad's corners are s16 locals x1, y1, x0, y0 in
  that order.
- Batch 1163 (far, 0/4): func_02065780 (75 -> 5): an argument value the
  ROM keeps callee-saved (mov r6,r0 ... mov r2,r6) is coalesced into r2
  unless it crosses a call; opt_lifetimes off plus reusing that variable
  for a later call-crossing role (a switch-table index) fixed it once
  every other multi-web variable was split or merged to the ROM's register
  map (fda reloads split; a last-block selector reusing a call-crossing
  s32 so it lands in a callee-saved register). Post-allocation
  constant-holder CSE: when the ROM has literal mov #1/#0 after calls
  where ours copies from a callee-saved holder (moveq r7,r8), move the
  holder's assignment above the nearest if-diamond: the join ends the
  holder's region (func_02065780 88 -> 32 under lifetimes off).
  Call-argument temps in the wrong scratch registers: give a narrowed
  argument (u8 t = r3;) or a literal argument (s8 zz = 0;, typed as the
  callee's param) a named local as the first statement of the call's
  block; it renumbers the temps and moves their colours (func_02065780 25
  -> 5). func_020d4be0: hold an address passed to and compared after a
  call in its cursor local before the call (o = out).
- Batch 1165 (near, 1/3): Spill-pick lever without code change: a store
  after an if/else (s->f1c = 0) written at the end of both arms re-reads
  the base pointer once per arm (estimatespillcosts L +1 net, 2L+D-C 60 ->
  62) and is tail-merged back to one str; that flipped a
  param-vs-hoisted-constant spill pick (func_02041af8 82 -> 0 once the
  outer-loop LICM gate was open). estimatespillcosts L counts stretches
  between any last-use (K) operand or call, per block; a just-stored field
  reloaded as a call arg (forwarded only post-alloc to mov rX,r0) still
  counts at coloring, while a load-load repeat is CSE'd pre-alloc. Loading
  a value inside both arms instead of before the if adds regions but its
  arg copy then schedules after the constant arg, so head-copy hoisting
  stops after the load. A preheader mov #0 that post-alloc CSE turned into
  a copy of an earlier zero holder is backend-LICM-hoisted (pre-alloc CSE
  vetoes preheaders); a named local assigned in the loop body loses its
  number to the hoisted temp because CSE#2 (0x471adc) propagates the
  loop-live temp into its reads.
- Batch 1164 (far, 1/3): alloca functions: ROM locals at fp+slots reloaded
  at every use are register locals the allocator spilled, not a frame
  struct; write plain locals in reverse slot order, opt_lifetimes off so a
  variable reused by two loops (ij) keeps one web and one slot, and reuse
  the loop counters for values the ROM keeps in the same registers (x/y =
  ij % w, ij / w). func_020c59e4 108 -> 0, also via an unused 4th param as
  the inner counter (numbered below the yy conversion temp), u8 t for a
  byte call result (slot order) and w->arr[w->cnt++] for the ROM's
  mov-copy post-increment. A draft's opt_common_subs off can be what keeps
  G3 texcoord packs in B form: with CSE on, lo-first SDK inlines
  (G3_TexCoord (u16)(s16)(s>>8) | ..., G3_Vtx(s16,s16,s16) with s16
  arguments) give the ROM's A form and size; then give each spilled
  shifted value (y0 << 12) its own named local so the spill pick/slot
  order follows declaration order (func_020a42d0 86 -> 2). To place a
  post-allocation spill store (or another tail-order difference) rerun
  xray.list_schedule on the block's dumped DAG split at each statement
  boundary (a simulated 100-pcode cut) and confirm with one probe compile
  padded at the block start: func_020a42d0's ROM order appears only with
  the cut between the last G3_Vtx's two stores (+9/+10 counted pcodes). A
  constant built twice where the ROM shares it (sub rK,rZero,#K at two
  uses) can be a post-allocation CSE deletion that needs the first
  holder's register to survive, not a source-level sharing
  (func_020508f0).
- Batch 1166 (far, 1/2): func_ov004_02135ca4: a call block one live value
  short of first-schedule pressure mode (14+ live) matched with a one-def
  constant local under propagation off: 's32 z; z = 0;' just before the
  block, read only after the loop as (s16)(z + 1000). It counts as live in
  the first schedule (+1); xray passes shows pass 1 spilling it as
  rematerializable (cost L - D - C = -7: def re-emitted at the use, no
  stack slot). The ROM's 'add r0,r0,#1000' (1000 built from k's zero
  holder) gave it away. The def position sets which blocks see the +1 (kb
  top 12, case start 2). Caveat for review: z's only def is inside the kb
  body, so the C source reads z uninitialised when the kb loop never
  reaches it (Q+0x40/0x44 zero or no active entry); the object always
  passes 1000 like the ROM. A second def breaks the rematerialization
  (init at declaration 69, z = 0 at case start too 51). The first
  schedule's input order is the dumped DAG key order (xray
  Final.blocks[i]['dag'] dict order). A small list scheduler with the
  pressure model (live = live-in + defs still used - finished uses; cost
  16 - (1+e) per ending use + e per new def) reproduced a 30-pcode dump
  exactly. Test +1 live-in or live-out what-ifs in it before editing
  source. Here the ROM order needed +1 live from the second call's
  arguments on. Other func_ov004_02135ca4 fixes: put c1++ in the else arm
  (one cmp drives both predicated arms); reuse the outer x for the loop's
  loaded value so it takes a callee-saved register and the data-address
  literal stays in the loop; read e2 = ent->nodes inside the loop body
  under LI off; declare locals in ROM colour order (e2, ent, q, i, x, j).
  A division the ROM does as a plain _s32_div_f bl matched with the /
  operator inside one named sum, d = g->9a4 - 8 + (s32)((u32)v * 0xd1) /
  g->64 (unsigned wrap kept).
- Batch 1167 (near, 1/4): func_020733c8: entry stack-param loads the ROM
  lifts above the memset args need height 13 in the post-RA entry DAG.
  Narrow params (p6/p7 u8, p10 u16 as the caller loads them) with u8
  callee prototypes alone only get zero-latency sp-WAR edges to the calls;
  declaring the spilled call result irq u8 (func_020a0788 returns a byte)
  makes its word spill store worst-case, so the narrow ArgInit loads get a
  latency-2 WAR memory edge to it. The file declares func_02072804's h and
  k u8 although its matched definition has s8: the ROM passes them
  unextended, so that is intentional. xray's raw dump has a V record (live
  count, limit) before each first-schedule K pick; printing them per cycle
  shows which pick misses pressure mode by one value, and a variant with
  an extra real load/store confirms the target before hunting for a
  trace-free spelling. Observed in func_ov004_02135b34's last block and
  single-block func_020b3684: assignments whose web lies inside one block
  (r4 = 10; s.g = r4, x = i->f4; o->f84 = x) became codegen temps rather
  than joining the variable's vreg, with lifetimes on and off.
- Batch 1170 (far, 2/4): Lifetimes off: a pointer local assigned in the
  join block after an if() (the loop preheader) is lowered as a fresh temp
  and loses the variable's web; set it before the if, or re-set it inside
  the loop (backend LICM hoists the def and keeps the variable's vreg).
  func_0210414c: part-2 table pointers sharing part-1 pointer registers
  (tc 776->778, tw 778->77a) matched this way. Backend LICM hoists in-loop
  re-sets in program order: 'tc = A; z1 = 0; tw = B;' at the top of the
  loop body gave the ROM's tc, zero, tw, 77a preheader order; a named zero
  local set in the loop stays rematerializable (cheapest stall pick, fp)
  and post-RA local CSE still turns it into 'mov fp, r8'. 'if (i > lim -
  1)' with 'lim = (m + 1) / 2' makes IR LI put the sub in its own
  preheader block after 'mov i,#0' (fixes a rank-2-before-rank-4 tie).
  Also: 'i = 0' after the preceding 'if (k & 1) a = b;' (same block as the
  preheader) turned the hoisted zero into the ROM's 'mov rX, r8'; a named
  zero 'z = 0;' re-set in the outer loop test (then 'j = z;') numbered it
  below the hoisted 776 temp, fixing an r0/r1 swap. Pressure-mode first
  schedule (func_020d52e0): writing the MMIO colour store W(0x4000480,
  col) before the vertex's u16 pack statements, not after, frees col first
  in program order, so the zero takes r0 and the ybl spill store stays at
  the block end (23 -> 0).
- Batch 1169 (near, 1/4): func_020a42d0 2 -> 0: the ROM's 100-pcode cut
  fell between the last G3_Vtx's two stores (needed +9 counted pcodes
  before the xy store). A variable reassigned from a bare cast of itself
  as its own statement ('v = X; v = (T)v;', e.g. cc = ...; cc = (u16)cc;)
  is not forwarded: +2 counted copies, deleted before the first schedule,
  no code change. Second defs that are arithmetic (v = v + 1, v & 0xffff,
  v << 3) are forwarded and add 0; a self-assignment v = v is deleted (0).
  In a multi-use variable an extra statement costs its ops + 1 copy (col =
  col & 0xffff: +2). Inline helper bodies are a cheap place to add
  trace-free pcodes per call: G3_TexCoord written 's32 a = s >> 8; a =
  (s16)a; REG = (u32)(u16)a | ((u32)(u16)(s16)(t >> 8) << 16);' adds +6
  over four calls with identical code; u8 for a byte local used in three
  products adds +1 (one extension at the use). The backend CSE merges
  duplicate pcode computations (same input vregs) that IR CSE left apart
  (opt_common_subs off fixture: two (u16)(s16)(x >> 8) give one
  computation), but not equivalent forms with different pcodes ((u32)x >>
  8 vs x >> 8 before an (s16) cast).
- Batch 1168 (near, 2/4): func_0208d128 (matched): the case-0 w-arm needed
  numbering f6 < f4 < y < x < add < fb (found by trying all 720 orders of
  the block's six vregs on xray's pass graph). Spelling: an inline
  initqw(q, s, x, y, z, base, v) whose body does u = base + 0x1e; hh =
  s->fb << 19; the stores; return hh, with s32 u, the f4 argument read
  through ((volatile S *)s)->f4 (otherwise the load is pasted forward into
  u's def), and the u store written twice (q->u = u; *(u16 *)&q->u =
  (u16)u;) so expression propagation cannot paste the add into the strh;
  the duplicate store is removed, and with two different conversions no
  lsl/asr is left (q->u = u twice leaves one). func_020ff458 (matched):
  ldrb j / lsl j,#2 in swapped registers at two sites: opt_common_subs off
  and off = o->b86 << 2; q = &e[o->b86]; *(u16 *)((u8 *)e + off) = v; the
  matching build's dump shows one ldrb per site numbered just above its
  lsl (v95 < v96, v125 < v126) and feeding both the lsl and q's add, so
  the second ldrb was merged before the first schedule. Loop: hv = h2 +
  0x2f8; ...; hv += 0x2800 (one register for both adds). mov rI,#0 before
  the base add: re-set eb = o->e; one = 1; at the loop-test label (c1:)
  instead of before the loop (body-only versions fix the order but the
  hoisted temps colour before i). xray's what-if text predictions drop a
  call's barrier edge whenever our registers also explain it (a WAR on r3
  into the bl) and then let the instruction float past the call. The
  dumped DAGs show every earlier instruction has an edge into a bl even
  with no register conflict (func_0208d128's else arm: lsl r7,fp -> bl).
  For func_0208d128 xray predicted 4 for the ROM colours; keeping those
  edges predicted 0, which the match confirmed.
- Batch 1172 (far-big, 1/1): func_020f0518 154 (+4 bytes) -> 0. The fix
  was to undo the hand-ordered quad statements and write both quad
  builders the natural way: v[0].x, v[0].y, v[0].z = 0 ... v[3].z = 0 with
  literal zeros and no z copies, then the four uv.v[k].x stores after the
  quad. Each FX product is a call to the existing static inline FX_Mul;
  each call adds +1 counted pcode over the FXM macro. a->x[i + 1] / a->y[i
  + 1] and v2c * (i2 + 1) replace the named ni = i + 1, and the IR CSE
  builds a +2 temp before v[2].x. Measured on the final source: block 1
  holds 101 at the end of v[2].x, so the 100-pcode cut falls before the
  4th product's CSE group, which becomes umull+2 mla on the earlier
  (s64)val. The case 2 preheader keeps add r8, sp, #88, and allocation
  takes three coloring passes with pass 2 spilling (frame 388), as in the
  ROM. With FX_Mul but the named ni: 102 at the cut, two passes, frame
  384, score 307. With FX_Mul in both loops but i + 1 only in case 5: 41.
  Checks for structural probes of a big draft, applied before the score:
  frame size, total size, the multiply forms (smull vs umull+mla), hoisted
  bases in each loop preheader, and the number of coloring passes and
  spill slots (xray.py passes/slots). The statement order that matched
  first scored 446, then 307, while the hand-tuned draft sat at 154. This
  block's first schedule ran in pressure mode throughout (xray.py raw V
  records 36-48 live, limit 14). There a pick follows program order unless
  another ready pcode has a strictly lower press key. With the named ni,
  case 5's a+ni*2 add (ni's last use there; case 2 keeps ni live for uv)
  had press 15 and was picked ahead of the pa[4].y load (48). With i + 1
  inline, the load goes first and the 3rd product's smull beats the x[i]
  reload (47 < 48), as in the ROM. To see these picks, print each
  pre-allocation block's K records with candidate names (xray.run() ->
  final.blocks[k]['decisions']).
- Batch 1171 (far, 3/4): A variable's first value loaded and used only in
  its own block stays a separate early temp; put the variable's next
  update below an if so the loaded value crosses a block edge and the load
  writes the variable's own vreg (merged with its later webs under
  lifetimes off). Twins: hi = pb & 0x8000 above the first clamp, pa >>= 5;
  pb >>= 5 below it, one channel variable c, block-local x/y per channel,
  lifetimes+propagation+LI off, locals declared i, pa, pb, c, hi, iw.
  Result-before-operand numbering can be steered: under propagation off,
  separate x = pa & 31 / y = pb & 31 statements number the operands before
  the mla/mul; an inline (e->f4 + v - e->fa) with e->f4 += v numbers the
  sum after the difference (func_020a88d8 cases 2 and 4). A loop bound the
  ROM loads after the counter's mov is a test-inline read hoisted by
  backend LICM under opt_loop_invariants off; a stack param read only in
  the loop test is loaded in that LICM preheader under propagation off, so
  copy it to a local before the loop (m = n) to keep its ldr in the entry
  block. A pointer to a labelled sub-object of a bigger global
  (data_021306d8 = data_02130510 + 0x1c8) aliases as a separate object;
  spelling it (X *)&data_02130510.b1c8 makes its stores same-object with
  the global's stores (store-store edge), which fixed func_020a88d8's last
  block; extern globals at their real size stop worst-case aliasing
  (data_02130174, 0x58).
- Batch 1173 (far, 1/2): func_020d4be0 66 -> 0: the ROM colours a hoisted
  I/O base and a hoisted loop zero between named locals in an 8-clique, so
  both must be objects: opt_propagation off, `vu32 *b = (vu32
  *)0x4000480;` set before the inner loop with the positive-offset stores
  as b[k] (negative-offset addresses kept literal so they stay hoisted
  subs of b), the zero as a declared `z` stored by the loop, declarations
  in ROM colour order (col, o, z, j, b, ...). LICM preheader order: an
  inner-loop-hoisted def leads the preheader's input order, but rank-2
  subs of a pre-loop base still win the first picks unless the block is in
  pressure mode from its first pick; two one-def constant locals (`one =
  1; kk = 0x1000;` before the loop, used at existing constant store/arg)
  raised the preheader's first V record to 14, both spilled
  rematerialisable (xray passes). Put the zero's def in an inner loop's
  test block whose CSE scope reaches no other zero (sb loop `sc_: z =
  0;`): in the do-while body it made j = 0 a copy of z, in the eb_ test
  block it replaced the END store's mov #0. A post-RA order forced by
  register reuse (add r0 / ldr r0 after stores of r0) comes from
  first-schedule interference: in a pressure-mode block a load is picked
  only when no store/ALU op is ready, so give the waiting cycles another
  load (sc = e->h24 moved next to sc2 = e->h26) to keep the later e->p28
  load behind the add.
- Batch 1174 (far, 1/2): func_02072ffc matched: the void draft returns s32
  (both callers use the count): return 0 at the early exit keeps the
  shared *p6/*p5 zero in r0 through the exit arm (exit temps r1/r2) and
  puts pg's entry spill store first; return n at the end. func_02072ffc's
  spill set came from loop shapes, not byte spill costs: buf as an integer
  with *(s32 *)(buf + 4 + i * 0x2c) gives the hoisted base + mul +
  [base,off] load (pointer spellings give mla); (u8 *)buf + off + 8
  escapes the int-add CSE with e (addeq in the arm); reading f0 above the
  b10 test put pg in the spilled set (143 -> 94). Under opt_lifetimes off
  one counter variable for all four loops became one vreg (r1 in every
  loop) once the second block got its own byte locals; a named off = i *
  0x2c declared before e fixed e/off; then search.py found s8 t25 (u8
  scores 14; safe: its only use is the strb) and m.fe = k moved after m.d
  (beside m.fc: 2).
- Batch 1175 (far-big, 0/1): An index shift the ROM shares between `ldrsh
  [base, rI]` and an unfolded `add rA, base, rI` comes from a named offset
  (`o = idx * 4;`) defined in an earlier 100-pcode cut block than both
  reads: codegen folds a same-block shift def into an add operand but not
  a cross-block one; place the def late in the first block so its temp
  numbers after the setup temps (it then took scratch r1 like the ROM). A
  pointer `e = (T8 *)((u8 *)base + 0x8000) + mi` read as e->x gives the
  ROM's `[base, mi<<3]` x loads plus `[e, #2]` y loads and numbers e
  before base (fixed a base/pointer register swap that b[mi].x indexing
  gave); `i = c ? K : 0` under lifetimes off merges i into the ?: temp's
  low vreg, if/else keeps i's own number so declaration order sets it. Two
  writes of one ROM register in a post-allocation block give a
  pre-allocation order (the later write's value was born after the earlier
  one's last use); listing those chains is a quick test of which
  statements share a cut block before searching orders.
- Batch 1176 (near, 2/4): func_020b3684 matched from a first-schedule pick
  one live value short of pressure mode: write the statements in the ROM's
  memory order (f84, f80, zeros, f88), then chain the zero stores in pairs
  (o->fa2 = o->fa8 = 0; o->fa4 = o->fa6 = 0;). Each pair's chain value is
  a copy pcode, deleted before the final code, that the first schedule
  counts as live, so live reaches 14 (press=1) where mov r1,r0 is picked;
  one four-store chain in the same order scored 30. Judge such variants by
  the V/K picks: the plain ROM order scored 19. func_02065780: the if/else
  selector 'if (f & 2) sel = A; else sel = B;' under lifetimes off merged
  sel into a low @N select temp coloured last. The ne-first 'switch (f &
  2) { default: sel = A; break; case 0: sel = B; }' keeps sel a named
  local (xray: v33 sel, r5), and its declaration after zz gives it the ROM
  register (t = r3 also moved after the selector). Observed in
  func_020aa33c: PCode+0x1c in xray raw's final I records is the
  instruction's alias pointer. In-bounds direct accesses of one complete
  global share a whole-object pointer, accesses with 2*off+width > size
  share the worst-case pointer, and incomplete arrays share a whole
  pointer and never get the worst-case one. Two offset-0 accesses straight
  after a fresh pool load (0x190, 0x41c) had their own pointers. Comparing
  the pointers per instruction shows which accesses can have cross-object
  memory edges.
- Batch 1177 (near, 1/4): func_020eaafc (13 -> 0): loop bases numbered in
  volatile-access order where the ROM needs another order. Drop volatile
  and make same-object rows may-alias: store-row0 -> load-row1 dependences
  give the ROM's paired ld/st schedule, while statements in base order
  give the hoisted bases' numbers (904 < 930 < 95c < 988). Row 1 as `((u16
  *)((u8 *)A + 0x2c))[i]` stays an atomic pooled base, while `A[1][i]` and
  `(A + 22)[i]` fold to [base+i*2,#0x2c]. Call arguments must be `A + 22`
  (pooled) to share that pool word; the cast form is ldr+add there.
  Several arrays always used as a pair (func_020eaaa8 picks 904/930 or
  95c/988 by a flag) can be one object with two rows. May-alias within an
  object is a scheduling lever with no code change. An address-taken stack
  struct can hold a spilled value plus the address-taken locals beside it
  in slot order. It reproduced the ROM's colours and slots where the
  allocator's own spill tie went the wrong way (func_ov003_0213d528,
  func_ov011_021376b0). It changes the first schedule, though: a memory
  load has latency, and store chains raise heights, so check the block's
  first-schedule picks. Two-def tricks to raise a spill cost (base = f140;
  base = &base[b1]; q = &l10; pl10 = q) are merged before allocation (D
  stays 1).
- Batch 1178 (near, 1/4): search.py --modes roles found the key step on a
  register-swap draft no other mode had moved (func_020f28a0 30 -> 6 in 40
  s): it puts a loop counter on a dead parameter; try it on any draft
  whose swap involves a param coloured before a local. A dead s32 param
  can carry a value of another type through casts (flag = (s32)buf.ids;
  ((u16 *)flag)[k]): the param's vreg gains that role's interference,
  reaches the sweep of another param and, numbered above it, is coloured
  first (func_020f28a0 matched). An unused trailing stack param (never
  read) used as a local gets a param vreg number (below every @N web),
  with no code. A first-schedule pressure-mode tie between an address base
  add and an index product follows program order: a named off = i * K
  declared before the base pointer (index read as (T *)((u8 *)base + off))
  put the product first and removed a dead-store workaround (func_02035660
  3 -> 1).
- Batch 1181 (far, 1/2): func_ov004_02135b34 matched by simulating its
  last block end to end offline and annealing the statement order: first
  schedule with pressure mode as mwccarm-optimization-level.md describes
  (live = live-in plus uses counters, cost 16-(1+e) per ending use +e per
  def still used, input order = codegen order; reproduced the dumped first
  schedules of three variants), interference rebuilt for the block's vregs
  from xray's pass dump (matched the dump), xray.simulate with temps
  renumbered in creation order, then list_schedule with the rendered
  registers; the order it found compiled to MATCH on the first try.
  Scripts (scratch, not durable): /private/tmp/claude-501/-Users-jocole-mi
  sc-repos-ffta2-decomp/eed85ce1-375b-4f64-9de0-05a9050f59f9/scratchpad/b1
  181/ b1181_fs.py, b1181_model.py, b1181_search.py, b1181_post.py. Before
  chasing a scheduling diff after a post-RA reschedule, rebuild that
  block's post-RA DAG with the ROM's registers (keep dumped edges except
  our anti/output ones; separate spill slots do not alias) and
  list_schedule the ROM order itself: the ties left are the only
  program-order constraints, everything else is the allocation (ov003: 3
  ties, 5 value colours). xray's resched line 'the ROM's order is our
  first schedule's' only checks the first pre-RA block overlapping a
  post-RA block; when an if-converted diamond merged a later block into it
  (ov004's last block), check each pre-RA block's order separately.
- Batch 1182 (near, 2/2): func_02035660 (1 -> 0): one of two equal head
  copies hoisted above a plain cmp #0; beq (the S1 single-case switch
  always gives bne). The lever is the def of the zero both copies come
  from, k = 0;, at the head of each arm of a plain if/else: r5 = k; r6 =
  r5; and r5 = 0; r6 = 0; both match, an extra k = 0 in the parent changes
  nothing, and without it the if/else hoists both copies. Dump of the
  match: at the arm's first schedule mov k,#0 heads the block (height 4
  over the copies' 3), head-copy call 1 (0x502ee0) moves it into the
  parent (logged), the first copy is in the parent and the second in both
  arms in the final code (call 2, inferred). This closes the 'no shape
  gives beq' residual in research/mwccarm-optimization-level.md (Head
  copies of an if/else). func_ov011_021376b0 (9 -> 0; can leave the
  guide's Still open list): an exact spill tie between the param (2L+D-C =
  6, L 4) and the hoisted &l10 lda (L-D-C = 6), both degree 15, spilled
  the higher vreg (the address). Fix: self as a plain register param (no
  stack struct), and under propagation off a one-def s32 z = 0 stored as
  tab->h0 = z and reused as the loop-2 init k = z;. z is still live after
  the strh, so the strh no longer ends a reload region of the param (L 4
  -> 3, cost 4, spilled first); z, live through the loop, is the cheapest
  pick and spills as remat (no code, no slot); insertspillcode still
  reloads before each read, so the 4 reloads match. l8/l10 stay one
  12-byte struct (separate locals scored 2, slot order). Spill ties: print
  every candidate's L, D, C and current degree at each spill pick. A copy
  of a param into another local does not raise C (it is forwarded before
  allocation, even under propagation off); a value kept live across the
  store that ends a reload region lowers L by one.
- Batch 1179 (far, 1/3): func_02026fa0 matched from its siblings'
  statement order: a block rescheduled after allocation hides the source
  order (final order identical, registers off), so copy the order of
  matched siblings storing the same globals (func_02027cec/func_02027b58)
  before any pressure/numbering analysis. A param that the ROM colours
  like a local (numbered among the locals) can be a local copy made at the
  top (b = out); the copy merges back into the param in the generic
  coalescing scan unless the param is reassigned while the copy is live by
  a def that survives: a copy of another param passed as the next call's
  argument (`out = a; f(out, ..)`), or a value whose single use sits in a
  later flowgraph node (before a call's ?: argument). The param then
  merges into its incoming register (one mov). Same-node defs, call
  results, ?:/if-else results and conversions are forwarded or pasted
  (probe: remove the ?: and the copy merges again). An uninitialised read
  of the copy (live at entry) also keeps it separate (fixture), but
  changes code.
- Batch 1180 (far, 1/2): func_020508f0 (149 -> MATCH): opt_propagation off
  plus the SDK inline G3_TexImageParam (args assigned right to left) gave
  the ROM's load order (138); search type mode put Vtx-only values in
  s16/u16 (c, yb s16; u, ya u16), which removed the callee-saved 8-clique
  stall and shared the -2<<16 constant (14, +16 bytes); by hand: s16 u
  with self-casts restoring the cut (9), a separate s16 yy for the first
  quad-2 value (exact size, 6) and an s32 yt so yb = yt - h stays full
  width (2); under propagation off a bare self-cast adds +1 counted pcode,
  and five put the 100-pcode cut before the second G3_Begin(1) (measured),
  fixing the last orr/str swap. Vet search narrowings: it also proposed u8
  for a quotient that can exceed 255. Schedule-only diffs: map the ROM's
  registers onto our vregs by value identity, check that each ROM
  register's values have disjoint live ranges in our first schedule, then
  rerun xray.list_schedule on the post-RA block with register edges
  rebuilt from the ROM's registers; if it reproduces the ROM order, only
  colouring is left (func_020866b4: t->out[j] at the store and dg/db
  statements made all three loops compatible). A post-RA pick decided by
  'uncovers' through a WAR with a following statement's reuse of the
  register inside our block (str r9 before mov r9,#1) can mean the ROM's
  block ended earlier: move the 100-pcode cut one statement earlier
  (func_020508f0). One read-only git status was run by mistake in this
  batch.
- Batch 1183 (near, 1/2): A dead store at a join under #pragma
  opt_dead_assignments off (i = idx; after an if/else-if whose arms each
  run a loop on idx) survives to lifetime splitting and joins the webs
  that reach it into one vreg; the backend deletes it before allocation,
  no code. func_ov003_0213be28: two exclusive loops' index then had the
  union's degree (sweep 3) and the object's number, coloured right after
  the flag (flag in its own local declared before idx); route paths that
  never assign idx past the dead read with goto so every read is defined.
  'v = X; v = (T)v;' blocks forwarding of X into the next statement, so it
  splits a statement at a 100-pcode cut like an enum temp, with a plain
  s32 (func_020e91e8 c2B channel).
- Batch 1184 (near, 0/2): Spill-pick ties: a value whose live range lies
  inside the other's never has the higher degree, so only cost can flip
  the pick; recompute L/D/C per block from the dump to see which reads
  cost a run before trying spellings. Recipe (34) needs two reads of the
  value in one block split by another value's last use; if each read is
  alone in its block (block-start runs) keeping a value live cannot lower
  L. func_ov009_0213456c: the natural struct spelling reproduces the ROM's
  h1c address form and the mul shared across calls, but is unconfirmed as
  the source; what is left is the pass-1 colouring order of the copy
  cursors.
- Batch 1185 (near, 0/2): For an if-converted block that is rescheduled
  after allocation, replay xray.list_schedule over the dumped post-RA DAG
  with a permuted input order. An edge stays valid when the moved
  instruction shares no register with the ones it crosses. The replay
  shows which first-schedule order the ROM needs before any source edit
  (func_02045218: a def placed before call 1's ?: can never reach the
  ROM's order). Under opt_lifetimes off with propagation off, t = f(a); if
  (t < f(b)) keeps the call result in an anonymous temp, not in t's vreg.
  A self-copy, goto label, another holder variable or a named temp for the
  second call do not change that, so t's colour web cannot absorb it. A
  param reassigned to keep a copy apart (out = a style) is coalesced to
  its physical register before the first schedule. Its uses are then not
  credited as last uses in pressure-mode costs (17, not 15), which can
  flip pressure picks in the block that reads it.
- Batch 1187 (near, 0/2): Store/epilogue order: a global store gets a
  memory edge to the epilogue pop (worst_case_ptr alias) only if its
  Object is a WCP member. A non-const global joins on any make_alias; a
  const object stays out unless a compound op (+=, ++) on it is compiled
  (seen in mini tests; the cause is inferred). One cause of `add sp`
  before a function's last global `str` is a store Object outside WCP.
  Another is a latency-0 WAR on a callee-saved base (func_0209ab40). const
  on an object the function writes is a probe only, never a registrable
  declaration. Alias offsets: each pool-load def keeps the offset of the
  access it was created for. A use's alias offset is that retained offset
  plus its own immediate, checked against the declared size. Which def
  reaches a use decides whether a far field's large offset applies: in
  func_020aa33c the entry's 0x864 def does not reach case 5. A private
  observer hooking 0x559450/0x5597e0/0x591b00/0x591bf0 and the scheduler's
  0x559ba0 calls (scratchpad b1187/obs) prints every alias and overlap
  decision; its object is identical to stock. Pressure-mode first schedule
  (b1181 cost model): cost = 16 - (1+e) per operand at its last use + e
  per new value. An instruction that is its source's last use (15) beats a
  smull (15+e). Model prediction: to keep it late, the source must stay
  live past it within the block. Process: one read-only git status was run
  by mistake in this batch (no changes made).
- Batch 1189 (near, 1/1): func_020866b4 (32 -> MATCH): in all three APPLY
  loops only the red extract (p & 0x1f) and the red product were in each
  other's registers. Simulating a renumber on xray's graph (b1186's
  harness, xray.simulate(number=...)) showed that numbering the extract
  just after the product gives the ROM's colours in all three loops, and
  the post-allocation reschedule under those registers was already the
  ROM's order. Fix: each channel's extract in its own once-read u8 (xr,
  xg, xb), the delta named and on the left: xr = p & 0x1f; dr = (cnt *
  t->r[j]) >> 12; r8 = dr + xr;. Expression propagation folds 'x = E' into
  its use only when x is read once after it in the same basic block; a
  clamp test ending the block is a read. Observed: with 'r8 = p & 0x1f; r8
  = r8 + d; if (r8 > 0x1f)' the red extract stays a statement, numbered
  where it is written, while g8/b8, tested in later blocks, fold into
  their sums; testing g8 first moved the kept statement to green
  (control). Sum into a different variable to fold it. Read from the PPC
  source only (extern/ref/mweppc/src/optimizer/IroPropagate.c, ARM
  IRO_ExpressionPropagation 0x568650; not tested on ARM): the count is
  useCount == 1, reads after a redefinition count too, and the definition
  must reach no read in another block. Observed in the first schedule
  (b1189_fs.py): a folded u8 extract keeps its conversion as a rank-0 copy
  pcode right after the 'and #31' (deleted by coalescing before
  colouring), so the extract has height 7 like the other channels' and
  wins their tie on program order. 'r8 = dr + (p & 0x1f)' has no copy:
  height 6, picked 14 cycles later, numbering right but first-schedule
  conflicts (136). 'r8 = dr + xr' with u8 xr, or '(u8)(p & 0x1f)' inline,
  matched. The product written inline on the left ('(cnt * r[j] >> 12) +
  xr') scores 25, the extract numbered first again (observed; by the
  guide's operand-cost rule the parser moves the cheaper operand left
  before propagation); a named delta keeps its side. Scratch:
  /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1189/
  (b1189_notes.md; b1189_try.py TAG FILE prints score, b1186's per-loop
  value/colour analysis and each loop's values in vreg order; b1189_fs.py
  SRC [LOOP] [-c] prints the first schedule's picks with keys and
  candidates).
- Batch 1191 (near, 1/1): func_020e91e8 (16 -> 0), region 1: `#pragma
  opt_dead_code off` was the cause. Observed with a private xray hook that
  prints each block's loop weight (u32 at block +0x24): under it the outer
  `while (node)` loop and the first r4 loop had weight 1 (only inner loops
  8/64); in toy tests under it some loops lose their count (an outer
  no-condition `for` around another one, a `while` around a `for` whose
  body ends in `break`) and others keep it (plain nested while/for), so
  its effect on weights is per shape. That left the loop unrotated and the
  stack params in memory (which is why search kept it) but priced every
  spill cost at weight 1, where copies (C, unweighted) cancel reads: d
  cost 2 against the lv conversion temp's 5, so d spilled and the temp
  took fp; the draft's `pc` load before the pf8 calls only papered over
  it. Re-running xray.simulate with the outer loop's blocks at weight 8
  (costs recomputed by a re-implementation of 0x592340 that reproduced 999
  of 999 nodes) predicted the ROM's pick before any source edit (temp 40,
  d 51). The ROM is the stale-depth form of 'Pass 2 restores loop depths'
  (mwccarm-optimization-level.md): CountUsage sees depth 0 (lv, cb, a204,
  a208, a20c weigh 3 < 4 and stay in memory, only t gets the entry ldr/str
  pair) while backend block weights are correct. Spelling:
  `opt_rotateloops off` + `opt_optimizecontrolflow off` in place of
  `opt_dead_code off` (the pass-2 depth recompute is gated on that option;
  observed on the final source: entry block 7 pcodes, outer loop weight 8,
  r4 loops 64, palette loop 64). Equivalent, also 0: `opt_rotateloops off`
  plus a never-true self-test `k0 = node->k; if (k0 != node->k) k0 = 0;`.
  `opt_propagation off` (353) and `optimization_level 3` (292) give the
  same param shape but not the code. With the weights right, the natural
  `pc = r5->h24` after pf8 and `float tt` declared after `K *r6` (xray
  what-if: tt numbered just below r6) left only region 2. Region 2 (asr
  r0,r0,#10 before c2G's add/str): the ROM's 100-pcode cut is between
  c2G's product and its accumulate, not before c2B. Block B then starts
  with `add c2G` and c2B's chain, and the post-allocation reschedule puts
  the asr in the c2G reload's latency gap (ldr; asr; add; str). The asr
  cannot be at the end of block A: 55 values are live there (e = 41), so
  an in-place shift costs 16 and any shift whose source dies 15, both
  below a smull's 15+e. Spelling: a full-range enum temp on two channels,
  `tq = fxm(..); c2R += tq; tq = fxm(..); c2G += tq;`: the enum blocks
  forwarding (two lowerings per channel, +1 trace-free pcode each), counts
  82 -> 90 -> 92 -> 101, cut before `c2G += tq`. Tools left in
  /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1191/
  (README.txt there): xray/hook.c with the block-weight record,
  b1191_wraw.py (weights of any variant), b1191_cost.py (L/D/C estimator),
  b1191_h2.py (weight what-if + simulate), b1191_sim.py (traced spill
  picks), b1191_low.py (pcode count per statement lowering). Worth turning
  into xray subcommands: a wrong loop weight is invisible in `xray.py
  passes` (costs look plausible) and only shows as a spill pick no
  numbering fixes. Only one other source carries `opt_dead_code off`
  (src/main/func_02032f64.c, matched); none of the 8 open drafts does.
- Batch 1188 (near, 1/1): func_ov003_021352f4 (27 -> 0): the draft's
  opt_propagation off was wrong. Dropping it and writing the setup in
  plain source order (x1, y1, x0 = g->ec, y0 = g->f0, deltas written with
  the x0/y0 locals, the two 0x80/0x4a terms, q0, q0->f4 = tbl[idx].x <<
  12, q0->f8 = tbl[idx].y << 12; no named idx*4 offset, no tbl_x local, no
  volatile reload in the k loop) matched with only opt_strength_reduction
  off + opt_lifetimes off (both still needed). Under propagation off every
  named temp costs copy pcodes, so the 100-pcode cut fell 4 statements
  early; with it on the cut lands between the two tbl stores, which puts
  the idx<<2 def and the y add in different blocks (the ROM's unfolded
  add) with no hand-named offset. Method that found it, reusable for a
  block rescheduled after allocation: (1) build the post-RA DAG from the
  ROM's own instructions (register RAW/WAW with producer latency, WAR 0,
  memory load->later stores / store->later loads and stores, calls as
  fences, first edge kept) and replay the ROM order through the list
  scheduler; with zero key violations the order is forced by the registers
  and only the tied picks constrain the pre-RA order, so the target is the
  colouring. (2) Read the ROM's register reuse chains as a partial order
  on the pre-RA order (a later value in a register was born after the
  earlier one's last use; a temp in rN had r0..rN-1 blocked by values live
  across it). (3) Run candidate statement orders and cut positions through
  a first-schedule model with pressure costs and check that partial order
  before editing source. The draft's own input order gave 6 violations in
  the model (which reproduced the draft's dumped pre-RA order exactly),
  the plain statement order with the cut after the first tbl store gave 0,
  and the compiler then produced exactly the modelled pre-RA order (xray
  dump) and a MATCH. Scripts and notes: build/research/scratch-1188/
  (b1188_dag.py, b1188_fs.py, b1188_hyp.py, b1188_rominv.py,
  b1188_view.py; validated on the 27 draft, v/b1188_base27.c). With
  propagation on, a local that holds a load which a later expression loads
  again (ex0 = g->ec; a7 = ... - g->ec) is replaced by a low-numbered CSE
  temp (@N): wrong spill set and registers (63). Write the later
  expression with the local (a7 = ... - ex0) so the local keeps its own
  vreg (0). In a pressure-mode first schedule a load that ends no value
  (cost 16+e) is still picked early when it is the only ready node in the
  one-cycle latency gap after a pointer load: here tbl[idx].x right after
  the global pointer load, ahead of the fields read through it. Its index
  shift (last in the input) had already been picked in an earlier gap, at
  cycle 26, before pressure mode began (observed in the dump). A draft
  stuck after long order searches under opt_propagation off: check
  `xray.py counts` for the cut and try the plain statement order with
  propagation on before more searching; the search cannot move a cut by 4
  statements.
- Batch 1192 (near, 1/1): func_ov003_0213d528 (9 -> 0, 0x84c, registered).
  Disclosure for the integrator: the match uses the guide's pressure-mode
  lever with SIX one-def rematerialisable locals, not one. Source: named
  `none` with `cur = -1; none = cur; prev = 1; g->b8391 = prev;` after
  loop 2 and the reset `cur = none`; plus `p3e = &data_0213143e; p3d =
  &data_0213143d; pfl = &fl; pout = &out; k6 = 6; k10 = 10;` assigned just
  before `cur = g->f8364` and each used once in the main loop (`*p3e > 0
  || *p3d > 0`, be28(.., pfl, .., pout, ..), 2fc0(k6), 2fc0(k10)). All six
  are assigned unconditionally before every read, every value fits its
  type, no load or store moves; pass 1 spills them as rematerialisable (no
  code, no slot). `#pragma opt_common_subs off` was not needed and is
  dropped (the other four inherited pragmas are: every other subset of the
  five, also with rotateloops/optimizecontrolflow off, scores 2 or more).
  Cause (observed with xray dumps; scripts in
  build/research/scratch-1192/): the final colouring pass has one spill
  pick among the 8-clique {self0, idx, base, cur, e, i, keys, pool base},
  all degree 15: base costs 65 (L32 D1 C0). With the literal `cur = -1` in
  the loop (batch-1150 spelling, exact code, 38) cur costs 67: the in-loop
  -1 is an `mvn`, which the cheap-constant preheader veto (0x502050: only
  mov-encodable immediates) does not cover, so pre-RA local CSE turns its
  hoisted def into a copy of cur; that copy is spilled and its store `str
  cur,[sp,#28]` sits in the backend LICM preheader block, always a new
  block of weight 1 (0x505960), so cur gets L 25. Cost what-if: base >= 67
  or cur in (49, 65] gives 0 vregs off. With a named `none = cur` the
  store is in the same block as `mvn cur`, and L stays 24 (65 = 65, tie to
  the higher vreg, cur, declared before base) only if no last-use operand
  sits between the mvn and the copy in that block's first schedule. In
  normal mode the copy is a DAG leaf (height 1) and always lands after
  `add r1,g,#0x8000` (last use of g) or after prev's spill store: L 25,
  base picked (49). In pressure mode (live >= 14) picks follow program
  order: the block has 6 live-in values, so 6 more values live across it
  give V 12,13,14 and pressure from cycle 2: ldr =data; mvn cur; mov
  none,cur; mov prev,#1; ldr g; add; strb. The post-allocation reschedule
  then gives the ROM order from DAG heights. Inferred: the original also
  had at least 12 values live into that block. Measured limits of the
  spelling: 6, 7, 8 or 9 such locals match; 5 scores 14 (mov prev lands
  after ldr g, no prev reload) and 4 scores 50. None may equal 1 or -1 (a
  live holder of 1 makes `prev = 1` a CSE copy of it: 16). A u16 store
  needs a u16 holder (`s32 k400` for `fl = k400` made a
  non-rematerialisable conversion temp and an extra slot: 34). Placement:
  anywhere from just before `func_ov003_02139e78(self, 0xc, i)` to loop
  2's test block is 0; before `self->cb(2)` 2..26 and at the function top
  6..9 (earlier blocks' first schedules enter pressure mode). Statement
  order in the block must be cur, none, prev, store (prev first builds -1
  as `sub` from the 1 holder). Block weights (the integrator's question),
  dumped directly with the batch-1191 `bw` hook in a private xray build
  (b1192_weights.py): search loop 8, loop 1 8, loop 2 8, main loop 8,
  everything else 1, LICM preheader 1; cur = b21(w1 def) b24(w8 use)
  b25(w1 def) b26(w1 use) b33(w8 def) b37(w8 use) b47(w8 use) b48(w8 def);
  base = b5(w1 def) + 4 reads at w8. They are the natural-loop depths, so
  the 65-vs-67 tie was not a mispriced weight. With weights W (main loop)
  and W2 (loop 2) cur <= base needs W2 + 1 <= W. Under `opt_dead_code off`
  the main loop drops to weight 1 (loop 2 stays 8: 124), and an
  unreachable `goto b2;` into loop 2's body then drops loop 2 to 1 as
  well: in IRO's dominator pass (0x54a3c0) a predecessor-less node gets
  dom = {itself}, so every node reached through a node with such a
  predecessor loses its dominators and a loop whose latch is reached that
  way is not detected (0x54ded0). This explains batch 1191's lost weights:
  with dead code kept, the unreachable fall-out after a `goto`/`break`
  that ends a switch or if body is such a node. With dead code removal on,
  the unreachable goto changes nothing. Negative results worth keeping:
  (a) all 89 boolean optimizer pragmas (on and off) over the
  literal-in-loop spelling: 38 everywhere except opt_optimizecontrolflow
  off 40, dont_inline on 44, optimize_for_size 66, opt_dead_code off 124,
  opt_returnloopdepthinstatementvalue on 131, opt_repositioncode on 192;
  all 32 subsets of the five inherited pragmas, each with
  rotateloops/optimizecontrolflow off: 38 at best; (b)
  `opt_returnloopdepthinstatementvalue` (option +0x22f, byte 0x63d711)
  makes 0x5483d0 return the raw loop depth as the statement weight (0
  outside loops) instead of 8^depth: an undocumented lever on every spill
  cost; (c) a block's weight is that of the statement that emits its first
  pcode (0x4ffc90 sets it only while the block is empty; labels do not);
  (d) tail merge (0x502a40) needs a strict diamond with equal weights and
  stops at calls, head merge (0x502ee0) moves instructions before the
  parent's branch, duplicated switch arms are not merged: none can hide a
  read of a value whose every read feeds a call argument; (e) block
  merging (0x502290) runs once before the loop passes and again only after
  allocation, so a preheader is never merged before colouring.
- Batch 1195 (near, 0/1): mwccarm addresses a variable that the
  translation unit defines with an initialiser (static or not, `= 0` too)
  as section base + offset: one pool word for the TU's .bss or .data and a
  per-variable displacement, with backend CSE sharing the base across
  variables. Uninitialised definitions and externs use their own symbol,
  and `&var` passed as a value uses the variable's symbol even then.
  Signatures in the ROM: one base word used by many functions with small
  offsets, offsets reached by one function only (its function-scope
  statics, in function address order), and the same address twice in one
  pool (base word plus &var word). func_020aa33c and the matched
  func_020ab6e8 both have 0x0211d2ac twice; func_020ab6e8 spells the
  second word `data_0211d2b4 - 8` (the guide's 'Literal pool entries'
  cites func_020ab68c for it, whose pool has no such word). Alias
  consequence, which extern struct views cannot reproduce: each access
  keeps its own variable's whole-object alias, and a base register created
  for another variable turns it into the worst-case alias (alias union
  0x559600 adds both objects to worst_case_ptr). Function-scope statics
  start outside worst_case_ptr (they join worst_case_func), so a store to
  one has no memory edge to the epilogue pop and `add sp` is scheduled
  before it; a union puts it back in. Check for this before modelling
  aliases when a draft's remaining diffs are store/load order between two
  globals reached through one base register, or `add sp` before the last
  global store of a block, and the base word is shared by many functions.
  Section layout of such definitions (model in /Users/jocole/misc-repos/ff
  ta2-decomp/build/research/scratch-1195/b1195_laysim.py, 22 of 22
  probes): those seen before the first generated function are kept
  last-in-first-out and sorted by ascending size with MSL qsort (a
  heapsort, unstable); once a function has been generated every
  definition, file-level or function-scope static, is allocated at once in
  source order. The ROM's two blocks are in forward order. `match.py
  check` prints MATCH for a source that defines its own data: a pool word
  relocating to the object's own .bss/.data section symbol is only
  compared when the ROM has no relocation there. /Users/jocole/misc-repos/
  ffta2-decomp/build/research/scratch-1195/v/b1195_tu2.c is such a file;
  it must not be registered or ingested as a match. Tools left in
  /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1195/
  (README.txt): b1195_cmp.py (function against the ROM tolerating another
  data layout, with the displacement map), b1195_scan2.py (CFG-aware ROM
  scan: which function reaches which offset of a base word),
  obs/b1195_run.py (b1187's alias observer; the b1187 runner resolved the
  source path after importing match.py, which changes the working
  directory, so resolve it first).
- Batch 1194 (near, 1/1): func_ov009_0213456c is an sp1p6 build: the
  natural struct spelling is a strict MATCH under MWCC=2.0/sp1p6 and 44
  under sp1p5, while the hand-tuned draft scored 10 under every version. A
  version sweep run only on a draft tuned to sp1p5 can miss this: retry
  MWCC=2.0/sp1p6 on the NATURAL spelling of the other open drafts,
  especially spill-pick problems. When all 14 registers are live in a
  block the first spill pick is coloured last: replay simplify with the
  stuck candidates' cost/degree (scratch-1194/b1194_picks.py) to see which
  value the ROM must have picked first before any spelling work. Here it
  had to be the struct-copy store cursor; sp1p5 prices it 8 (L3), the
  guarded sp1p6 observer reports L1, cost 4. ROM-wide, inline struct
  copies with both cursors in ip/lr are src=lr,dst=ip in 9 of 13 (the dst
  cursor is numbered one above the src cursor and coloured first);
  src=ip,dst=lr occurs where the cursors are spill picks (func_02077520,
  xrayed) or, read from the asm only, where the src is the param's
  register (func_020c0064).
- Batch 1193 (near, 1/1): func_02045218 (6 -> MATCH, registered with
  match.py add, stock sp1p5). Start state: src held the batch-1185 draft
  (schedule right, x r7 / abs(dx) call temp sl swapped;
  build/reports/1185.json), not the 1179 draft the brief and the attempts
  row describe. Final source: x reused for the func_020428e0 result, out's
  and y's values copied into locals through a 64-bit temp (s64 q; q =
  (s32)out; b = (s32)q; q = y; yy = (s32)q;), locals declared dx, dy, b,
  t, yy, n, pragmas only opt_common_subs off + opt_lifetimes off. Dropped:
  opt_propagation off, opt_loop_invariants off, the 'b = out; out = a'
  param-reassign trick, the separate ang local. Every copy is exact (s32
  -> s64 -> s32), no narrowing added, x and q are assigned before each
  read. Lesson, copy of a register param into a local (observed): a plain
  'yy = y' merges back into the param's vreg in the first coalescer scan,
  so the value is numbered and coloured as a param (here y before n in the
  last ascending sweep: n r8 / y r9 swapped, score 16, b1193_P0). Copied
  through a 64-bit temp (s64 q; q = y; yy = (s32)q;) the local keeps its
  own vreg and its declaration-order number, and the param vreg merges
  into the incoming register in the later scan (xray unions 19->3, 16->0),
  so the entry code is unchanged (mov r8, r3). Inferred, not traced: the
  paired 64-bit vreg is what the first scan does not merge. It replaces
  the param-reassign tricks (out = a; y = yy << 24) with no code and no
  schedule change. Other spellings that also matched: (s32)(((s64)y << 32)
  >> 32), (u64)(u32)y << 32 then >> 32, and an s64 'xy' parameter for x/y
  (a pun, not used). Lesson, the x / call-temp swap (observed): 't =
  f(dx); if (t < f(dy))' always leaves f(dx) in an anonymous call temp
  (cost 2, the first stall pick, coloured last). With x reused for the
  later call result (x = func_020428e0(h, cell)) the node x interferes
  with t, cannot take r7, and the temp gets r7 by itself; the 1185 draft's
  separate ang local removed that interference and caused the swap.
  Question a helper local that splits a reused param: the reuse can be
  what the ROM's colours need. Backend facts read in
  build/research/ghidra/mwccarm.c against the PPC reference and checked by
  experiment (b1193_notes.md has the experiments): local CSE 0x505100 is
  ValueNumbering.c over extended basic blocks (a block with two
  predecessors resets the state; a 100-pcode cut's successor does not).
  Its copy forwarding (0x504d50, 0x5041d0) rewrites a read of v to v's
  copy root when the root is a virtual register with the same value
  number, so an assignment 'v = E' read in the same extended block is read
  from E's temp and 'mov v,temp' dies in 0x509d00 before the first
  coalescer scan; a read in a join block keeps it (union temp->v). A copy
  from r0 records root 0 = none (call results root at their first virtual
  temp); a copy of a param still in r1-r3 roots at that physical register
  and is never forwarded, which is why 'out = a; f(out, ..)' at the top of
  a function survives. Equal first instructions of both arms of a diamond
  are hoisted into the parent after allocation (0x502ee0, one instruction
  per diamond; an arm whose value is a copy schedules the copy first, rank
  0): a def written at the head of both ?: arms becomes one unconditional
  instruction (b1193_T2). A dummy 'if (c) { dead store }' before the real
  if (opt_dead_assignments off) makes the next block a join but leaves a
  duplicate cmp: empty-arm removal 0x5028a0 and block merge 0x502290 run
  before predecessor redundancy 0x502b70 (b1193_H2, score 1). sp1p6 check
  asked mid-batch: nothing matches under MWCC=2.0/sp1p6. Registered draft
  52 (0 under sp1p5); natural spellings (plain params, no pragmas, no
  copies; b1193_nat1..nat4 in the scratch directory, nat2 copied)
  135/41/50/53 under sp1p6 and 135/67/70/73 under sp1p5; tricks removed
  one at a time 52-58. No compiler override is needed. Files:
  /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1193/
  (b1193_notes.md, b1193_FL_final_MATCH.c = src, b1193_P0_16_n_y_swap.c,
  b1193_base_1185_draft_6.c, b1193_H2_score1_dup_cmp.c,
  b1193_X2_score1_crossblock_use.c, b1193_T2_headmerge_demo.c,
  b1193_W1_s64param_MATCH.c, b1193_Z5_MATCH.c, b1193_FI_MATCH.c,
  b1193_nat2_natural_41_sp1p6.c; scripts b1193_try.py (score, colour
  order, unions, pcode per block), b1193_dump.py, b1193_eff.py,
  b1193_mk.py). Board post made for func_02045218.
- Batch 1190 (near, 1/1): func_020264fc: 25 -> MATCH, registered with
  match.py add; the registered src/main/func_020264fc.c scores 0 under
  2.0/base, sp1p5, sp1p6, sp1p7, sp2 and sp2p4 (no override needed). FOR
  THE INTEGRATOR TO ACCEPT OR VETO: the source declares `extern const s32
  data_0211bf80;` for a scalar that lies in .data and reads it as `*(s32
  *)&data_0211bf80` at all six sites. Observed: `grep -rn 0211bf80
  config/` (main, itcm, dtcm and every overlay) finds the symbol and
  exactly one relocation (relocs.txt, from 0x02026e18, this function's
  pool); no other file in src/ names it; this function only reads it; no
  data is defined. Inferred: it is a static of the original TU, which is
  why the ROM keeps its load hoisted across the loop's pointer stores. The
  guide already lists `extern const T tab[]` as a recipe for hoisting
  loads above stores and src/main has const externs in the .data range
  (func_02012f28.c). If a const view of a .data scalar is not wanted:
  `python3 tools/match.py remove func_020264fc`, restore the draft (25)
  from /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1190/b
  1190_orig.c, and note that the board post of 2026-11-23 for
  func_020264fc (b1190) then describes a spelling that was not accepted.
  The volatile cast on the case-2 loop bound was removed (plain `cnt =
  e84->n`); the case-1 loop's volatile cast is the draft's, untouched. A
  global scalar with one relocation in the ROM whose load stays hoisted
  across pointer stores. Observed: `extern const` plus every read spelled
  `*(s32 *)&g` leaves the rest of the function byte-identical (score stays
  25 on the draft) and an in-loop read is then hoisted into the backend
  LICM's own preheader block; a plain extern scalar is not hoisted;
  `extern s32 g[]` is hoisted earlier, into the block of `k = 0`, with a
  low object vreg. Inferred (from the mweppc reference source Alias.c plus
  this behaviour, not read in mwccarm): the backend alias analysis keeps a
  const object out of its worst-case pointer set, and the cast hides the
  const from the front end. Observed: assigning the base pointers inside
  the loop (`b88 = data_02128588; e88 = b88 + oi;`, the count's base at
  the test label, the last base just before its store) puts the pool loads
  in that LICM block in statement order, and the merged preheader comes
  out as in the ROM (=g, k=0, =A, [g], =B, =C). Where an element address
  `base + k*12` gets its vreg number (observed on this function's
  variants): with `e->v[k].x` in the first statement and `((V3 *)((u8
  *)e->v + kk))->y` / `->z` later (kk = k * 12 as the first statement) the
  x load is an indexed load with no add and the add is numbered in the y
  statement; with the same spelling for all three the add is numbered in
  the x statement. A value loaded by its own statement before that
  expression (`py = ...; y = V.y * dt + py;`) is numbered below the add;
  inline it is numbered above (6 instead of 0). Pointer locals for the
  element score 17/57. Inferred cause: the front end shares the address
  expression only between identical spellings. Method that closed it after
  score-driven random search stalled at 15: take the nearest compiled
  variant, check that the offline colour model reproduces its wrong
  registers exactly (it did: the same 6), then try every single move of
  one value in its vreg numbering on the target pre-RA order with
  xray.simulate (/Users/jocole/misc-repos/ffta2-decomp/build/research/scra
  tch-1190/b1190_edit.py, seconds). One move (the element add numbered
  after py) gave the ROM colours; b1190_tol.py then lists the positions
  each value may take and which input orders first-schedule to the target
  order, a specification a source edit can be written against
  (b1190_e5.py: second variant tried scored 0). Notes, models and
  variants:
  /Users/jocole/misc-repos/ffta2-decomp/build/research/scratch-1190/
  (README.txt, b1190_notes.md). Negative results (all 'output unchanged'
  observations, causes not traced): natural for-loop spellings of the loop
  (5 spellings x 8 pragma sets, b1190_nat.py) score the same under
  2.0/sp1p5 and sp1p6, and the old draft scored 25 under base, sp1p2,
  sp1p5, sp1p6, sp1p7, sp2 and sp2p4, so this was not a compiler-version
  case; in the first-schedule model, live-in 6..9 reaches no other
  ROM-compatible order (b1190_live.py); an unused label or `goto l; l: ;`
  inside the loop body left every score unchanged at all 12 positions
  (b1190_lbl.py); reusing function-level variables for the loop's values
  left their vreg numbers in codegen order under lifetimes off
  (b1190_reuse.py; in these variants only values live across blocks, dt
  and k, kept an object's low number).
- Batch 1148 (near, 1/1): func_ov003_0213a300 (3 -> MATCH, registered):
  line 93 respelled from `{ Q *q = g->p1c4; s32 w = ((E2 *)((s32)g->ents +
  0x24))[cur].w; if (w > q->w48) q->w48 = w; }` to `{ Q *q = g->p1c4; E2
  *e2 = &((E2 *)((s32)g->ents + 0x24))[cur]; s32 old = q->w48; s32 w =
  e2->w; if (old < w) q->w48 = w; }`: the element address in a named
  pointer local, the clamped field read into a local before the element,
  compare written `old < w`. No type, extern or pragma change. The three
  parts only match together (match.py score of 21 line-93 spellings,
  build/research/scratch-1148/b1148_try.py, table in b1148_notes.txt): old
  read before w without the pointer local 13 (size 0x554, instructions
  differ from 0x218 on); w before old with `old < w` 4; pointer local with
  `if (q->w48 < e2->w) q->w48 = e2->w` 4; all three 0. Other 4s: `!(q->w48
  >= w)`, `>=` with else or goto, a `s32 *pw = &g->p1c4->w48` local,
  embedded assignments. Measured numbering (xray.py --all --fast, dumps in
  scratch-1148/b1148_xray_*_all.txt): the matched source's two line-93
  load temps are v175 (r2, 2 instructions: q->w48) and v176 (r1, 3
  instructions: the indexed load), i.e. the indexed load is numbered after
  the q->w48 load as renumber.py spec asked; the baseline had the indexed
  load v172 and q->w48 v173. renumber.py check on the matched source:
  model EXACT on both passes; xray: every traced virtual register has the
  ROM's register.

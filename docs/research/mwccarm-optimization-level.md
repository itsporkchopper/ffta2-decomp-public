# What `#pragma optimization_level` changes

Target: original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`, project flags `-O4,p`. Compiler
source reconstructions, hooked copies and raw traces stay private (the
local-only mwccarm-decomp repo). Evidence is static native code (addresses
below; "Ghidra N" is a line of `build/research/ghidra/mwccarm.c`), neutral
C fixtures compiled with the original compiler, and disposable patched or
hooked copies used only as counterfactuals. "Identical" means equal `.text`
bytes and equal `.text` relocations.

## Summary

- **Settings.** The game region was built at `-O4` + `opt_rotateloops
  off`, not level 2 (level 2 breaks 188 of 1717 matched game goto drafts,
  rotation off none); its few level-3 ROM forms are explained, so it is
  consistent with level 4 ("Asm signs of a lower level in a ROM
  function", "Level 4 in the game region, by absence"). The SDK: `-O4`
  with rotation on (level 3 first breaks 21 of 814 SDK and itcm drafts).
  itcm: boot code SDK-like (weak), the script VM undetermined, the
  game-like group `-O4` + rotation off ("itcm by population").
- **What the levels differ by.** Level 2 = level 3 with eight option bytes
  off, each with an `opt_*` pragma (seven effective; unroll is cleared at
  every level). Level 3 = `-O4` without the level-4-only effects, which
  no `opt_*` pragma reaches ("Option bytes by level", "Reproducing a level
  with pragmas"): a second IR pass, reached only through the level
  ("Two IR passes"), and backend propagation iterating up to 4 times
  instead of once ("Backend propagation iterations"). Pass 2 merges loop
  counters into `@N` temps ("Loop counters merged into `@N` temps"),
  moves the 100-pcode block limit's split ("Pass 2 moves scheduling-block
  splits") and restores the loop depths pass-1 cleanup zeroes, which
  decide prologue stack-argument loads and dead loop steps ("Pass 2
  restores loop depths"). Of the 46 game drafts level 3 breaks, 45 are
  pass 2 (26 loop depths) and one address modes ("Which extra acts in
  game code"). No `opt_*` set at `-O4` reproduces level 2 or 3 in general.
- **Pragma placement.** `optimization_level N` re-derives every level
  option: put `opt_*` pragmas after it; `reset` drops earlier ones,
  push/pop keeps them ("The pragma itself").
- **Plain `-O4` spellings** ("Plain `-O4` spellings for the game drafts'
  pragmas" unless named): strength reduction off is the opposite-signedness
  cast at every product or index site (all 11 drafts tried); a pointer-read
  loop bound kept in the loop is a `volatile` count field (two drafts,
  "Loop invariants off"); a 0-first flag is an else-if chain into one
  variable (two drafts, "A boolean flag set 0 first"), or `if (c) return 0;
  return 1;` in a block entered by exactly two edges (func_02061488;
  fixtures); a stale stack load is a never-true self-test (func_02044748)
  or zero identity (5 of 8 drafts), a matching device; the original
  spelling is not known ("A plain `-O4` spelling for the stale form"); an
  IRO skip is an `aligned` extern (two SDK drafts, "Functions IRO skips");
  a kept dead step is the variable reused in another loop (func_02035660's
  instructions, registers aside; "Pass 2 restores loop depths").
- **Order spellings.** A u16-pair pack's form (`lsl #16` or `lsr #16`
  in the `orr`) is whichever half's shift comes first in instruction
  order; spelled so, func_020508f0 went 239 -> 224 and func_020d52e0
  closed its size gap at 160 (claude; "Shifter operands and u16-pair
  packs"). Calls in one statement run in a left-first walk of the
  cost-swapped tree; other call orders need a named local (fixtures;
  "Propagation off when only order or registers differ"). The first
  schedule's register-pressure mode (14 or more values live, decided
  per pick)
  keeps input order unless a later ready instruction frees strictly
  more (last uses minus new values used later); modelled exactly on
  every first-schedule block of 15 drafts ("Register-pressure mode").
  A cost tie there goes to input order, so where the live-in already
  equals the ROM's an operand order decides: a product held in a local
  and written as the left operand of its add is generated before the
  other operand, and no other spelling found does that (func_020866b4
  134 -> 123, same section).
- **Stop trying:** op-assign against the explicit form on most lvalues
  ("Op-assign or explicit form"); copies, `register`, `volatile` and `&e`
  for the stale form; every tried spelling of a lone 0-first diamond
  (fixtures at a function's start); CSE off's commuted operands, operand
  order and named temps ("What CSE off changes"); the other order of a
  commutative pair whose ROM left operand is the cheaper one (both orders
  give the same bytes, "Propagation off when only order or registers
  differ"); hand-split webs for lifetimes off; legacy `-opt` keywords.
- **Negative results.** Most of propagation off's effect is order or
  registers (161 of 191 drafts without its ROM shapes still need it), and
  spellings fixed 7 of 373 expression-propagation cases ("Propagation off,
  on the game", "Propagation off when only order or registers differ");
  lifetimes off has no game spelling (a parameter's has one on fixtures; a
  reused swap temp, the game's two read cases, has none), though 8 of 10
  drafts that reuse no variable match with it deleted ("Lifetimes off"); no
  ROM shape separates the level-3 stack-argument breaks, so that takes a
  compile ("Which extra acts in game code"). On 80 unmatched game drafts,
  xray and `match.py lines` found no difference that the first-round
  mechanisms explain; of the 46 schedule-class ones, the first inversion
  comes after allocation in 22 and from a tie-break in 12 ("The unmatched
  game drafts"). A second round from backend mechanisms (two-exit tails,
  constant regions, unswitching after backend LICM, its size gate, the
  100-pcode cut, vreg numbering) and the size-class drafts' leads (narrow
  types, pack order) gave claude kept gains on 32 drafts, fifteen of them
  matches: func_020f2d3c (a redundant `& 0xff` closing the size gate),
  func_020e72e0 (narrowed types plus a temp that keeps the 100-pcode cut in
  place), func_020aa964 (a natural spelling that moves its cut, 18 -> 2,
  then an element pointer numbered below the product it shares),
  func_ov004_02136d70 (a non-void prototype adding one counted pcode per
  call, +7 moving the cut), func_020b2ff0 (a block-local pointer that
  renumbers a value), func_02043c68 (17 -> 9 -> 2 through numbering and
  the cut, then one statement split into named terms so the cut falls
  inside it), func_020525e8 (a loop's address made an object numbered
  below its counter), func_ov003_0213e018 (a zero set before a call,
  so the store after it gets a fresh `mov`), func_ov008_021389e8 (a
  callee's prototype corrected to take no argument, which changes the
  first schedule's pressure count, not the call's bytes),
  func_ov004_02134948 (a loop's address assignment moved from the
  preheader to the loop test, so backend LICM hoists it into a block of
  its own after the load it tied with), func_ov003_02137820
  (propagation off plus eight calls' tables through one pointer local,
  so the 100-pcode cut falls between the sixth table and its call) and
  func_02094eb4 (loop invariants and lifetimes off with a copy at each
  arm's head, so backend LICM keeps an extension in both arms, out of
  head-copy hoisting's reach; size gap +0x10 closed), func_0205b37c
  (loop invariants off and a record's start values read inside the
  loop, so backend LICM hoists their reloads into a preheader block of
  their own and the record copy keeps source order),
  func_ov011_0213ec38 (lifetimes off with each post-increment copy split
  into statements, so the counter keeps a local's number) and
  func_ov005_0213563c (propagation off, a table through a pointer local
  and a held constant passed as a literal, so the call block keeps its
  first schedule's pressure pick); with
  func_02025338 (level 3, first round) sixteen in all. func_020d52e0's
  and func_020508f0's size gaps closed too. A size census of 78
  unmatched drafts (observer compiles) found 10 that differ in size,
  two by three or more instructions: func_02094eb4 (since matched) and
  func_020c59e4. Edits whose score was predicted on the draft itself
  (the cut count, xray what-ifs, fixtures that reproduce the draft's
  own region or whole function, a statement-move model on the draft's
  rebuilt graph) converted in 36 of 39, eight of
  them from surveys of every unmatched draft's what-ifs (the six a fixture
  showed keep the same instructions in the same order, all at the predicted
  score; among them func_ov004_0213a670 20 -> 17, a field read into a
  local before the multiply, func_ov003_0213be28 46 -> 36, a pointer
  local, and func_020d52e0 46 -> 30, a statement moved);
  whole-function fixtures predicted a declaration move, func_020866b4
  141 -> 134 (predicted about 138), then an operand order on it, 134 ->
  123 (about 125), a prototype fix, func_ov008_021389e8 5 -> 0
  (predicted 0), a cut placement, func_ov003_02137820 5 -> 0 (predicted
  0), three stacked edits on func_020508f0, 180 -> 172 -> 161 -> 149
  (predicted 172, about 169, about 149), four steps together on
  func_02094eb4, 9 -> 0 (predicted a match), func_0205b37c 4 -> 0,
  func_ov011_0213ec38 37 -> 0 and func_ov005_0213563c 2 -> 0 (each
  predicted a match), and
  func_02072ffc 107 -> 104 -> 101 and func_02085c0c 17 -> 12 (each
  exactly as predicted); fixtures of a loop's entry
  and a colouring simulation on the draft's graph predicted
  func_ov004_02134948 2 -> 0 (matched); the three that failed were two
  colour-only what-ifs on edits that change code (func_02065780: a
  statement move across a call, then lifetimes off and new variables)
  and a statement move on func_ov003_021372b8 priced with a numbering
  error since corrected (predicted 37, 39 unchanged; the corrected
  model predicts 39).
  Edits backed only by small fixtures mostly lost score on the game ("The
  unmatched game drafts", second round). No prototype correction left in
  the drafts changes output: a return type acts only through a 100-pcode
  cut, and none is placed to move one (same section).
- **Callee-saved order.** Eight values live across calls stall simplify:
  the cheapest (on a tie the highest vreg) gets fp, the other seven r4-sl
  by descending vreg, so declaration order (first declared highest, a later
  nested block lower) permutes them without new instructions; func_02065780
  went 99 -> 75 as xray's what-if predicted within 2 ("Colouring order and
  the 8-clique rule"). Two values whose neighbours are the same apart from
  each other colour by number alone: func_020525e8 matched once its
  loop's I/O address was a pointer declared after the counter and
  re-assigned at the loop bottom, an object numbered below it; a global's
  address needs no re-assignment (func_ov003_0213be28 46 -> 36), a
  `mov #imm` constant has no code-free spelling (same section). Copy
  coalescing before colouring has no degree test on ARM: a value merges
  into its argument register unless an edge forbids it, and only lifetimes
  off with the variable reused for a call-crossing value kept one out on
  fixtures ("Copy coalescing before colouring"). xray's spill model
  matches the compiler on every pass with a pick and now tells
  rematerialised from stack spills; a spill cost counts read runs
  (reads up to the next last use of any register), not reads, and of
  162 tied spill picks in 102 drafts, flipping three would help and
  none has a spelling without new code ("Spill choice and
  rematerialisation"). xray now prints a suggested edit with a predicted
  score for the numbering levers that converted: four of seven pre-edit
  drafts hinted, no hint on a known negative among 75 current drafts
  ("Vreg numbering and xray's what-ifs", xray's hints). `xray.py whatif
  FUNC --move L:T` prices a statement move whose first schedule keeps
  its order, and the report lists the moves that would help (same
  section, statement moves).

## Index by symptom

| ROM shape or diff kind | what it means | section |
|---|---|---|
| loop entered by `b test`, one compare at the bottom (S1) | goto/`&&` loop, or for/while with rotation off (the game's setting) | "Loop rotation: `opt_rotateloops`", "Asm signs of a lower level in a ROM function" |
| entry guard + bottom test (S3) | rotated for/while (SDK, a few game files), or guard + do-while | same |
| only `b test` loops in a rotated region, output fixed by level and pragma | IRO skip: an `aligned`/packed object named | "Functions IRO skips" |
| empty counted loop kept (S4) | level 2, `opt_removeemptyloops off` or `opt_dead_code off` | "Asm signs of a lower level in a ROM function", "Guide recipes under the game's setting" |
| tail `b<!c> exit; b body` | `opt_optimizenonregaccess` off, or a second exit with `if (c) goto body;`; never seen in the ROM (0 of 4192 loops) | "Loop tail branch: `opt_optimizenonregaccess`" |
| two-exit loop with `b<c> body; b exit` where ours has `b<!c> exit; b body` | rotation off and `if (!c) goto exit; goto body;`, a `for` or a `while` | same |
| stack-argument loop bound loaded in the prologue / just before the loop | argument used directly / `m = e;`, a volatile copy, or stale depths | "Pass 2 restores loop depths" |
| late bound load: counter and bound registers swapped | copy form against stale form; try both | same |
| late-loaded bound spilled to a frame slot, reloaded in the loop | the same late load; zero identity after the counter's `= 0` | "A plain `-O4` spelling for the stale form" |
| late `ldrsh`/`ldrb` of a narrow stack argument | plain `-O4` (loop invariants) | "Pass 2 restores loop depths" |
| stack argument reloaded after a call | CSE off (15 vs 6); also propagation off | "What CSE off changes" |
| new value stored to an incoming slot (`str r1,[sp,#16]`) | lifetimes on, kept web weighs < 4; at `-O4` a fresh local | "Functions without loops" |
| `ldr rX,[sp,#N]; str rX,[sp,#N]`, later new values (`streq`) to the same slot | spill to its own slot at every level; leave the draft | same |
| held `add rX,rB,#K` whose uses could absorb `K` (L-addr, ARM) | two-step pointer at level 3 (link variables reassigned, or each used twice), or a pointer set on two paths | "Asm signs of a lower level in a ROM function", "Backend propagation iterations", "Functions without loops" |
| `mov rA,#1; add rA,rA,#1` feeding `rsb`/`mul` where `-O4` shifts | `x + x` left unfolded: level 3 (18 of 20 generated cases; no ROM function has it) | "Functions without loops" |
| preheader `add rX,rB,#lo` + in-loop byte/word `[rX,#0x1xx]` op-store | field op-assign, one address-mode iteration: levels 1-3 with an add update; any level for `\|=`, `-=`, `--` | "A field offset split by one address-mode iteration" |
| `add #0x100` + `[rX,#lo]`, or two adds low first + `[rX]` | high first: halfword/`ldrsb` or beyond-`0xfff` plain access, sub-struct pointer; two adds: halfword/`ldrsb` op-assign, byte/word update beyond `0xfff`, or level 0 | "Who holds the field address, and how it splits" |
| stack base `add rX,sp,#K` recomputed per read | level 3 only with a register-freeing partner | "Stack-array bases" |
| dead loop step kept (`add rP,rP,#size`, unread counter) | kept with stale depths (level 3); at `-O4` reuse the variable (func_02035660's instructions) or the self-test | "Pass 2 restores loop depths" |
| `mov<cc> rD,#0; mov<!cc> rD,#1` (0 first) | diamond not rebuilt: `if (c) return 0; return 1;` in a block entered by exactly two edges, a field stored in both arms, or an else-if chain into one variable (1 first is plain `-O4`'s rebuilt diamond) | "A boolean flag set 0 first" |
| one copy hoisted above a single `cmp`, the other heading both arms | S1 single-case switch, case first (`bne`); S2 if another equal load moved too | "One copy hoisted after a single compare" |
| both copies hoisted; after `cmp; cmpne` only the first | plain if/else; `&&`/`\|\|` chain | "Head copies of an if/else" |
| an extension (`lsl; asr`) kept in both arms that each run a loop, a copy's pair hoisted above the branch, where ours hoists the extension too | loop invariants off (backend LICM gives it a preheader of its own) and the copy written at each arm's head; lifetimes off for one `cur` vreg (func_02094eb4) | same |
| loop counter in a low `@N` temp's register | pass-2 CSE merge (or a compare cast); pre-call element pointer with another index type, `(unsigned long)` compare | "Loop counters merged into `@N` temps" |
| named local in a temp's register | one of four temp-copy shapes; under lifetimes off a counter merged with its post-increment temps (split `a[k] = s[i]; i++; k++;`, func_ov011_0213ec38); a conversion read twice (write it in its one use, func_02085c0c) | "A named variable in the wrong register" |
| scaled `[rB,rI,lsl #k]` / pointer step / `mul` per site | `base[i]` (ARM, no pragma) / strength reduction on / SR off or opposite-signedness casts | "Scaled indexes in ARM", "Strength reduction off" |
| same `counter*size` product twice (L-products, S5) | missing second pass, or SR/CSE/propagation off | "Asm signs of a lower level in a ROM function" |
| value computed before a `bl`, held callee-saved, used once after (L-sink) | level 3, propagation or dead assignments off; self-test device | "Asm signs of a lower level in a ROM function", "Propagation off, on the game" |
| same load twice, no store or call between, across an if-converted join | CSE off (11 vs 0) | "What CSE off changes" |
| `cmp rX,rX` + a conditional instruction | a re-test that never folds (one in the game) | "A plain `-O4` spelling for the stale form" |
| right instructions, a few reordered in one long straight block | pass 2 moved the block split: try level 3 | "Pass 2 moves scheduling-block splits" |
| two stores at a block's end in the other order, or an instruction between them | where the 100-pcode cut falls; count raw pcodes per statement | "Where a cut must fall for a store order" |
| a group with the ROM's instructions but other registers (a value converted early) just after a 100-pcode cut | the cut falls a statement off; trace-free pcodes before it move it (a value read into a temp, an argument through a local: +1 each) | "Moving a cut with trace-free pcodes" |
| in a run of like calls, argument moves in the other order from one call on | a 100-pcode cut one call off; a callee declared non-void adds 1 per earlier call | same |
| the ROM's cut must fall inside one statement (no count change before it puts the cut there) | under propagation off, split the statement into named terms (`a = X + Y` as `y = Y; x = X; a = x + y;`): each adds a boundary | same |
| a 64-bit product as `umull` + two `mla` where the other side has `smull` (or the reverse) | the sign extension is in an earlier block than the product: a 100-pcode cut between them (one draft's fixture) | same |
| order or registers only; operand order | single-use temps pasted, left-first walk; right-first: swap, kept statement, else propagation off | "Propagation off when only order or registers differ" |
| `OP rd,rX,rY` operand order (`add and orr eor mul`, `cmp` of `==`/`!=`) | frontend cost swap: equal costs keep source order; X cheaper, both orders identical; X costlier: a shift operand Y written `v * (1 << n)` (cost 2, same code), else a named temp (which renumbers: a variable-index table read costs 2, a field 1, and the staged load can recolour a region, func_ov000_01ffd29c) | same |
| `bl` order within one statement; a load before or after a `bl` | left-first walk of the cost-swapped tree (a call costs 4), calls before the statement's other code; other orders need a named local | same (call order) |
| u16 pack `orr rD,rLo,rHi,lsl #16` (A) or `orr rD,rHi,rLo,lsr #16` (B) | the half whose shift comes first in instruction order takes the slot: hi first A, lo first B; sharing and CSE flip it | "Shifter operands and u16-pair packs" |
| `lsl` kept though its uses could take it; of two shifted operands one folded | one use refuses (stored value, argument, return, byte/halfword access, shift); the earlier shift takes the slot | same |
| folded constant updates, unmasked `lsr`, `s16` re-extend after `asr` (constant shift: in a loop, an if-arm or prop off), `add rD,rLoad,rV` | op-assign spelling | "Op-assign or explicit form" |
| `mov rC,rY` into a reused temp before its loop; or a register parameter copied at entry and moved back to `r0` | lifetimes off (all webs in one vreg); a parameter: keep it for the computed web | "What lifetimes off adds" |
| pointer-read loop bound reloaded at every test | loop invariants off; a `volatile` field | "Loop invariants off" |
| `mov rX,#K; rsb rX,rX,#0`; `umull` + `mla` | plain `-O4`, not propagation off | "Propagation off, on the game" |
| two loops, bodies equal but one register, entered `cmp X,#0; beq L2; b L1`, an invariant shift still in both | one goto loop storing a select on X: backend unswitching after LICM | "Backend loop-invariant motion and unswitching" |
| an outer loop (with inner loops) keeps a shift, address or constant our build hoists | backend LICM's size gate: 33 or more counted pcodes; a redundant `& 0xff` on a byte load adds one and leaves no trace | same |
| ROM `mov rX,#K` where ours copies `mov rX,rH`, or the reverse | a join or a call between holder and constant gives a new `mov`; none, a copy | "Constants: a copy or a new `mov`" |
| a constant built from another (`sub rD,rH,#d`) where the other side has `mvn`/`mov` | built from the first holder in the region whose difference encodes; write that constant first (fixtures; one game try lost) | same |
| `moveq rT,#1; movne rT,#0` against `moveq rT,rH` | no holder of 1 before the select, against an arm copying a live holder | same |
| a zero stored after a call as `mov rX,fp` (a copy of a callee-saved holder) where ours stores the holder's register directly | the holder set before the call: the store's zero is a fresh vreg, coloured by its neighbours, copied from the holder after allocation | same |
| in a loop, `mov rX,#K` (`ldr rX,=`, `add rX,sp,#K`) at the use on one side, the value held in a register on the other | a spilled rematerialisable constant: the side that re-emits holds one more costlier value there (8 callee-saved across calls, 14 without) | "Spill choice and rematerialisation" |
| `rsb rX,rX,#255` stored with no `and`; a byte or halfword load's signedness opposite to its field's | extension peephole: `(u8)(0xff - i)`, a cast of a same-width load | "Extension peephole" |
| `stm sp,{r0,r1,...}` against `str r1,[sp]; stmib sp,{r0,...}` (two CSE'd loads as arguments) | the later-created CSE temp numbers lower; propagation off or level 3 flip the order | "Vreg numbering and xray's what-ifs" |
| an add placed before a branch where the ROM has it in the arm (in the arm, two registers swap) | the pointer must number below the product it shares: `e = &arr[i];` written before `o = i * K;`, then the add in the arm | same |
| one row of like products in other registers, through an inline function where a macro row matches | an expression's result numbers before its operands; the inline's parameter assignment is a statement, numbered first | same |
| two loads' registers swapped, same instructions, in a draft with propagation off | a load in its own statement numbers there: read it inline in its use, or split the statement that must number it later (fixture-checked xray what-ifs) | "Vreg numbering and xray's what-ifs" |
| two temps' registers swapped in one block, same instructions | move a statement so that its temp numbers between them (temps number at the statement's new place) and check that the first schedule keeps the order: `xray.py whatif FUNC --move L:T` and the report's "statement moves that help" (func_020d52e0) | same |
| a record copy's loads in another order (a field with a longer chain after it loaded first), the copy and later reloads or subtractions in one block | loop invariants off and the values computed from the record written inside the loop: backend LICM hoists them into a preheader block of their own, the copy block keeps input order (func_0205b37c) | "Scheduler tie-breaks" |
| a loop's hoisted constants and base in other registers than the ROM's, same instructions | each keeps its code-generator number (one per use, per loop); loops whose constants do not interfere cannot reorder each other; what decides is which of the loop's own values are pushed in a later sweep | "Backend loop-invariant motion and unswitching", "Colouring order and the 8-clique rule" |
| spill slots: a parameter's slot first on the ROM's side, ours a `volatile` local's slot after the spill slots | slots go to spilled vregs in ascending number, so the ROM spilled the parameter itself; a `volatile` local shifts every slot (func_02072ffc) | "The unmatched game drafts" |
| callee-saved registers permuted among values live across calls, same instructions | eight such values: the cheapest (tie: highest vreg) gets fp, the rest r4-sl by descending vreg; declaration order | "Colouring order and the 8-clique rule" |
| a value live across no call in a callee-saved register where the other side uses ip or lr | obtained r4-fp come before ip and lr when r0-r3 are blocked (inferred) | same |
| a loop counter and a hoisted address or constant in each other's registers, same instructions | equal neighbour sets, one sweep, colour by number: a pointer local declared after the counter numbers the address below it (propagation on): a global's address plain, an integer I/O address re-assigned at the loop bottom; a `mov #imm` constant has no code-free spelling | same |
| a product and the field load it multiplies in each other's registers, same instructions, propagation off | an assignment reserves its target before lowering its right-hand side: read the field into a local in an earlier statement | "Vreg numbering and xray's what-ifs" |
| one region's registers permuted, same instructions, after a local was added or retyped | the new object's number comes from its declaration place: declare it after the local it must number below | same |
| a few registers swapped after a run of calls, same instructions (the `bl` too) | a prototype passing an argument to a `void f(void)` callee: the call's argument count enters the first schedule's pressure count | "Register-pressure mode" |
| a callee declared with another return type, narrow types or `()` than its definition | output changes only through the argument count (pressure) or a non-void result's +1 pcode at a 100-pcode cut; a narrow parameter extends a computed argument only, so do not narrow where the ROM has no extension; no output-changing correction is left in the drafts | "Register-pressure mode", "Moving a cut with trace-free pcodes", "The unmatched game drafts" |
| a long loop body in another order and other registers, no statement or declaration order reaching it | the ROM's first schedule ran under another live count (pressure mode): compare the values live into the block on both sides; if they differ, live-in is the lever | "Register-pressure mode", "The unmatched game drafts" |
| a long loop body's order differs at a pressure pick, the live-in equal to the ROM's | a cost tie broken by input order: put another statement chain first; for an add of a field and a product, hold the product in a local and write it as the left operand (func_020866b4) | "Register-pressure mode" |
| two values swapped at a spill pick, equal cost per degree (`xray.py passes`) | the tie goes to the higher vreg; costs follow from the code (read runs, definitions, copies), so only numbering is left: the other value an object or `@N` | "Spill choice and rematerialisation" |
| a value computed before a `bl`, spilled to `[sp]` and reloaded after it, where ours computes it after the call | the value named and assigned before the call (func_020508f0) | "The unmatched game drafts" |
| spill slots with a temp's slot between two named differences | slots go to stack-spilled vregs in ascending number: assign the differences in a block after the temp's statement, so they number after it (func_020508f0) | same |
| `mov r6,r0 ... mov r2,r6` (an argument value kept callee-saved) where ours has one `mov r2,r0` | copy coalescing merged it into the argument register (no degree test); lifetimes off with the variable reused for a call-crossing value keeps it out (fixtures) | "Copy coalescing before colouring" |
| an invariant op and a `mov rX,#0` at a loop entry in the other order | rank tie: IR-hoisted op first; `opt_loop_invariants off` puts it after | "Scheduler tie-breaks" |
| a loop's preheader `add` of an address held in a variable before a load where the ROM has the load first, registers right | rank tie in one block: assign the address just after the loop-test label, so backend LICM hoists it into its own preheader block after the load (written at the body's top, two registers swap) | same |
| `ldr r1,=X; mov r0,#K; ...; mov r2\|r3,r0` (pool load before r0 with a copy of r0's constant) | table as its own statement under propagation off (fixtures): `mov r2` before the copy a pressure pick, the copy first a 100-pcode cut before the call (func_ov003_02137820 matched with tables through one local placing it); without the copy, height (fixtures); a constant held in a local (`one = 1;` under propagation off) leaves a copy that is deleted after allocation and gets the block rescheduled there, out of pressure mode: pass the literal (func_ov005_0213563c matched) | same |
| a long block's instructions in statement order, loads not lifted, where ours lifts them (or the reverse) | register-pressure mode: 14 or more values live at the pick; fewer values carried into the block leave it | same ("Register-pressure mode") |
| `add rX,sp,#K` before the first `bl`, then `mov r3,rX` / `mov r1,rX` | pointer to the stack array assigned before the calls | "The unmatched game drafts" |
| an indexed load `mla rA,q,w,off; ldr [row,rA]` where ours has `mla rA,q,w,row; ldr [off,rA]` | the offset terms grouped in parentheses before the base is added (fixtures; one game gain) | same (second round) |
| `mullt rD,..; mulge rD,..` where ours adds a `movge` | `(s32)((u32)x * (u32)y)` in the arm | same |
| one `lsl; lsr #16` pair shared by `strh` of a call result | the callee declared `u32`; `u16` callee and local give plain `strh` | same |
| ours-only `lsl; asr #16` before each call with an `s16` parameter | `int` locals holding `(s16)` casts; declare them `s16`, a sum the ROM uses untruncated `s32` (fixtures) | same (second round) |
| `sub rX,rX,#K; str rX,[sp,#N]` early, reloaded with no `sub` | the difference named and assigned before its first use; at the use, the raw value is spilled (fixtures); where the ROM's `sub` comes after a call, assign it after the call (func_020508f0: in a block, once the value computed before the call is held across it) | same |
| ours-only spill of `y` and a hoisted second `and #255` | a `u32` local holding `y & 0xff`; a `u8` local (fixtures; on func_020c59e4 it cost score) | same |
| a loop-test field load reloaded at each use in the body | CSE off; with CSE off a value used across a clamp is shared again by naming it once (fixtures; func_020c59e4 and func_ov003_021352f4 gained nothing) | same, "What CSE off changes" |

## Option bytes by level

Options base `0x63d4e2`; level byte `+0x1fb` (`0x63d6dd`). Option
initializer `0x4f4e30` (Ghidra 175490-175576) compares the level with 1-4
(`0x4f4f59`, `0x4f4fd1`, `0x4f5015`, `0x4f5080`); every caller (except
the inline size trial `0x4a2890`) then runs the ARM overrides `0x46afe0`
(`+0x240` repositioncode = 0, `+0x208` unroll = 0, `+0x23e` = 1). Pragma
descriptors are 16 bytes (name, signed offset, `u16` flags +6, handlers),
307 entries at `0x5dd656`.

| bytes (pragma) | L0 | L1 | L2 | L3 | L4 |
|---|---|---|---|---|---|
| dead_code, scalarize, tree/arith transformation, rebuild conditionals/logicals, foldconstants, optimizecontrolflow | 0 | 1 | 1 | 1 | 1 |
| common_subs `+0x1ff`, propagation `+0x201`, dead_assignments `+0x202`, collapselogicalselectionintobittest, obeyfunceffects | 0 | 0 | 1 | 1 | 1 |
| loop_invariants `+0x200`, strength_reduction `+0x203`, lifetimes `+0x207`, vectorize_loops `+0x209`, removeemptyloops `+0x217`, rotateloops `+0x219`, optimizenonregaccess `+0x21a` | 0 | 0 | 0 | 1 | 1 |
| unroll_loops `+0x208` | 0 | 0 | 0 | 0 (set, then cleared) | 0 (set, then cleared by `0x46afe0`) |
| `+0x20a` multiplepasses (no pragma) | 0 | 0 | 0 | 0 | 1 |

Not written by the initializer, so a level pragma leaves them alone:
`optimize_for_size` `+0x1fc`, `opt_pointer_analysis`, `opt_reverseloops`,
`inlineforsize`, `global_optimizer`, `peephole`.

**Option bytes no pragma reaches.** Three bytes the optimizer or backend
reads have no source route (no pragma descriptor names them, no handler
pushes their offset, `#pragma options` parses only `align=`): `+0x206`
(always 0; gates `IRO_ComputeSuccPred` `0x549ed0` and a liveness pass
`0x580630`; forced to 1 it changed none of 7,104 compiles), `+0x1fd`
(`optimizewithasm`; no writer, and its callback is null) and `+0x28`
(64-bit pair loads; CodeGen clears it per function at `0x471874`; forced to
1, every 64-bit load hits an internal compiler error). `+0x20a` is
reachable only through `optimization_level`. None can explain a game
function, and an `ldrd` in the ROM is hand-written or from another
toolchain.

## Level-4-only effects

**Two IR passes** (`+0x20a`, byte `0x63d6ec`). `IRO_Optimizer` `0x4f3f40`
sets its pass count to 2 when the byte is set, else 1 (`0x4f4283`, Ghidra
175107-175112; PPC `IrOptimizer.c` `passCount = copts.multiplepasses ? 2 :
1`). Pass 2 repeats propagation, use-def and dead stores, folding,
conditional cleanup and `IRO_CommonSubs` `0x579fa0`; loop transformations,
tail recursion and CSE preparation `0x579430` run in pass 1 only. A fixture
with a dead copy (`t0 = ((a << 4) ^ a) << 3; use(a); t1 = t0; use(a);
use(t0)`) computes `t0` after both calls at `-O4` (36 bytes) and keeps it
in a callee-saved register at levels 2 and 3 (40 bytes). On generated
neutral functions a copy with the pass count forced to 1 changed 1,109 of
4,800 ARM and 164 of 640 Thumb functions at level 4.

**Backend propagation iterations.** `0x511ec0` (shifter operands) and
`0x5134f0` (address modes) pass an iteration limit of 4 at level 4 and 1
below (`cmp [0x63d6dd],4; jl`) to the driver `0x591870`, which repeats only
when a use predicate set the retry flag `0x63a87c` (PPC `AddPropagation.c`
`level >= 4 ? 4 : 1`). Address modes change output on a chained derived
pointer: `q = p + 0x104; r = q + 4; use(q); usei(*r); use(r)` recomputes
`add r0,base,#264` at the last call at `-O4` but keeps `r` in a
callee-saved register at levels 2 and 3 (one more pushed register; level 1
gives a third form). Thumb cannot encode the offset, so it is identical
there. Each address-mode iteration roughly halves a chain `q[k] = q[k-1] +
4`: iteration 4 still matters for 8-15 links, and 16 or more would need a
fifth.

The retry flag is set only when a later candidate meets a pcode that an
earlier rewrite in the same iteration replaced (shifter: "use deleted" test
`0x5111a6`, flag written at `0x51140a`). The shifter driver's second
iteration changes output only in ARM code with `u64`: its one new rewrite
folds a `mov rd,#0` high word, which in ARM comes only from `(u64)u32` and
64-bit shifts by 32 or more (expanded in `0x50fcc0`), triggered by a
difference of two separately shifted values. Fixture: `-O4` gives `rsc
rH,rH,#0` (96 bytes); one iteration (levels 2-3; level 1 the same
instructions in another order) keeps `mov r4,#0` in a callee-saved register
and uses `sbc r6,r4,r6` (100 bytes). It changed 95 of 1,200 and 326 of
3,600 generated `u64` functions, none in Thumb (the earlier 7,200 had no
`u64`); iterations 3 and 4 never changed shifter output. On 81 fixture
functions without `u64` (83 function-header pairs), a shifter limit of 1
changed nothing; a candidate refused for a taken slot is refused again in
iteration 2 ("Shifter operands and u16-pair packs"), so the `u64` fold is
the only iteration-2 shifter rewrite known. Both level-4 shapes can be
spelled at level 3 (`u64 y = b, x = a;`; a one-step address), so neither
proves level 4. The level-3 sign is a held `mov rZ,#0` read as a register
in another block or after calls while other zeros fold to `#0`.

**Pass 2 moves scheduling-block splits.** func_0204f6c0 (no loop) matches
at levels 2 and 3, not at `-O4`. A renamed copy of the draft (deleted
2026-10-30, not a neutral fixture) gave all 153 of its ROM instructions
with one IR pass; `-O4` reorders 4 of them inside one long
straight-line block (`lsr r4,r5,#16` hoisted, a `str` moved above a `mov
rX,#0x100000`). Pass 2's expression propagation (`0x568650`) or first dead
store call (`0x56d040`) collapses pass-1 CSE temp chains (`@95 = x + z;
@97 = (s32)@95; ...`, 17 links in 4 chains) without changing the
instruction set. That changes how many pcodes the straight-line block
holds: `0x4ffc90`, called at each statement with the statement's weight,
starts a new, empty successor block (`0x4f8740`, which reaches `0x4f85e0`)
before the statement once the current block holds more than 100 pcodes
(`cmp word [block+0x28],0x64` at `0x4ffccd`; `+0x28` is the pcode count,
incremented by the append `0x4f87d0`); the weight it is passed is stored
at `0x63a328` and becomes the weight of an empty block (`+0x24`). Nothing
already emitted moves. So the new block starts at another statement, and
the scheduler sees different blocks. Evidence (neutral): on 37 invented
functions with K filler stores and repeated packed-half casts, `-O4` and
level 3 differ on 15 (K = 18-32) and are equal on 37/37 with the split
disabled (`0x4ffcd2` nopped); on the renamed draft copy, a limit of 112 or
127 gave the `-O4` bytes and 47 spellings failed (counts as recorded, not
reproducible). Rule: when a loop-free `-O4` draft has the right
instructions but a few independent ones reordered inside one long
straight-line block, and the source repeats expressions with nested
casts, try `optimization_level 3` first (`search.py`'s pragma mode tries
it).

**Where a cut must fall for a store order.** Raw pcodes per statement
(on fixtures, with a copy cutting at every statement; the post-codegen
merge `0x502290`, run in CodeGen above level 1 while the sum stays under
100, re-merges such pieces before the first schedule): a word loaded and
stored to a struct word 2; a constant store 2; `h = P[I[j + c]].f` 8,
plus 1 if `c != 0` and 1 if the field offset is not 0;
`v = (b[k] + O[q + c]) << e->x` 7, plus 1 if `c != 0`; `t = T[j][3]` 4;
`x += c` 2.
Summed over func_02035660's statements they give exactly the three cut
counts the draft's compile logs (107, 103, 101; derived, not measured
per statement on the draft). A statement in an earlier block never moves
a later cut (the count is the current block's `+0x28`). Respellings that
keep the code keep the count (14 tried); those that change the address
layout (`(I + 2)[j]`, `*(O + q + 3)`) change the code; a comma
expression is split into statements, so it merges nothing. A named
index temp `t = j + 2;` costs 2 and saves 1 per `I[t]` use. Store order
at a cut (fixtures): func_02035660's ROM tail `ldr; str m14; mov
#4096; str m15; add; ldrb; strb; cmp; bls` needs `m[14]` written first
and the cut between `m[14]` and `m[15]`, so 99 or 100 pcodes after
`m[13]`; at 101 the cut falls before `m[14]` and an `add` interleaves
the stores; with `m[15]` first (the draft) the stores come out in the
other order; 98 or 94 give neither. The draft's possible cut positions
never give 99 or 100. The index temp predicted to remove one pcode
there failed on the draft (claude): 7 -> 230, because the temp removed
an `add`. A dead store kept in the same draft (deleting it costs 26) is
neither a cut nor slot liveness: it decides a first-schedule pick (next
paragraph; draft dump read). On fixtures any extra store to a field not
overwritten later acts the same.

Why the dead store has no replacement (fixtures built to the draft's
loop-body shape, about 800 compiles): at the cycle where the constant
`mov #K` becomes due, the store is a second still-pending predecessor of
the byte load, so the last ordinary store's uncovers stay 0 and the
constant wins on uncovers; without it that store uncovers the load and
wins on height. A replacement must be a predecessor of that load, still
unpicked at that cycle, and absent from the final code. No pass after
the first schedule deletes a store from the middle of a block ("Backend
pass order"), and every construct that is deleted (a copy, a named zero,
a single-use temp, a dead scalar, `k.h24 = k.h24`, the same store twice,
view casts, temps reusing a vreg) is gone before the first schedule and
gives the bytes of the version without it (24 of 24, `.text` and
relocations). All 720 orders of the fills leave 7 or more differing
lines; a third store before the load flips the pick but then precedes
the load in the final code, where the ROM has nothing between them. In
the game block every candidate is already due at the deciding pick, so
uncovers alone decides. Inferred: the ROM's block got its order from
something outside its instruction list (another alias edge set or
pressure state). Keep the store.

**Moving a cut with trace-free pcodes.** Raw pcodes at code generation
(hooked counts at `0x4ffc90`, fixtures): a call argument costs 2 when it is
a constant, a global address or a global value (a load and a copy) and 1
when it is in a register; the call 1, plus 1 for a non-void callee's result
copy, also when the result is unused (`f(0, tbl, K, 0);` 9, non-void 10);
`x = g;` 2, `g = x;` 1, `g = K;` 2, `gs->h = K;` 3. A local copy (`y = x;`,
`p = tbl;`) is deleted before code generation with propagation on (0); with
propagation off it counts 1 net and leaves no code. Casts, and byte-offset
against array-index spellings, add 0. Propagation off changed no other
count measured. The cut opens a new block before a statement whose entry
count is over 100. So the deleted constructs above give the bytes of the
version without them only while the cut stays put: enough of them before a
cut move it.

On the game (claude): func_020aa964's second straight group is cut at 101
before the draft's line 296, and line 294 is entered at 96. A fixture of
the same statement shapes and pragmas reproduces our group register-exact
with the same count; 5 to 8 more counted pcodes put the cut before line 294
and give the ROM's group exactly, registers included (4 put it before 295,
with other registers). Six copies `k3 = t; t = k3; ...` after line 288 gave
18 -> 2; after line 289, where `t` is dead and the copies are deleted
before code generation, 18. A natural spelling then gave 2 and was kept: an
`s32` temp for the four vector reads (`x = w.vt.q[0]; fd = x >> 4;`, +1
each) and line 284 written `HU(p, 0xa6) = (u16)fd;` like its neighbours
(+1). The four reads alone (+4) scored 23, as the count predicted. Earlier
natural attempts each added 0 or 1. The last difference, `o += 0x1c` before
a branch where the ROM has it in the arm, was numbering: with `e =
&data_02130c80[i];` written before `o = i * 0x28;` and the add in the arm
the function matched ("Vreg numbering and xray's what-ifs"). Matcher rule:
when a straight group's registers differ right after a cut the dump
records, count the entry pcodes of the statements before it and add
trace-free +1 forms until the cut falls where the ROM's group starts.

The count also works the other way. In func_020e72e0 two `u16`
locals (`q14 = w >> 1;`, `q10 = hh >> 1;`) fix a spill-store/load
order: a narrow spill takes the worst-case alias set
(`mwccarm-scheduler-memory.md`, "Narrow spill Objects and the worst-case
set"). But they add one counted pcode per distinct read expression
before a cut, +3 here, which moved the cut (an earlier batch scored 71).
An `s32` temp for a field read passed twice (`s = a->f8->fac; Scale(s,
s, 0x1000);`) sheds 3 and puts the cut back at 102 before the same
statement (a fixture of the block's statement kinds, count-exact with
the draft's split record). Both together matched the function
(claude); `u16` on `q10` alone plus the temp also matches. Dead copies
count 0 here (removed before code generation), and counting a
truncated block undercounts, since later uses create CSE temps.

On func_ov004_02136d70 a run of twelve `(0, tbl, K, 0)` calls is cut
at 104 before call 10; the ROM's argument-move orders put its cut
before call 9, entered at 94. Seven earlier calls to a callee declared
`void` count 2 each; declared `extern s32 func_0201f188(s32 a);` (the
callee does return r0, and two matched callers declare it so) they
count 3, and +7 puts the cut before call 9. A fixture count-exact
with the draft (counts after the cut and the calls' move orders equal)
gave the ROM's call 9 with the prototype, and an earlier game test
with four extra calls (+8) had given every call the ROM's order. The
function matched (claude). `attempts.tsv` had recorded that the non-void
prototype adds no pcode; the counts on the current draft (each call 3,
the cut moved to 101 before call 9, from 104 before call 10) and a
fixture (a `void` callee 2 per call; `s32`, `u32` and `u8 *` callees 3,
the result unused) contradict it.

On func_02043c68 the first edit moved the count (103 to 101 at the same
statement), but on a fixture of its block moving the cut alone left each
spelling's code unchanged: that gain is numbering ("Vreg numbering and
xray's what-ifs"). The second, on top, moves the cut past the next
statement (106) and leaves one `umull` after a store where the ROM has
it before. The third puts the cut inside line 57 (`out->z` = a macro
product plus an inline helper's product): `zb` = the inline's term,
then `za` = the macro's term, then `out->z = za + zb;`, with `s32 za,
zb;`. `za =` is entered at 100 and the sum at 106, so the cut falls
between them; the z add and store then share a block with the next row,
and that row's 64-bit product `umull` is scheduled before the z `add`,
as in the ROM. A fixture count-exact with the draft (the same statement
entries and the same cut) gave the ROM's shape with this split only;
the game then matched (claude, 2 -> 0). Fixture negatives: the macro
term named first, or the sum written `zb + macro`, change code or swap
the `add` operands; two or more padding copies at the block's top move
the cut before `za =`, and every padded count from 2 to 48 changes the
size; five placements of the `za, zb` declaration give identical bytes.
A cut before the z sum (+2 to +6 anywhere in lines 51-57) makes the z
product `umull` + two `mla`, three instructions more: its sign word is
then the earlier block's extension, reused through IR CSE. Inferred:
the product is `smull` only in the block that holds the extension, and
a merge after allocation cannot supply the ROM's block, since the two
blocks hold 79 + 23 = 102 pcodes and the merge `0x502290` joins only
while the sum stays under 100 ("Where a cut must fall for a store
order"). The primitive: under propagation off, splitting `a = X + Y`
into `y = Y; x = X; a = x + y;` adds statement boundaries where a cut
can land, so when no count change before a statement puts the cut
inside its expression, a split can (with propagation on the named terms
are propagated back: inferred).

Finding a cut difference (an observer survey of the 81 size-exact
unmatched drafts: 15 have a cut, 21 cuts). Two tests, both through a
register-free alignment with `mov`/`mvn #imm` left out (rematerialised
constants float). Crossings: per block and source-line boundary X,
the pairs emitted with line >= X before line < X; the ROM at 0 where
ours is above 0 puts the ROM's cut earlier (func_020aa964: 21 against
0 before line 294, where the count put it). Inversions: tag each
instruction with its block before allocation, A before the cut and B
after; a B instruction ahead of an A one in the ROM means the ROM's
cut is elsewhere, unless the two blocks merged after allocation (not
when A alone holds about 100). Only func_02043c68 had any (4). Neither
test sees a cut whose only effect is a pick order or a register
choice (func_ov003_02137820's call 6, whose ROM cut turned out one
statement earlier: "Scheduler tie-breaks"), so neither proves the ROM's
cut is where ours is. Slack: a cut entered at count c survives losing
c - 101 pcodes before it, and the statement before it can gain 100
minus its entry count; seven drafts have a stretch at 0, where any
one-pcode edit moves a cut. When a type or spelling needed for
another reason moves a cut, pair it with an opposite-count natural
change in the same stretch (an `s32` argument temp -3, a `u16` temp
+1 per distinct read, a named call result +1, a non-void prototype +1
per call), as on func_020e72e0.

Failed edits rechecked against the cuts (every cut with slack 0 or 1 on
the current drafts, its block's recorded failed edits counted on the
unmodified draft's split record): only func_02043c68's pair and
func_ov004_02136d70's prototype were cut-movers that could have been
right. The rest are in another block, count 0 (reorders, a constant, a
temp propagated away), or move the cut away from where the ROM puts
it: func_ov000_01ffb8bc's per-store temps under propagation off (+14)
move its cut earlier, where the ROM evidence puts it later.
func_020e91e8's 427 (+4 bytes) is not a cut effect: the swapped lines
are in an earlier block than the cut. On func_02031dbc a staging copy
removed (-1) leaves the cut in place (entered at 101, slack 1); paired
with a folded index expression in the same stretch for a second -1, the
lead had no fixture and no predicted score, and lost: 7 -> 20 (the fold
alone 14, the unstaging alone 13; claude, draft kept).

**Pass 2 restores loop depths.** A stack-passed argument gets a register,
and so a prologue load, only when its usage weight is at least 4 (callback
`0x4fb550`, `cmp [ebx+4],4` at `0x4fb5b0`, Ghidra 181369); otherwise
backend LICM (`0x509cb0`) loads it just before the loop. CountUsage
(`0x54c920`, Ghidra 241342-241447) weighs each reference 4^depth, but a
flowgraph rebuild (`0x54a610`, nodes remade by `0x549c50`) writes every
depth as 0. Depths are recomputed at `0x4f4503`, `0x4f4698`/`0x4f49a5` and
at `0x4f49dc` in every pass (the call in pass 2 is the last; Ghidra 175228,
only with `opt_propagation` and `opt_optimizecontrolflow` on); the call at
`0x4f43b6` comes after CountUsage. In pass 1 the cleanup loop
(`RemoveRedundantJumps` `0x56d2a0`, `RemoveLabels` `0x56d4b0`,
`EvaluateConditionals` `0x577670`) rebuilds the flowgraph after the last
recompute when the function contains any of: an `if` whose then-part is
only `goto`/`break`/`continue` (every goto loop), a do-while (its unused
preheader label is removed), a rotated for/while, or a condition or dead
loop the compiler removes. Unrotated for/while, `if`/`else`, `?:`, `&&`,
`switch` and `if (c) return` keep the depths. So at level 3, or with
`opt_propagation off`, those functions reach CountUsage with all depths 0;
at `-O4` no compile of 354 lost them. Patched copies: without that call
`-O4` equals level 3 on 177/177 fixtures; recomputing before CountUsage
makes level 3 equal `-O4` on 177/177 fixtures (Thumb 32/32). Level 3 moves
a stack argument's load only when the function has one of those triggers, a
5th or later word-size parameter is read in a loop with 1-3 references in
all, it is not address-taken or a pointer dereferenced at 2 or more sites,
and the draft does not already have `opt_propagation off` (on 82 game
drafts read as text: 21 right positives, 50 right negatives, 4 false
positives, 5 misses, 1 unparsed; one kept draft is not accounted for).
`opt_propagation off` equals level 3 only for direct bounds (they differ on
18 of 132 fixtures with rotation, 10 without). This is why `opt_propagation
off` at `-O4` reproduces level 3's late load. Copy propagation (`0x567de0`)
does not move a non-constant copy into a deeper loop, so with correct
depths `m = e` survives and `e` is loaded at the copy. At `-O4` + rotation
off:

| ROM load of a stack-argument loop bound | spelling |
|---|---|
| in the prologue | the argument used directly |
| just before a for/while loop | `m = e;` after the last call before the loop |
| just before a do-while or goto loop, bound held as a named copy | `m = *(volatile s32 *)&e;` after the call |
| just before a do-while or goto loop, bound held as the argument itself | a never-true self-test (below), or `opt_propagation off` / `optimization_level 3` first |

The last two rows give the same instructions with registers swapped; on the
5-argument do-while fixture the copy form is `ldr r5,[sp,#16]` with the
counter in r4, the stale-depth form `ldr r4,[sp,#16]` with the counter in
r5. Try both when the ROM loads the bound late. A late `ldrsh`/`ldrb` of a
`short`/`u8` argument is plain `-O4` (loop invariants). The counter's type
matters too (fixtures, propagation off): under rotation off an `s32`
counter in a `for` or `while` loads the bound in the prologue, before the
first `bl`, while goto loops and `unsigned long` counters load it after the
call (why the unsigned counter loses the depth is not traced). On
func_020486b0 that spelling scored 19 from 3.

**A plain `-O4` spelling for the stale form.** Add a test that can never be
true after an existing assignment: `v = EXPR; ... if (v != EXPR) v = 0;`
(or a clamp `if (v > EXPR) v = EXPR;`). Pass 1's CSE gives `EXPR` a temp,
and pass 1's cleanup copy propagation turns the test into `@N != @N` after
pass 1's `DoTransformations` has run. `x OP x` is folded only by
`DoTransformations12` (`0x5618c0`, via `DoTransformations` `0x563de0`, once
per pass after CSE), so it folds in pass 2, after the depth recompute at
`0x4f49dc`; the cleanup `EvaluateConditionals` then turns the `if` into a
`goto`, and its flowgraph rebuild zeroes every depth, so the loop read
weighs 1. (`EvaluateConditionals` and constant folding decide only
integer-constant conditions.) On fixtures (goto and do-while loops; fifth
to seventh arguments; a pointer end bound; ARM and Thumb) this gives the
bytes of `opt_propagation off` and of level 3 + rotation off on 186 of 256
fixture pairs (the for/while misses are the depth reset's side effect,
below). Conditions: `v` stays live after the test; `EXPR` is something CSE
takes (register arithmetic, a load, `&p[i]`; not a copy, a constant, a
global, `&p[2]` or `base + small constant`); with a load `EXPR`, no store
or call between; `EXPR` should not read the stack argument; CSE must be on
(this study); the `if` body is a real statement; the test can be anywhere
in the function. It resets every loop, so a for/while stack bound in the
same function also loads late; if the ROM loads that one in the prologue,
keep the pragma. On the 228 generated functions where `opt_propagation off`
acts only through depths, 152 had a candidate initializer, on 70 the test
reset the depths; 63 of those became byte-identical, 7 differ by a register
swap. On the game drafts (rnd): func_02044748 matches at plain `-O4`
(keeping its strength-reduction pragma) with `y2 = ddy * i + y; if (y2 !=
ddy * i + y) y2 = 0;`; func_020eeebc and func_020b7218 do not (76 and 29),
so they need propagation off for propagation itself. Copies, `register`,
`long`, `enum`, other compare spellings, `e = e`, `e += 0`, volatile reads
and `&e` do not give the stale form.

Other constructs that fold in pass 2 the same way (16 of 32 tried):
re-tests of a CSE'd value (`!=`, `==`, `>=`, two variables, two loads of
one field, a clamp against a re-read field, `u - E`, `||`, a flag)
and identities through a 0/1 constant (`t = b + z` with `z = 0`, then `if
(t != b)`). Copies, constants and single-use chains fold in pass 1 and
change nothing; some fold only after the pass loop (registers only); some
never fold, and the ROM keeps `cmp rX,rX` with a conditional instruction.
In the game region, 11 functions load a stack-argument loop bound late: 10
carry `opt_propagation off`, one (func_02074a34) a copy, none a level
pragma (a 12th census hit, func_02051794, prop off, reloads r2's home slot
under `push {r0-r3}`, not a stack argument); none of their drafts has a
re-test construct, and the whole game region has a single `cmp rX,rX`
(func_02094eb4 at `0x02094fb0`, a redundant `c == e` test that never
folds). So the self-test is a matching
device; the original spelling of those functions is not known.

Where the late-loaded bound is also stored to a frame slot and reloaded in
the loop, it is the same late load hoisted and spilled under register
pressure; a plain `m = arg;` copy changes nothing there. The edit is a
zero identity on a word-size value right after the counter's `= 0`
(`chk = V + Z; if (chk != V) V = chk;`, `Z` holding 0). rnd's check
(unpublished) of these edits, `opt_propagation off` deleted and the other
pragmas kept (score with the pragma just deleted in brackets): match at
plain `-O4` for func_02044748 (52), func_02082f30 (39), func_020c0fa0
(42), func_020c5850 (13) and func_020c96dc (53, all three re-checks:
after `fl = n->f18;`, after `f7 = fl & 7;`, and a variant for its CSE
off); func_020b80c8 reaches 2 with a clamp `if (j < q->lo) j = q->lo;`
(20); func_020449c0 8 (33) and func_020c84f4 14 (61) are partial. So the
edit replaces the pragma in 5 of the 8 registered drafts tried.

What else the reset depths reach: five IR readers use node depth
(CountUsage; copy propagation's deeper-node rule `0x567de0`; inc/dec and
self-assignment propagation `0x569e90`/`0x56a130`; `MarkRemovableLoopDefs`
`0x56cfc0` from dead stores; `Delinearize` `0x548420`, which turns depths
into backend block weights). Backend weights are never stale: CountUsage
(`0x4f43b1`), the recompute (`0x4f43b6`) and Delinearize run in that order,
so spill choice, callee-saved choice and backend LICM see correct depths.
The only usage-weight reader that reaches the output is the stack-argument
gate. On 19,200 generated functions at `-O4` + rotation off the stale depth
changed 4 (2 per corpus; registers only); at level 3 + rotation off it
changes 394 goto-loop functions and accounts for 380 (30%) of the 1,265
that differ from `-O4`. Of everything `opt_propagation off` changes, 228 of
3,887 functions (5.9%) are this reset, 227 of them stack-argument loads;
sinks and shared products that need `opt_propagation off` are propagation
itself. A dead loop step that the ROM keeps (an `add rP,rP,#size` or a
counter never read) comes from `MarkRemovableLoopDefs` (`0x56cfc0`, with
`0x56cf40`, `0x56ceb0`, via DeadStore `0x56d040`) at depth 0. It removes a
variable's loop steps only when every definition of it in a loop, and every
use those reach, lies in a loop (depth tested `!= 0` four times) and each
such use is a side-effect-free assignment to the same variable; with every
depth 0 nothing is removed (forcing those tests to pass makes level 3 equal
`-O4` on 22 of 22 fixtures). `optimization_level 3` reproduces the kept
step; `opt_optimizecontrolflow off` does on 40 of 44 fixtures and
`opt_propagation off` on 28 of 44 (it fails when the reader is a
constant-false test). The natural `-O4` spelling: reuse the variable. If
the same variable is assigned in another loop (before, after or enclosing)
to a value with a real reader (a call result, a dereferenced pointer, a
value read twice), its dead step is kept at every level (4 of 4 fixtures,
other loops unchanged); `c += f()` and `c += *vol` are kept too. A dead
counter on its own is always removed. The self-test above, holding the
step's last reader after the loop (`if (v != EXPR) v = c;` on an existing
live `v = EXPR`), gives level 3's kept step at `-O4` + rotation off on 44
of 44 fixtures. The ROM has 19 dead steps in only 2 of 6,429 ARM functions:
func_0206776c (matched) and func_02035660 (unmatched, 18 steps in 10 loops;
claude, batch 1052: reusing `t` keeps them with the ROM's instructions,
registers differ, 25 from 8; a fresh local loses them, 12).

**Which extra acts in game code.** rnd's sweep (`game-build-flags.md`):
`optimization_level 3` + `opt_rotateloops off`, placed before each draft's
pragmas, keeps 1671 of the 1717 matched game goto drafts (boundary
`0x02020000`). For the 46 it breaks, patched copies that remove one
level-4 extra at a time give, on renamed copies of the 46 drafts
(deleted; counts stand as recorded): second IR pass 45, address-mode
iterations 1 (func_0206776c: `-O4` keeps a stack array address, `add
r10,sp,#136`, in a register for `mla` index bases), shifter iterations 0.
The 45 split by the one pass-2 step whose removal gives level 3:

- 26 (25 exact; n46 also needs the block split and another pass-2 step):
  the loop-depth recompute (`0x4f49dc` calling `0x54de60`, proposed
  `IRO_FindLoops`; see above): a word-size fifth-or-later parameter read in
  a loop, whose stack load moves relative to the loop's setup (with a
  counter, the counter's initialization swaps order and registers);
- 10: pass-1 CSE temp chains collapsed (the block-split mechanism above;
  func_02110504 differs only through the split);
- 3: expression propagation alone; 6: the second CSE call.

A word-size stack argument read in a loop is necessary for the first group
but not sufficient: 27 of 82 such functions break at level 3, against 19 of
1635 without it; `ldrb`/`ldrh` stack arguments break 0 of 6. No ROM shape
separates the broken ones, and the level-4 detectors ("Level 4 in the game
region, by absence") do not flag them, so telling them apart takes a
compile at both settings.

Every other direct read of the level byte (26 gates in all) tests `>0`,
`>1`, `<1`, `<2` or `!=0`, so it is the same at levels 2 and 4; none
tests 3.

**A field offset split by one address-mode iteration.** `add rX,rB,#K`
followed by a byte or word access `[rX,#N]` with `N >= 0x100` is what one
address-mode iteration leaves for a read-modify-write of a field (`o->f++`,
`+=`, `|=`, `-=`) inside a loop when `K + N` is not an ARM immediate: the
address is held before the loop, built low chunk first (`add #0xc3; add
#0x100`); iteration 1 folds the `#0x100` link into the `ldrb`/`strb` and
refuses `#0xc3` (`0x512510`: `0x1c3` is not an add immediate); the step's
rewritten store sets the retry flag (`0x512570`), and level 4's second
iteration folds the rest into `[rB,#0x1c3]`. On fixtures level 3, level 2
and `-O4` with one iteration give the split; `-O4`, also with one IR pass
or propagation off, folds it. `-O4` also splits when nothing in the
function sets the retry flag (only `--`, `|= n`, `-= n` updates). Halfword
accesses reach only `0x01`-`0xfe` (`0x5120d0`), so `add #0x100` + `ldrh
[rX,#0xe8]` appears at every level and is not a sign. In the ROM the
byte/word form is in exactly func_02025338 and func_02026fa0 (no matched
`-O4` function has it): func_02025338 matched with `optimization_level 3`
and a goto loop `lb: o->b1f1++; lc: if (o->b1f1 != o->b1ef) goto lb;`
(claude, batch 1052), and func_02026fa0 went from 63 to 62 at level 3
alone (rnd) and to 49 with `p->t->s[p->b1f0]->hi` and a `u32` temp for
`mid1f2` as well (claude). A pointer to a sub-struct at `0x100` gives the
opposite split order (`add #0x100` + `[rX,#0xc3]`); the ROM order needs a
direct field access.

**Who holds the field address, and how it splits.** Four steps, the same
at every level from 1 up; none is the IR loop-invariant pass, and no
`opt_*` pragma reaches any of them (fixtures and traced compiles):

1. ExpandIR3 (`0x582dd0`, after the IR passes) turns `++`/`--` into `+=
   1`/`-= 1` (`0x583330`) and every op-assign `*A op= v` into `t = A; *t
   = *t op v` unless `A` is a plain object (`0x5830d0`, temp from
   `0x581cb0`). Instruction selection emits `add t,o,#F` and accesses
   `[t,#0]`. Plain loads and stores, `o->f = o->f + 1` and `t = o->f;
   o->f = t + 1` are not op-assigns and select `[o,#F]` directly.
2. Backend loop-invariant motion (`0x509cb0`, first call `0x471de3`, in
   CodeGen; gated by level above 0, a loop and, for an outer loop, a
   size limit, "Backend loop-invariant motion and unswitching") moves
   that `add` into the preheader, after the counter's initialization.
   Level 3 with
   that call NOPed equals `-O4` on all 9 loop fixtures: the `add` stays
   in the loop and step 3 folds it.
3. A peephole (`0x586320`, via `0x50ba40`) folds `add t,b,#K` into
   `[b,#K]`, with no range check, only within one block. So straight
   code folds at levels 2-4; at level 1 every statement is its own block
   and straight code splits too.
4. PCode expansion splits a constant that is not an immediate. A
   surviving `add` is split low chunk first (`0x50fcc0` with `0x5013c0`:
   `0x1c3` gives `#0xc3` + `#0x100`, `0x7f4` gives `#0x3f4` + `#0x400`).
   An out-of-range displacement is split high chunk first (`0x50e9c0`;
   limit `0xfff` for `ldr`/`ldrb`/`str`/`strb`, `0xff` for halfword and
   signed byte): `add t,b,#(D & ~limit)` + `[t,#D & limit]`. That is
   where the `add #0x100` + `ldrh [rX,#0xe8]` above comes from. The
   address-mode iterations fold what is left, as above.

On 289 matrix functions (4 types, 7-9 offsets, 11 forms), in a loop: a
byte/word update at a non-immediate offset up to `0xfff` splits low
first at levels 2-3 and folds at `-O4` (as above); beyond `0xfff`, two
adds + `[rX]` at every level; a halfword or `ldrsb` update at `0x100` or
more, `add rX,o,#F` (or two adds, low first) + `[rX]` at every level; a
halfword plain access or `h = h + 1`, high first at every level. A local
`p = &o->f` or a window `(u8 *)o + F` splits like `o->f++` (the user
pointer holds the address, so it sits where it is written, not after the
counter's initialization); `o->a[i]++` is not held. Global and stack
struct fields fold at every level from 1; level 0 folds nothing.

Matcher rule: a preheader `add rX,rB,#lo` with an in-loop `[rX,#hi]`
load-op-store is an op-assign on the field, at levels 1-3 with an add
update or at any level with `|=`, `-=`, `--`; the `add` after the
counter's initialization points to the direct field, at the pointer's
assignment to a local pointer (one observed pair). An in-loop `[rB,#F]`
there is `-O4` with an add update, or `o->f = o->f + 1` at any level.
High first (`add #hi` + `[rX,#lo]`) is a halfword or `ldrsb` plain
access, a byte/word plain access beyond `0xfff`, or a sub-struct pointer
at `hi`. Two adds low first + `[rX]` is a halfword or `ldrsb` op-assign,
a byte/word update beyond `0xfff`, or level 0. func_02026fa0's preheader
(`mov r7,#0; mov r6,#0x2000; add r5,r8,#0xeb; add r4,r8,#0x100`) fits:
the byte `add` after the counter is `p->b1eb++` held by step 2, and `add
r4,r8,#0x100` with `[r4,#0xe8]` serves the halfword field, split high
first. Checked on the draft (read only, this study; claude's explicit
`p->h1e8 = p->h1e8 - 2` scored 67 from 49): these come from
`p->b1eb++` and the `p->h1e8` reads, `= 0` and `-= 2`, and `match.py
lines` lists no
difference on them; its remaining score is elsewhere.

**Op-assign or explicit form** (16,360 generated functions: 15 lvalue
kinds, four widths, 14 operators and inc/dec, five contexts, value used
or not; at `-O4` + rotation off, under each draft pragma and at levels 1
to 3). Stop trying (identical at `-O4`, under every draft pragma set and
at levels 2 and 3): `x op= v` and `x = x op v` give identical bytes on a
global scalar, `o->f` at an immediate offset, a global or stack struct
field, `p[3]`, `ga[3]` and `*p`, for every operator and width, value
discarded or used; on a register local or parameter with a variable
operand (except `s16` `>>=`) or a single constant update (except `>>=`);
also `x += 1` vs `++x`, `x++` vs `++x` (not bit-fields), and `y = (x = x
op v)` vs `x = x op v; y = x`. Loop invariants, strength reduction and
lifetimes off never decide it. Where they differ:

- Register variables, through `IRO_PropagateSelfAssignments` (`0x56a3b0`,
  propagation on): only op-assigns qualify. Two constant updates of a
  narrow variable fold into one (`x += 3; use(0); x += 5;` gives one `add
  #8; and #0xff` after the call; the explicit form keeps two ops held
  across the call). A `u8`/`u16` `x >>= c` read once later becomes `lsr
  #c` with no mask (explicit: `asr #c; and #0xff`). `y = x++` sinks the
  increment past a call at levels 2-4; the explicit `y = x; x = x + 1;`
  sinks only at `-O4` with CSE on.
- `s16` `x >>= v` (variable `v`) on a register variable re-extends
  (`asr; lsl #16; asr #16`; `s8` `#24`). A constant `x >>= c` re-extends
  (`lsl #14; asr #16` for `c` = 2) only where self-assignment
  propagation does not substitute it: in a loop, an if-arm, with several
  reaching definitions, or with propagation off; in straight code with
  propagation on it gives a bare `asr #c`. `x = x >> c`, `x = (s16)(x >>
  c)` and `return x >> c` give a bare `asr` under every setting. Cause:
  ExpandIR3 (`0x582dd0`) rewrites each statement with a tree matcher
  (`0x585a00`: label `0x585090`, then reduce `0x585400`), whose
  conversion action `0x584720` gives `(s16)((int)x >> k)` the narrow
  operand and type when the shift's operand is a narrow integer of the
  same signedness; codegen then has no conversion to narrow (`0x4f6a70`).
  It also drops `& 0xff`/`& 0xffff` under a narrowing to that size. The
  op-assign is expanded (`0x5830d0`, itself a reduce action) into fresh
  nodes after labelling, which reduce does not revisit, so its
  conversion narrows (inferred from the new nodes' state 0 and the
  reduce code); the IRO substitution's conversion exists before
  ExpandIR3 and folds. Not folded: `(x >> k) + 1` (shift not the
  conversion's child); `u8`/`u16` `x >> k`, an `int` (signed) shift
  (`asr; and #0xff`, either form); `<< + | ^` (both forms re-extend).
  `x = (u32)x >> c` on `u8`/`u16` gives a bare `lsr`. Matcher: an
  `s8`/`s16` value re-extended right after `asr` is `>>=` (or an
  expression between shift and cast); a bare `asr` is `x = x >> c`, a
  cast, a return or a straight-code constant `>>=`; a bare `lsr` on a
  `u8`/`u16` is `(u32)x >> c` or a constant `>>=` read once (above).
- A variable-index narrow element with a variable operand and `+ | & ^`:
  `p[k] op= v` gives `add rD,rLoad,rV`, the explicit form `add
  rD,rV,rLoad` (the front end swapped `p[k] + v`); registers only.
- A global struct bit-field in byte or halfword storage: op-assign, `++`
  and `--` load `ldr rB,=gb+4` and access `[rB]`; the explicit form
  `ldr rB,=gb` + `[rB,#4]`.
- An unsigned bit-field `o->bf--` with the value unused gives `add
  #0xff` (`u8`; `add #0xff; add #0xff00` for `u16`); every other
  spelling gives `sub #1`.
- Smaller cases: `y = o->f++` in a loop on a narrow field adds a `mov`
  copy of the old value; `d[k++] = v` copies `k` before the step
  (`d[k] = v; k++;` does not); with CSE off an op-assign on a stack-passed
  index reloads it after a call; with propagation off `p++; use(*p);
  p--;` uses writeback (`[r4,#1]!`).

## Backend

**Head copies of an if/else.** `0x502ee0` (only caller `0x503200`, called
twice from `0x503c10`) moves an instruction that heads both arms of a
two-way branch into the parent block: call 1 (`0x503c35`, ARM at level 2
or more, before if-conversion `0x503060`) and call 2 (`0x503cc8`, every
level, after the branch cleanups). Each call moves at most one equal arm
head (a plain register copy included) and at most one further
rematerialisable instruction such as `mov rX,#imm`. Both run after
register allocation, so they compare physical registers; the arms must
have one predecessor each and the same loop weight. So two equal register
copies heading both arms are both hoisted at `-O4` by a single test, and
with an `&&`/`||` chain (`cmp; cmpne` or `cmpeq` before the branch) only
the first is, because at call 1 the else arm has two predecessors. A ROM
with the first copy above the branch and the second heading both arms
after a single plain `cmp` comes from one of two shapes (below).

An extension kept in both arms (func_02094eb4; fixtures, then the
game). The ROM keeps `lsl; asr` of an `(s8)` value in both arms of an
if/else whose arms each run a loop, while a copy's `lsl`/`asr` pair is
hoisted above the branch. With loop invariants on, the IR pass puts
the extension in the arm's head block, it interleaves with the copy's
pair and both `lsl`s are hoisted. With `opt_loop_invariants off` the
IR leaves it in the loop and backend LICM, which that pragma does not
reach, moves it into a fresh preheader block (`0x505960`). With the
copy (`cur = c;`) written at the head of each arm, the copy's pair is
hoisted and the extension stays in both arms; with the copy before the
`if` and the arm head empty, the extension is hoisted. Inferred, not
dumped: `0x502ee0` compares only the arms' head blocks and does not
reach the separate preheader once the head holds the copy. Without
`opt_lifetimes off` the instructions are the ROM's but the registers
rotate: each arm's `cur` web is its own vreg of degree 11, coloured
after three other values into ip; lifetimes off merges the webs into
one vreg of degree 14 or more, coloured in a later sweep before them,
and takes r0 as the ROM's does ("What lifetimes off adds").
`optimization_level 2` instead of the two pragmas leaves 10-11 rows
off. A whole-function fixture of the draft's shape gave our 112 words,
registers included, and with the edits the ROM's 108 apart from its
own immediates: func_02094eb4 matched (claude; "The unmatched game
drafts", second round).

**One copy hoisted after a single compare** (641 generated fixtures and
75 follow-up runs).
Two shapes give it; every other single-test form hoists both copies or
none (47 condition kinds in plain if/else, goto layouts, `return` in one
arm, `?:` copies, if/else in a loop):

- S1, a single-case switch written case first: `switch (v) { case K:
  <arm 1> break; default: <arm 2> break; }`. The dispatch emits `cmp
  v,#K; beq case` and a block holding only `b default`; call 1's equality
  test (`0x502970`) rejects that branch as an arm head, so nothing moves;
  the branch cleanup `0x5034b0` (call at `0x503c95`, in the fixed point)
  then inverts the test to `bne default` and deletes the jump block, and
  call 2 moves exactly one copy (with that call NOPed, nothing is
  hoisted). It holds for parameters, globals, narrow fields, call results
  and masked or shifted values, for K = 0, 1, -1, 1000, at `-O4` +
  rotation off, level 2 and level 1; in Thumb nothing moves. Written
  default first, or with two cases, it does not. The final branch is
  always `bne` to the default arm (the inverse of the dispatch's `beq`),
  with the case arm falling through; no switch form gave `beq`, nor did
  a case value meaning "nonzero" (a 1-bit field, `& 1`, `>> 31`; a
  materialised bool turns the copies into `mov #0`).
- S2, a plain `if (c)` whose arms, after the two equal copies, also start
  with an equal load consumed in the arm's first block (`if (s->f)
  tick();`, `p = *s->q;`): call 1 moves the load, which schedules first
  (inferred: it lies on the longer dependence path), call 2 moves copy 1,
  and copy 2 stays. At plain `-O4` with rotated loops the guard's
  loop-bound load plays that role by itself. A load with no consumer in
  the block schedules after the copies, and both copies are hoisted.

Plain if/else with copy-and-`goto` arms gives a third form: call 1
hoists the first copy, then if-conversion (`0x503060`) predicates the
other arm (`movne; bne`), so call 2 finds no diamond. Rule: ROM `bne` to
the second arm with the first arm falling through, S1; another equal
instruction hoisted as well, whose consumer still heads both arms, S2.
On the game (rnd): func_02035660 with `switch (x) { case 0: <else arm>
break; default: <then arm> break; }` gives the ROM's one-copy-hoist
hunk but with `bne` for the ROM's `beq` (score 8 -> 7); no shape gives
`beq`, so its condition is an open residual. Its unpredicated arm
(`beq; mov r6,r4; b`) fits S1's jump block, where call 1 hoists nothing
and if-conversion sees no convertible arm (inferred).

**Shifter operands and u16-pair packs** (fixtures, ARM, game setting;
the limit-1 levels give the same). Shifter-operand propagation
(`0x511ec0`, driver `0x591870`) takes candidates from `0x5110d0`: an
ARM `mov` in any shifter form (after expansion every C shift and
zero-extension tail is one), not volatile or side-effecting, with a
virtual destination; not `movs`, `mvn`, a negation or a multiply
expansion. The use predicate `0x511160` must accept every use; the
driver asks them in list order and stops at the first refusal (all or
nothing). A use accepts only while its operand 2 is a plain register:
a data op (`add adc and bic eor orr rsb rsc sbc sub`, S forms), the
candidate in either operand; `cmp cmn teq tst mov mvn`, operand 2 only;
a word `ldr`/`str` `[rB,rI]`, the candidate as base or index with a
constant shift (not `ldrb`/`strb`/`ldrh`/`strh`, never the stored
value). It refuses a copy of the shift (call argument, return value),
`mul`, a shift of the shift, an immediate operand 2 (`t + 5`, static
reading), a register Rm/Rs written between, and, in another block, a
candidate not available at the block's entry (a shift in one arm used
after the join); other blocks, calls between, loops and both arms are
fine. Candidates are tried in block, then instruction order
(`0x591830`); the first whose uses all accept takes operand 2 of each,
swapping operands when it was Rn (`sub`<->`rsb`, `sbc`<->`rsc`:
`(b<<3) - a` is `rsb r0,r0,r1,lsl #3`). A later candidate meeting a
taken slot refuses and sets the retry flag, and the next iteration
refuses it again (operand 2 is now shifted; "Backend propagation
iterations" has the limit-1 fixtures). What the pass leaves, the block
peephole `0x587910` (via `0x50ba40`) folds per use,
inside one block, the right operand's shift first (else, for `adc add
and eor orr sub rsb sbc rsc`, Rn's, swapped), keeping the `mov` while
anything else reads it; it does not fold when the shift's destination
is its source after coalescing (`lsl r1,r1,#3`). A `cmp` whose Rn is a
same-block shift folds with the condition reversed. So the "shift
always takes the shifter slot" rule ("Propagation off when only order or
registers differ") is the one-shift case. Matcher (fixtures):

- Two shifted operands of one op: the shift first in pre-schedule
  instruction order takes the slot; in one expression the left
  operand's (`(a<<2) + (b<<3)` gives `lsl rB,rB,#3; add rD,rB,rA,lsl
  #2`); single-use named temps are pasted at their use. A shift with
  2+ accepting uses keeps the slot in all of them; one refusing use
  (stored value, argument, return, byte or halfword access, shifted
  again) hands it to the next shift.
- A kept `lsl` with a folded use in the same block (`add rD,rA,rB,lsl
  #k ... lsl rT,rB,#k; str rT`): the same `t` also stored as a value.
  `lsl rX,rX,#k` then `add rD,rY,rX`: `t` also an argument or return
  value and its source dies there.
- `lsl rT` kept with `cmp rT,rA`: `t < a`; `a > t` folds.
- In a loop, `add rX,rY,rInv,lsl #k` each iteration: an invariant `t =
  b << k` with only accepting uses; a hoisted `lsl rT` + in-loop `add
  rX,rT,rY`: the same `t` also stored, passed or returned.
- `lsl rT,rK,#2` kept with `ldrb`/`strb [rP,rT]`: a byte access in
  another block (in the same block the peephole folds it). `lsl
  rT,rI,#1; ldr [rP,rT,lsl #2]`: `p[i << 1]` on a `u32 *`.
- `a & ~(b << k)` is `mvn rX,rB,lsl #k; and`; `a & (~b << k)` is `mvn;
  and ...,lsl #k`. Stop trying: `bic` with a register operand, `ror`/
  `rrx` operands (no C spelling found), a shift into a halfword access
  or a stored value.

A u16 pair packed into one word, `lo | hi << 16`, comes in two forms:
A, `orr rD,rLo,rHi,lsl #16` (the lo zero-extended by its own `lsl #16;
lsr #16`), and B, `orr rD,rHiSh,rLoSh,lsr #16` (the hi shifted by its
own `lsl #16`). Both halves end in a shift `mov`, so the form is which
comes first in instruction order: A when the hi's `<< 16`, B when the
lo's `lsr #16`; it is not a tree difference, and with the pass skipped
(a patched copy) the peephole gives the opposite forms. Order inputs:
statement order; the left operand before the right; a named temp at its
definition, a pasted single-use temp at its use; with CSE on, CSE temps
are inserted before the statement, the right operand's first; with CSE
off only same-block repeats are shared, not across a call. Spellings
(`hi` = `(u32)(u16)y << 16`, `lo` = `(u16)x`; levels 2 and 4 the same):

| spelling | CSE on | CSE off |
|---|---|---|
| single pack `hi \| lo` (also as a macro) | A | A |
| single pack `lo \| hi` (also `& 0xffff`, `s16` halves) | B | B |
| lo shared by two packs, hi first / lo first | B / B | A / B |
| hi shared, hi first / lo first | A / A | A / B |
| 2x2 quad (both shared; inline or an inline packer), hi first / lo first | B / A | A / B |
| named lo with 2+ uses assigned before the packs | B | B |
| named shifted hi `h = hi;` assigned before / after the lo | A / B | A / B |
| u16 parameters; a costlier lo (`(u16)(a + b)`, swapped right) | A | A |
| constant hi (`sub rK,rZero,#0x20000` with a zero live) | B | B |

A lo with another, non-`orr` use (also stored alone, or `l | 5`) gives A
even when defined first (all or nothing). Single-use `u32` temps for the
halves act like the inline order; `u16`-typed locals with two uses act like
inline expressions with CSE on and give B with CSE off (inferred:
propagated and shared again). A union or struct of two `u16` gives no `orr`
(`strh; strh; ldr` through the stack). func_020508f0's ROM has 14 A and 2
B, the B being its constant-hi `-2` packs, as the table gives. On the game
(claude): func_020508f0 with its texture-coordinate packer spelled hi first
went 239 -> 224 (kept; then 216 at exact size with the second round's type,
inline, hi-first G3_Vtx and early-subtract edits, "The unmatched game
drafts"; the draft is now 180, claude); func_020d52e0 with named
pre-shifted halves assigned before the lo, and lo first at its two B sites,
closed its size gap at 160. A search (propagation off, `c3` as `u16`) then
reached 130, with a size gap again; the second round's edits closed it at
114, and the draft is now at 46 (claude; "The unmatched game
drafts", second round); func_020a42d0 gained nothing.

**Backend pass order.** CodeGen (`0x471850`, Ghidra 75715-75939), in
execution order (the call sites' address order differs): statement code
generation (block cut `0x4ffc90`); the merge `0x502290`; local CSE
`0x505100(0)` (`0x471a7d`); backend LICM `0x509cb0` (`0x471de3`); local
CSE again (`0x471adc`, gated by `0x63aa98`, seen only in loop
fixtures); dead-instruction deletion `0x509d00`; coalescing `0x50b610`;
peephole `0x50ba40`; PCode expansion `0x511080`; LICM and unswitching
again (`0x471baa`); local CSE (`0x471e39`); shifter and address-mode
propagation (`0x511ec0`, `0x5134f0`); coalescing; peephole; the first
schedule `0x4ff8c0`; colouring `0x513ca0` (per round a rebuild with
coalescing `0x50ad60`, colour `0x513930`, then spill `0x592c50` or
rewrite `0x513b00`); local CSE `0x505100(1)` (`0x471caa`); peephole;
frame `0x4fd380`, tail `0x4fbf70`, conditional and branch optimisation
`0x503c10`; the final schedule (`0x4ff8c0` again). CSE call sites are
as the hooks log them. If-conversion (in `0x503c10`) comes after every
CSE call, so for CSE an if-converted diamond is a join like any other,
and the final scheduler works on the merged, predicated block: where a
`mov rX,#K` sits relative to predicated code does not show which side
of the join its statement was. After the first schedule, instructions
are deleted only by allocator coalescing, same-colour copies
(`0x513b00`), spilled rematerialisable definitions (`0x592c50`),
post-allocation CSE of reads, copies and constants, the compare-to-zero
fold `0x587354`, ldm/stm pairing `0x58c2d0`, head and tail moves and
branch cleanups. None deletes a store from the middle of a block, so a
store present at the first schedule reaches the final code (fixtures).

**Extension peephole.** The peephole `0x50ba40` (first call
`0x471b1d`) walks each block backward with a live set, deletes dead
pcodes and runs per-opcode rules (read in the binary; fixture table
before and after the call):

- `& 0xff` / `& 0xffff` become byte/halfword zero extensions, always
  (`0x585fb0`).
- An extension whose source is a load of the same width in the same
  block, the load's result not used between them nor live after,
  becomes a copy, and the load takes the extension's signedness
  (`0x586030` byte, `0x5860f0` halfword): `(s8)` of a `u8` load gives
  `ldrsb`, `(u8)` of an `s8` load `ldrb`. This is the extension that
  counts at the first LICM call and leaves no trace ("Backend
  loop-invariant motion and unswitching").
- A byte zero extension of `0xff - i` becomes a copy with no check of
  the operand (`0x5861b0`): `gi = (u8)(0xff - i);` with an `int i`
  compiles to `rsb r0,r0,#255; str` without the `and`, wrong for `i`
  outside 0-255.
- A halfword sign extension of a right shift by more than 16 becomes
  a copy (`0x586cb0`); `(s16)(x >> 16)` keeps it.
- A byte store takes the source of any in-block extension, a halfword
  store only of a halfword one, when the extension's result is dead
  after and its source not redefined between (`0x586d40`).

Kept (fixtures): `& 0xff` or `(s8)` of a `u16` load, `(u8)` of a
compare result, an extension of an extension, `(u8)(x >> 24)`, `& 0xff`
of a `u8` parameter. A byte load's `& 0xff` whose value has another use,
and `(s16)`/`& 0xffff` of a byte load, survive this call and are gone
after the second peephole (rule not located).

**Backend loop-invariant motion and unswitching.** `0x509cb0` runs
twice: `0x471de3` before PCode expansion, `0x471baa` after it. Each call
runs LICM over the loop tree, inner loops first (`0x509c80` ->
`0x509af0`; invariance `0x507bf0`, move check `0x5089b0`), then, with
`optimize_for_size` off, loop unswitching (`0x5099a0` -> `0x509280`;
PPC `simpleunswitchloop`, correspondence inferred). Nothing runs LICM
after the second call's unswitching. The move path has no
register-pressure check (a fixture hoists into 10 registers),
`opt_loop_invariants off` does not reach it, a call in the loop does not
stop it, and a fresh preheader block is always inserted (`0x505960`).

- Unswitching (fixtures, propagation off; on func_020de878 it had to
  go): one goto loop storing
  `o->kid[i]->f = flag != 0 ? z : one;` (or `if (flag != 0) v = z; else
  v = one;` then storing `v`: the same bytes) gives a preheader `cmp
  rF,#0; beq L2test; b L1test`, one loop per arm, and each loop keeps
  its `lsl rX,rV,#31`. At both LICM calls the select's result has two
  definitions in the loop, so the shift is not invariant; the second
  call's unswitching then moves the invariant compare out and copies
  the loop, and no LICM follows. With `0x471baa` NOPed one loop with
  `movne; moveq; lsl` stays; with `0x471de3` NOPed the bytes do not
  change. Two loops written out, or an if/else with the store in each
  arm, hoist both shifts. Not unswitched: a loop with a call, a rotated
  `for`. Requirements (code read): an innermost loop with no call; a
  header ending in a conditional branch into the loop whose layout
  successor is outside it (test at the bottom); the compare feeding it
  invariant and unconditional (`0x585e80`); both paths rejoining
  (`0x5091f0`).
- The size gate `0x585ee0`: `0x509af0` skips a loop that has inner
  loops, a weight (`+0x50`) of at most 8 (depth 1) and 33 or more
  counted pcodes. Calls, branches (`BRA` included), ALU, load, store
  and extension pcodes count; copies, constants and address loads do
  not (`0x501000`). Inner loops (weight 64) always pass. On fixtures a
  top-tested outer loop with two inner goto loops counts 33 and keeps
  its shift, table address and zero inside (the ROM's func_020f2d3c
  form); bottom-tested it counts 32 and all are hoisted: the latch `b`
  is the 33rd. Spellings that keep the bottom test (`goto cond;` before
  `cond:`, `for`/`while` with `break` or `continue`, zero arguments
  copied or literal) all count 32.
- One counted pcode that leaves no trace (fixtures, compared with the
  gate forced closed on the 32-count loop): a redundant byte extension
  of a byte-load result in an inner loop's body, `m = r->c & 0xff;`
  into a `u8 m`, or the load into an `int` (`unsigned`, `u16`) temp
  then assigned to the `u8` (`t = r->c; m = t;`, `if ((u8)t == m)`,
  `u = r->c & 0xff; if (u == m)`). It is an extension pcode at the
  first LICM call (`0x471de3`), so it counts: 33, and the outer loop
  keeps its invariants. Dead-instruction deletion `0x509d00` and the
  coalescer run before the peephole `0x50ba40` (call `0x471b1d`),
  which rewrites the extension of the load's register into a copy
  (observed in hooked snapshots; rule `0x586030`, "Extension
  peephole"); a
  later coalescing removes the copy, so the final bytes equal the
  forced-closed version's (every working construct, plain and
  struct-member fields). The second LICM call then counts 46, as the
  forced-closed version does. Each one adds exactly 1 (two give 34,
  same bytes). Fails: a cast written on the load (`(u8)r->c`,
  dropped by the front end: 32);
  a branch to the next statement, a compare that folds, a dead result,
  `p = &tab[n]; *p = k` (32; the `char *` cast form 31); `& 0xff` on a
  register value (counts, but the `and` stays); `(r->c & 0xff) == m`
  (counts; two registers swap); a `?:` or if/else select (counts with
  an extra branch; a `movge; mov` stays); `% 256`. A halfword field
  acts the same (fixtures: `m = h->c & 0xffff;`, `(u16)t == m`, a
  signed `(short)(h->c & 0xffff)` count 33 and give the forced-closed
  bytes), except that the plain `int` temp `t = h->c; m = t;` swaps two
  registers; `& 0xff` on the halfword load counts 34 and keeps an
  `and`. On the game (claude): func_020f2d3c's bottom-tested outer loop
  scored 48 and matched with `v = func_020f21b8(i)->b2 & 0xff;` added
  in loop 1 ("The unmatched game drafts", second round).
- The unmatched drafts against the gate (all 92 compiled with a hooked
  copy that forces the gate open or closed at either LICM call, six
  modes, each changed object scored): 37 drafts change under some
  flip and none scores lower, so none is on the wrong side of the
  gate. The outer loops nearest the threshold (30-37 counted pcodes)
  are already on the ROM's side. Our compiles unswitch only in
  func_020de878, and no ROM-only pair of loops with equal bodies
  exists. Each instruction's loop depth (registers masked) matches the
  ROM's in 69 of 92 drafts; of the other 23 only func_02041af8's `mov
  #3` is an LICM site, and forcing its gate open hoists it but spills
  a value the ROM keeps in a register. Where the ROM re-emits a
  constant in a loop and our LICM hoists it into a register (two
  drafts), the ROM holds one more long-lived value in that loop: a
  spilled rematerialisable value, not a skipped hoist (inferred from
  the asm; the rule is in "Spill choice and rematerialisation").
- Hoisted values keep their numbers (binary read of the move path;
  fixture dumps). For an invariant pcode that passes the move check
  `0x5089b0`, `0x508cb0` makes no allocation call and checks that the
  value's definition record (`0x63a6c8 + vreg * 10`) points at this
  pcode; its two calls `0x4f8820` and `0x4f8870` read as unlinking the
  pcode and appending it to the preheader (inferred from the
  pseudocode, not opened). So a hoisted constant keeps the number code
  generation gave it at its statement, and the order in which LICM
  visits loops cannot change a number. On a whole-function fixture of
  func_020866b4 each of its three loops has its own three `0xf` clamp
  constants, numbered at the three clamp assignments in code order,
  with no reuse across loops or clamps (the ROM also has three per
  loop); the `mov rA,rB` copies between them are made after colouring
  (absent from the colouring graph). Each loop's base, a pool load,
  numbers above every temp. What then orders a loop's constants
  against its body is in "Colouring order and the 8-clique rule"
  (hoisted constants and the loop's own values).

Matcher rules: two loops with identical bodies differing in one source
register, entered `cmp X,#0; beq; b`, with invariant work still inside
both and no call, are one loop storing a select on X. An outer loop
containing loops that keeps a shift, address or constant our build
hoists is the size gate, not loop invariants off; one counted pcode
more or less flips it. When the layout already matches, add a
redundant `& 0xff` on a byte load inside it (above), not a cast on the
load.

**Scheduler tie-breaks** (fixtures; first-schedule picks read from
hooked dumps).

- Loop-entry rank ties. An invariant op the IR loop-invariant pass does
  not take is still hoisted by backend LICM, into its own preheader
  block: the first schedule sees it apart from the constants before
  it, the blocks merge later (`0x4f8c40`), and the after-allocation
  reschedule keeps program order. What the IR pass takes (`mask & K`)
  lands in the constants' block, where rank 2 beats a constant's 4 and
  goes first. So `opt_loop_invariants off` turns `and; and; mov rZ,#0`
  into `mov rZ,#0; and; and` (same instructions, other registers) when
  the mask stays live after the loop; it acts function-wide
  (func_020f28a0 18 -> 51). A pointer add `p + K`, which the
  IR pass refuses, shares a load's block when written in the preheader
  and wins the rank tie (func_ov004_02134948: the `add` 2 against an
  `ldr` 3, where the ROM has the load first). Written at the loop
  body's top it is hoisted by backend LICM and flips, but two registers
  swap (fixtures, and an earlier game try): the variable's copy is
  propagated away and the hoisted temp, numbered above the other value,
  takes its register. Written in the loop-test block (just after the
  test's label, before the compare) it is hoisted into its own
  preheader block after the block holding the load; the blocks merge
  after the first schedule and the after-allocation reschedule keeps
  program order, so the load comes first, and the add writes the
  variable's register directly with no copy in the loop (fixtures: the
  ROM's instructions in the ROM's order). Inferred: defined in that
  block and read in the next, the variable survives and coalesces with
  the hoisted add, keeping its number below the other value's.
  func_ov004_02134948 matched this way, 2 -> 0 (claude; "The unmatched
  game drafts", second round). A label, an empty `if` or statement
  order does not split a join block's rank tie; constants repeated at
  the end of both arms are tail-merged after allocation but change the
  arm code.
- A record copy split from what is computed from it. func_0205b37c
  copies a three-field record to a local before a loop, then reloads
  two fields from the stack and subtracts them from targets. In ours
  the copy, both reloads and both subtractions are one first-schedule
  block; one field's chain (load, store, reload, subtract) is taller
  than the next field's, so the loads go in field order 1, 3, 2, the
  base dies at the third load, and that load takes the base's register
  (the ROM: 1, 2, 3, the base dying at the last). With `#pragma
  opt_loop_invariants off` and the reloads and differences written in
  the loop where they are used, backend LICM hoists them (with the
  divide constant) into a preheader block of their own; the copy block
  then holds only loads and stores of equal height, the tie goes to
  input order, and the blocks merge after the first schedule, giving
  the ROM's interleaving after allocation (observed in first-schedule
  dumps of a whole-function fixture: 181 of 181 instructions equal to
  the draft's with registers kept before, to the ROM's after,
  relocations equal). Both halves are needed: the pragma alone changes
  nothing, and the in-loop reads with loop invariants on are hoisted by
  the IR pass into the copy block and renumber the function (51 to 75
  rows off the ROM on the fixture). Moving only the differences or
  only one field into the loop, or reordering the statements, does not
  reach it. Game: 4 -> 0, matched (claude; the inline `(s16)` start
  terms in the loop, the unused locals dropped).
- Call-argument moves. The first schedule's input is `mov r0,#K; ldr
  r1,=tab; mov r2,#K; mov r3,r0; bl`. Code generation loads each constant
  argument separately (`0x4f6270`, static reading). The repeated zero
  becomes a copy before the first schedule, also with CSE off (backend
  local CSE `0x471a7d`, "Constants: a copy or a new `mov`"; inferred for
  this case). Without register pressure the picks give r0, r1, r3, r2 (the
  copy, rank 0, beats the constant); in pressure mode r0, r1, r2, r3 (equal
  pressure, input order). With that copy in the block neither mode puts
  `ldr r1` before `mov r0`: without pressure `mov r0` uncovers the copy, in
  pressure mode the costs tie and `mov r0` is first in the input.
- `ldr r1` first. Without a copy of r0's constant, a pool load before a
  constant `mov` is height (the load's latency 2 against 1) and common:
  free `ldr r1,=X; mov r0,#K` windows in matched code are 156 r1 first, 20
  r0 first (matched objects read); in pressure mode input order puts r0
  first. With the copy (`ldr r1,=X; mov r0,#K; ...; mov r2|r3,r0`, nothing
  between forcing it) the ROM has exactly two sites, func_ov003_02137820
  call 6 and func_ov005_0213563c call 3; every matched `(0, tbl, K, 0)`
  call is r0 first, and the other r1-first copy windows have the previous
  call's result stored in between. Spellings that keep the inline DAG
  change nothing (string literal, varargs, K&R, narrow or pointer
  parameters, enum, `NULL`/`0u`/casts; with propagation on, the table or
  the zero in a local, `f(0, p = tbl, 3, 0)`). What changes the input
  (fixtures): `opt_propagation off` with the table as its own statement, `p
  = tbl; f(0, p, K, 0);`, whose input is `ldr r1 | mov r0 | mov r2 | mov
  r3,r0`. A pressure pick then takes `ldr r1` (equal cost, first): `ldr r1;
  mov r0,#0; mov r2,#K; mov r3,r0` (the ov005 order). A pick without
  pressure still takes `mov r0` (uncovers). If the 100-pcode cut ("Pass 2
  moves scheduling-block splits") falls between `p = tbl;` and the call,
  `ldr r1` ends the old block and the new one starts without pressure: `ldr
  r1; mov r0,#0; mov r3,r0; mov r2,#K` (the ov003 order). Within one block
  the ov003 order is not reachable (inferred from the cost: no pick in that
  window ends a value, so pressure cannot drop between the `ldr` and the
  r3/r2 pick). Rule: r2 before the copy, a pressure pick; the copy before
  r2, a cut before the call. On the game func_ov005_0213563c first lost
  score with this spelling (2 -> 14). A whole-function fixture (222 of
  222 instructions register-exact with the draft, every first-schedule
  decision equal in all 39 blocks) showed why: the draft passes a
  constant held in a local, `one = 1;`, and under propagation off that
  is a load and a copy; the copy after call 3 sits in the request block
  and is deleted after allocation, so the block is rescheduled after
  allocation, where there is no pressure mode, and `mov r0` goes first
  (it uncovers the `r3` copy). With the literal `1` passed in the six
  calls the block keeps its first schedule, whose pressure pick (equal
  cost, input order) takes the table load first: the ROM's 222 words,
  relocations equal. Matched with the three steps together (claude,
  2 -> 0); the literal alone, or with the table statement but
  propagation on, leaves 2. func_ov003_02137820 matched with it
  (claude, 5 -> 0). Its evidence was
  a whole-function fixture: 780 of 780 instructions equal to the draft's
  with registers kept, statement counts equal to the draft's at every
  cut. Propagation off alone gives identical bytes, relocations and pool
  included. Call 6's table alone as `p = tbl;` (+1) also does: `p =` is
  entered at 94, the cut stays before call 7, and in this context the
  small fixtures' pressure-pick order does not appear. With one pointer
  local `p` for the tables of the eight calls before the stored results
  (+1 each), call 6's `p =` is entered at 99 and its call at 101, so the
  cut falls between them: the ROM's call 6 and call 9 orders, 780 of 780
  instructions equal to the ROM's, relocations as before (pool order
  kept). Routing the later,
  stored calls too moves a cut there that has no slack (6 rows off).
  With propagation on no construct tried placed the cut (labels,
  `do {} while (0)`, `if (0)`, `?:`, a static inline loader: the copy
  is propagated). Whether the original had propagation off there, or
  another construct keeps the address in its own statement with
  propagation on, is open.
- Pressure mode starts where the live count reaches the limit (below):
  in func_0207c7a0's deciding block (xray dump of the draft) the
  deciding pick is the last before pressure mode, where rank decides (a
  field load, 3, over a pool load, 4); as a pressure pick, input order
  would give the ROM's order. No spelling holds one more value live
  there without new instructions.

**Register-pressure mode** (first schedule only; hooked dumps of
fixtures and observer runs of the unmodified drafts). The reschedules
after allocation never use it (`[0x63a364]` is 0 there).

- State, set once per block by `0x4fe750` (called from `0x4ff750`
  before the DAG is built; class 0 only): the limit `0x61667c`, from
  `0x4fe3d0`, is the number of real registers whose allocation state
  is 0 (sp and pc excluded): 14 in all 735 blocks measured. Per
  function `0x4fe1d0` clears the states and `0x5269b0` reserves sp,
  pc, r9 under `#pragma PID` (13), r9 and r10 under
  `pace_native_object` (12), and the frame register for `__alloca` or
  a variable-length array (13); leaf or not, frame size, argument
  count and saved registers do not enter (fixtures; an `asm {}` block
  14). So it is 14 in every ARM function without those. The live
  count `0x616680` starts as the block's live-in count (r0-r3 count
  when live-in). `uses[v]` (`0x616678`) is v's live-out bit plus its
  register-use arguments in the block.
- Decided per pick, not per block: `0x4ff590` asks `[0x63a364] != 0`
  and `0x4fea00` (limit <= live) on every call. After every pick
  `0x4fe910` updates the state: each use argument decrements `uses`
  and drops `live` when it reaches 0; each def argument that is not
  also a use, with `uses != 0`, adds 1. So the mode turns off at the
  pick whose last uses take `live` under 14 and back on at the next
  def that outlives its pick. On the 15 registers-class drafts 144 of
  684 blocks have pressure picks, 101 start in it, and there are 50
  off-to-on and 13 on-to-off switches.
- Pick: among the ready nodes in input order, the first is kept unless
  a later one has a strictly lower cost `0x4fea30`; deadline,
  uncovers, height and rank are not consulted. With `e = max(1, live -
  limit)`: `cost = 16 - (1 + e)` for each use argument whose `uses`
  reach 0 at this node `+ e` for each def-only argument still used
  later (state-2 registers skipped; a register used twice counts per
  argument). A node that ends values is preferred, one that starts a
  value used later avoided; one with neither costs 16. Of 390 pressure
  picks with two or more candidates, 292 were cost ties (input order
  decided) and 168 differ from the ordinary pick.
- A call does not end a first-schedule block: its r0-r3 are use and
  def arguments, an argument register whose last use is the call
  leaves `live`, the def side of a register the call reads adds
  nothing, and r0 stays live when the result is read.
- So the argument count is part of the live count: a def of an
  argument register the call does not read adds 1 when that register is
  used later in the block. On func_ov008_021389e8's entry (one 69-node
  first-schedule block of clear-then-set groups and calls, no 100-pcode
  cut) each argument `mov`/`ldr` into r0-r2 adds 1 until the
  register's last use, and the first call adds 2 (r1, r2) with one
  argument, 3 (r0 too) with none. The draft passed an argument to a
  callee defined `void f(void)` (twelve other drafts declare it so).
  With the argument the count is 13 when one group's `mov r1,#0` is
  picked, an ordinary pick (on deadline), and the group's address and
  -1 take r2/r3. Declared and called without it, the count reaches 14
  one pick earlier: the group's store becomes a pressure pick (it ends
  two values, cost 12) and the tied picks of the next group (input
  order) give the ROM's r1/r2. The `bl` is unchanged (the ROM's r0 still
  holds the value there). The counts equal every pressure-pick cost in
  the draft's dump. A whole-function fixture gave the draft's 151 of 151
  instructions before the edit (42 of 69 pressure picks, as in the
  draft) and the ROM's after (45 of 69). Game: 5 -> 0, matched
  (claude). `attempts.tsv` read that group as needing pressure mode off;
  it stays on, and only the pick order changes.
- The model reproduces every decision: 785 of 785 on 51 fixture blocks and
  684 of 684 first-schedule blocks (4,634 decisions) of the 15 drafts;
  without pressure mode the before-allocation model reproduces 645 of the
  684, and the 39 misses are all pressure-mode blocks. Its inputs are
  schedule-time liveness and arguments; the colouring dumps (post-spill
  pcode) do not give them. xray does not have it yet.
- Program order at a tied pressure pick. func_020866b4's three inner
  loop bodies are one macro, each a run of three colour channels:
  extract a field, multiply a table entry by a count, add and clamp.
  The first body's first-schedule block has 29 pcodes, 8 of them
  pressure picks (an observer run of the unmodified draft and a
  whole-function fixture with every vreg equal to the draft's give the
  same picks). Eight values are live into it, and the ROM's loop holds
  eight too (read from its registers); inside the block only three are
  read, all live out, so the count is what matters. The model, run
  over every interleaving of the nine statement chains (an extract, a
  product and an add per channel) with 6 to 14 values live in, the
  ROM's colours held fixed (241,920 runs), gives the ROM's order in
  728, all at 8 live in; a search over arbitrary input orders finds it
  at 8 only. So the live-in is the same and the input order differs.
  The deciding pick is a pressure pick at 14 live where the first
  channel's `(u8)` truncation (a pcode deleted later) and the other
  channels' multiplies tie at cost 15; program order breaks the tie,
  ours has the truncation first, and the ROM's order needs a multiply
  first. Every input order that gives the ROM's puts a product chain
  before the second channel's extract. Inferred caveat: colours come
  from the graph the first order builds, so the set filters spellings
  and does not predict a score.
- Operand order sets the input order (fixtures). For an add of an
  extracted field and a scaled product, the extract's code is
  generated first when the product is written inline (in either
  operand order), when the product is held in a local written as the
  right operand, and with `+=`. Held in a local and written as the
  left operand (`a = prod + x;`, also with `(u8)` on the field) the
  product comes first, wherever the local's assignment stands and
  whether it is `s32` or `u32`. No other construct found puts a
  product before its extract.
- On func_020866b4: the b channel's product held in `s32 db;` and
  added as `b8 = db + b8;` in the macro (one spelling for all three
  bodies) took the whole-function fixture from 132 to 123 rows off the
  ROM, changing only the loop bodies, with the gain in the third body;
  predicted 134 -> about 125 (122-128). Game: 134 -> 123, kept
  (claude). The same for g as well puts the first body's input order
  in the ROM's set, but its colours do not follow (fixture 128, not
  recommended). What is left in the first body is colouring: the
  ROM colours the first loop's three constants and its base before
  that loop's body values, ours does not. The second loop's constants,
  coloured earlier in ours, never interfere with the first's, so the
  order across the loops is not the cause; three of the first body's
  own values are pushed in a later sweep and take the low registers
  ("Colouring order and the 8-clique rule", hoisted constants and the
  loop's own values). No construct for the ROM's order was found.

Matcher rule: a block is in pressure mode at a pick when the values
live there (the block's live-in, plus values defined so far and used
later or live-out, minus those whose last use is done) number 14 or
more. Live-in is one lever: loop-carried locals, values computed
before the block and used after it, parameters needed later and
values held across a loop all count (fixtures: 9 live-in gave 11 of 17
pressure picks, 14 gave 22 of 22). When the ROM's block holds as many
values as ours (count the registers its loop keeps), the difference is
the input order at a tied pressure pick: reorder the statement chains,
or hold a product in a local and write it as the left operand. Inside
a pressure block statement order is the order: two stores written
before or after an 11-value chain move with their statements (50 of
68 lines differ); with 4 values only the interleaving changes. A call
is not a boundary; only
control flow splits a block. To get a load earlier in pressure mode,
give it a use that ends a value (a load used later costs 16 + e, a
last-use store or compare 16 - (1 + e)). With propagation on,
statement order may not reach the scheduler ("Propagation off when
only order or registers differ"); the rule applies to the block's
input order. Check each callee's prototype against its definition: an
argument passed to a `void f(void)` callee leaves the call's bytes
alone but changes the count. A non-void result left unused does not:
in a pressure-mode block, one, two or five calls to a callee made
non-void change nothing but relocation names (fixtures; inferred that
the result copy
does not reach the count), so a return type acts only through a
100-pcode cut. A survey of every draft's prototypes found no other
correction that changes output ("The unmatched game drafts").

**Vreg numbering and xray's what-ifs.** In the tested optimized ARM path,
eligible parameters reserve vregs first, followed by one walk of the
transformed prepend-local list (`0x4fb670`, reservation `0x4fb430`), then
code generator results. There is no separate `@N` class or name sort.
Later-created temporary Objects commonly precede reverse-declaration-order
locals because they were prepended, subject to allocation eligibility.
The alternate `0x4fb6e0` has an `@`/flag test; do not apply it to this path
(`0x4fbba0` selects `0x4fb670` when `0x63bb1c` is nonzero). On
func_02026fa0's dump, pool-address constants number above every code
generator temp. In the retained func_02065780 fixtures, later nested-block
locals precede earlier ones in the transformed list. Code generator
temps number in code order; temps made by a later backend pass (a
division's expansion) number block by block, each block walked backward
(statement moves, below). A named local holding a call result or a sum,
defined and used in one basic block, gets a temp for its value and a dead
object, so only code order counts there; a load into such a local keeps the
object (fixtures). In one colouring sweep the higher number is coloured
first. Lifetime-split Objects are created through `0x4a49c0` and prepended
through `0x4a3e90`; their transformed list positions govern reservations.
The fixture web order follows optimizer variable/component traversal, not
a general source-first-use or anonymous-name rule. See
[mwccarm-lifetimes.md](mwccarm-lifetimes.md) for the measured split order.

- Two CSE temps: the later-created one takes the lower vreg, so in one
  sweep it is coloured second. A fixture passing two CSE'd loads as the
  first stack-area arguments gives `stm sp,{r0,r1,ip,lr}` at `-O4` and
  the ROM's `str r1,[sp]; stmib sp,{r0,ip,lr}` (the ldm/stm fold needs
  ascending registers) with propagation off or at level 3: with one IR
  pass the other temp is created first. 50 `-O4` spellings (sum and
  declaration orders, commuted operands, op-assigns, named copies,
  casts, `*&y`, loops) keep the `-O4` order. Level 3 also moves the
  loop bound's load as propagation off does (stale depths). So
  func_020486b0's `opt_propagation off` is the mechanism (fixtures).
- What a source change can realise, per what-if kind (fixtures, at the
  game setting): temp/temp renumbering needs every crossed neighbour to
  be a temp, propagation off in the draft (with it on, the statement
  order of block-local values never reaches code generation) and both
  definitions in one first-schedule block that the move leaves
  unchanged; spelling: read one value into a block-local in an earlier
  statement, or reorder the statements. An object above a later temp
  (local/temp, web/temp): none, every object numbers below every code
  generator temp. Local/local: declaration order. Web/web: give the web
  its own variable, numbered like a new local declared after the old
  one. A constant or I/O address held in a local: propagation off, or
  for an I/O address held across a loop the loop-bottom re-assignment (on,
  a plain local is propagated away); a global's address held across a
  loop: a plain pointer local, also with propagation on ("Colouring order
  and the 8-clique rule"). Overlap removal (one value's
  last use moved before the other's definition): only when a may-alias
  dependence (a store through a pointer) keeps the scheduler from
  re-joining them; with distinct globals both orders give identical
  bytes. Degree: none without new code. Merge: `opt_lifetimes off`
  (function-wide), webs joined by a real use, or a parameter whose
  incoming value is read (it keeps that web and its first reassigned
  one with lifetimes on).
- A renumbering changes colours only where it crosses an interfering
  vreg (48 of 48 on 15 drafts); 27 of the 48 cross more than one (up to
  60), often of other classes, while the hint names one.
- xray counts differing vregs, not the score (func_ov003_0213a300 2 against
  score 4, func_020525e8 4 against 18). Re-running the after-allocation
  schedule with a what-if's colours rebuilds all 301 dumped
  after-allocation blocks of the 15 drafts exactly; with it func_020525e8's
  best what-if leaves 2, not 0 (the game later matched through a
  renumbering xray priced at 2: "Colouring order and the 8-clique
  rule"). The
  before-allocation model's coverage is
  in "Register-pressure mode". The predicted score is a lower bound for a
  statement move, exact only when the change keeps the instructions and
  their order (claude's tests: "The unmatched game drafts"). A what-if
  that drives a pass without a spill pick into one (`--merge`,
  `--late`) prices every node 0, since the compiler computes costs only
  when it picks; xray prints a caveat ("Spill choice and
  rematerialisation").
- Two spellings that renumber without changing the code (fixtures,
  same instructions and order). An element pointer local (`It *it =
  &G->items[k];` before `if (it->x == a / 4096 && it->y == b / 4096)`)
  numbers the address and field loads before the other operands'
  loads; indexing the element directly numbers those loads first and
  CSEs the address for the second test. A block-local value written
  after volatile stores (`i = (ang >> 4) * 2;` after them) numbers
  above the stores' address constant and zero. On the game both
  converted at the score xray's what-if predicted:
  func_ov003_0213be28 64 -> 46 (predicted 51 or less; later 36 with a
  pointer local, "Colouring order and the 8-clique rule"), func_0203f708
  71 -> 62 (predicted 62).
- An expression's result is reserved before its operands are lowered
  (`mwcc-regalloc.md`, "Numbering", rule 3), so a pointer computed from an
  index numbers below the product inside it. func_020aa964 (a fixture of
  the draft's loop region, register-exact against ours before the edit and
  against the ROM after; dumps; `items` stands for `data_02130c80`): with
  `o = i * 0x28; e = items + o;` the product numbers below `e`, so `e` is
  coloured first. The add `o += 0x1c` left before the `if` overlaps `e` and
  takes r1 first (ours); moved into the arm after `e`'s last use it no
  longer does, `e` takes r1 and the product r2 (swapped). With `e =
  &items[i];` written before `o = i * 0x28;` (the product reused, no second
  `mul`, also with CSE off; inferred to be backend local CSE) `e` numbers
  below the product and the add in the arm gives the ROM's code. The add's
  place is the first schedule's; no move across the branch is needed. With
  `o` first, every other spelling keeps the swap: `o = o + 0x1c`, a
  separate `k = o + 0x1c`, the sum as the argument, `u32 o`, declaration
  orders, `o` nested in `e`'s expression, `e = &items[i]` written after
  `o`. A what-if on the draft's own graph with that order predicted 0 vregs
  off; the game matched (claude). On func_02043c68 the same rule separates
  a macro from an inline function (draft dump): the inline's parameter
  assignment is a statement lowered before its return expression, so the
  field load numbers lowest; through the macro the load is an operand,
  numbered after the product's result, which is the ROM's order. Line 55
  written with the macro, as line 53 already is: 17 -> 9, as xray's what-if
  on the draft's graph and a fixture of the block predicted (claude). On
  top, the lookup helper `sn` as a static inline for its three uses plus
  line 57 through the macro: 9 -> 2, as the fixture predicted, with the
  leftover it predicted (one `umull` after the moved cut, "Moving a cut
  with trace-free pcodes"); either half alone moves the cut elsewhere (the
  inline alone 33, line 57 alone 69). Line 57 then split into named terms
  put the cut inside it: 2 -> 0, matched (same section).
- An assignment reserves its target before lowering its right-hand side:
  the same rule for `c = expr`. On func_ov004_0213a670 (propagation off)
  `c = (u8 *)(s->f10 * 0x118);` numbers the product below the field load
  it multiplies, and the two take each other's registers (three rows,
  same instructions). Read the field into a local first, `s32 n =
  s->f10;` then `c = (u8 *)(n * 0x118);`: the load keeps its number and
  only the product moves above it. Fixture (a call loop and a guarded
  tail with a scaled field and a table pointer): register-exact with the
  draft's tail before the edit, the ROM's three rows after it, 31 of 31
  instructions in the same order, relocations equal; `n` declared at the
  block's top, or the clamp variable reused for the read, gives the same
  bytes. The statement adds one counted pcode, but the draft has no
  100-pcode cut it could move. Game: 20 -> 17, kept, exactly xray's
  prediction (claude); the rest is a load-order schedule difference.
  With propagation on, `n` would be forwarded into the `mul` (inferred).
- A what-if survey (hooked compiles of the 92 unmatched drafts, those with
  a 100-pcode cut in the region excluded): 136 renumberings below the
  current score tagged as statement moves, plus a declaration sweep (pair
  swaps, single moves, every permutation of up to six cross-block locals)
  on 64 drafts with one hit. Only renumberings were checked, each on a
  fixture that must give the same instructions in the same order with only
  registers moved (overlap removals change live ranges; merges need
  `opt_lifetimes off`). Three passed and all three scored exactly as
  predicted (claude): func_020b3208 52 -> 45, `col` and `cnt` declarations
  swapped (`whatif --order`, 2 wrong vregs to 0; spill set unchanged; no
  live split web); func_ov003_021372b8 49 -> 40, a block-local `oy =
  g->ff0;` dropped and the field read inline in its one use, which numbers
  the load there, above two later field loads (under `opt_propagation off`
  only; with it on both spellings give the same bytes); func_020d52e0 51 ->
  46, line 138's sum split into two statements, `ya = (s32)((u32)wd *
  s->h4a[i]) >> 12;` then `ya = s->h12 + ya;`, which numbers the `h12` load
  after the `mul` (commuting the sum changes nothing). Dropped candidates:
  a what-if whose value is computed from the one it must number above, one
  that crosses a hoisted constant temp (propagation off and the constant
  held in a local would be needed), and fixtures that moved an instruction.
  xray's renumbering list never names a pure declaration permutation; the
  sweep found the one here. Five what-ifs whose block is scheduled in
  register-pressure mode before allocation (xray's caveat: a statement move
  there is unpredictable) were listed apart, since a small fixture carries
  fewer live values; two converted anyway (claude): func_020b2ff0 matched
  (predicted 3) with a block-local pointer to the element's sub-struct, `B
  *bp = &e[cnt].b;`, used for the call and three field stores (one to the
  whole element stayed 21), and func_0208d128 went 19 -> 14 (predicted 8)
  with the `s->f6` load first through a second inline helper with that
  argument order, for one call only.
- A second what-if survey (hooked compiles of the 86 unmatched ARM
  drafts then current: 44 schedule, 15 registers, 15 mixed, 1 slots, 11
  size), this time with the cut drafts and the overlap and merge
  what-ifs. Below the current score: 145 renumberings (124 statement
  moves, 12 needing a pragma, 9 with no spelling), 127 overlaps, 230
  merges (8 statement moves, 18 needing a pragma, 204 none) and 58
  degree changes, in 44 drafts. Cut drafts: a declaration sweep adds no
  pcode, so it cannot move a 100-pcode cut; over 18 such drafts two
  orders beat the current one and neither is reachable.
  func_ov004_02135ca4 wants a local in scope from line 72 numbered below
  one declared at line 112 in a nested block (a later declaration
  numbers lower; moved to its block's head the prediction is worse), and
  func_ov003_021372b8 a function-level local below a case block's.
  Overlaps and merges: none converts. In most the value is live across
  the region (a parameter, an argument after a call, a local read
  later); the statement-move merges join values from different macro
  expansions, or loop-invariant `@N` temps of a sum rather than the
  variable they look like; the pragma merges need `opt_lifetimes off` or
  one counter variable, which lost where tried on the game (func_020970d8
  8 -> 55, func_0204e4ac 12 -> 145); the rest are overlaps between temps
  of one statement whose ROM order differs. Of the renumberings whose
  higher value is computed from the lower, only func_ov004_0213a670 has
  a spelling (above). func_020d52e0's line-167 `orr` result and line
  168's I/O address constant, listed here as a dead end (fixtures: a
  pointer local after the `orr` gives the current bytes), later swapped
  into the ROM's registers with the colour store written before line
  167, the instructions kept in their order (statement moves, below).
  Its other dead end stands: line 188's `orr` above its `ybl << 16`
  operand; every spelling that computes the shift first folds it into
  the `orr`, one instruction more.
- A local's declaration place sets its number, so retyping or adding a
  local can permute a region it never touches. func_020866b4, on a
  whole-function fixture written from scratch (432 of 432 instructions
  equal to the draft's with registers kept; every vreg's number, cost,
  degree, colour and push position and every first-schedule decision
  equal): `u8 g2` made `s32 g2` in place lost on the game (141 -> 177)
  and on the fixture (135 -> 176), because there the new object numbers
  where it reorders the colours of the second colour computation's
  extracts. Declared after `s32 r2;` (any of the seven positions after
  it gives the same code) it numbers below `r2` and keeps every colour;
  the fixture changes three rows, all in that block (0x414-0x42c). Game:
  141 -> 134, kept, against about 138 predicted (claude).
- A local `q = a + K` read only as `q + K2` or as a plain argument
  gets no vreg of its own: its value is the `add`'s code generator
  temp, numbered at its statement; a struct-base local keeps its
  vreg when the combined offset does not fit (fixtures; the pass that
  drops the copy not identified). Spill slots go to vregs spilled to
  the stack in ascending number, so this decides the slot order of
  such bases; a rematerialised vreg gets no slot (`0x592a10`), and
  `xray.py slots` now skips it: on func_ov007_02133708 its labels then
  equal the three spilled locals' debug locations.
- xray's hints. Under a renumbering row, and in a section of
  declaration swaps, xray prints `suggested edit (predicted score N)`
  with the edit when N is below the current score, for the levers that
  converted on the game, each citing that game function and its
  section. A swap of two cross-block named locals, each declared once
  and both in the same block (func_020b3208, func_02065780; "Colouring
  order and the 8-clique rule"). Three pairs of temps, in this section:
  a value numbered below the load it is computed from, read the load
  into a local in its own statement first (func_ov004_0213a670); an
  element address numbered above the product it adds, assign the
  pointer first with the product inside it (func_020aa964); a load
  numbered below a value combined with it, split the statement
  (func_020d52e0). And an `@N` address shared across statements,
  numbered below a temp: hold it in a block-scoped pointer
  (func_020b2ff0; this section). The three temp hints need propagation
  off (every conversion had it) and no pressure-mode block among the
  pair and the values they cross
  (func_ov003_0213a300's statement move there predicted 0 and scored
  13). The pointer-local hints ("Colouring order and the 8-clique rule")
  cite func_ov003_0213be28 or func_020525e8. Checks: on the seven
  pre-edit drafts of the converted levers it hints four, each with the
  converted pair and the edit's direction, at func_020b3208 45,
  func_ov004_0213a670 17, func_020b2ff0 3 and func_020d52e0 50 (the
  game: 45, 17, matched, 46; the survey's earlier xray priced
  func_020d52e0's row at 46); four of four fixture pairs of the levers;
  on 75 current drafts no hint on a documented negative or a converted
  pair, and two new proposals, statement splits in func_0208b840 (10 ->
  9) and func_ov000_01ffb8bc (6 -> 5), not tried. Misses:
  func_02065780's multi-variable reorder across blocks (one pair swap
  predicts 90 against 78 measured; names declared twice are skipped),
  func_020aa964 at 2 (no wrong vreg left there), and func_020525e8's
  pool word plus an immediate.
- Statement moves as a graph what-if (a model on the draft's own dump;
  its `same`-gated part is now in xray, below). Liveness (`0x4f80f0`,
  `0x4f7b30`) and interference (`0x50a5d0`) rebuilt from the dump
  equal the compiler's on 82 of 82 drafts and four fixtures: live
  sets, edges, and the colours of the
  rebuilt graph. A moved statement's temps take numbers between those of
  the statements around its new place (named locals and `@N` objects
  keep theirs), and its definitions gain or lose edges with the values
  live across the stretch it crosses; colours follow from simplify and
  colour order. A gate replays the first schedule (the exact model of
  "Register-pressure mode") with the moved input: when the output order
  is unchanged only numbering and liveness act, and the score is
  predicted from the colours. Flags: a constant assignment moved across
  a call (a call ends constant holders, so a new `mov` value appears
  that the graph lacks: "Constants: a copy or a new `mov`"; not scored),
  any move across a call, propagation on (the assignment may be
  forwarded differently), and a block entered at 90 or more pcodes (cut
  risk). The first schedule absorbs many moves: over the drafts 2,298
  keep the order (295 of them change the wrong-vreg count) and 7,442
  change it. Checks against game scores: func_0203f708's kept move
  reversed predicts 71 (71 before it), its pressure-mode swap 112 (112
  measured); func_ov003_0213e018's second move is predicted exactly given
  the first and does nothing alone (both on fixtures), and its matched
  draft with that move undone predicts 18 (an earlier game try without
  it scored 18); func_02065780's move across a call is flagged (77
  measured against a colour-only 73). On the game: func_020d52e0's
  line-168 I/O store written directly after line 166, before line 167's
  `orr`, numbers the address temp below the `orr` result, which is then
  coloured first, and the two take the ROM's registers (first-schedule
  order unchanged; a region fixture gives the same 117 instructions in
  the same order with the ROM's swap): 46 -> 30, kept, exactly as
  predicted (claude). Now in xray for the moves the first schedule
  keeps: `xray.py whatif FUNC [SRC] --move L:T` moves the statement on
  line L to just before line T's (`L:T+`: just after), combinable
  with the other what-if options, and
  prints the gate, the flags, the renumbered temps, the colours and
  `score now N, predicted M`. The report has a section "statement
  moves that help" after the declaration swaps: up to six moves whose
  gate is `same`, whose colours change and whose predicted score is
  below the current one. The gate needs nothing beyond xray's dump: it
  replays the moved block's first schedule, taking pick k's pressure
  flag and costs from the dumped decision k (both depend only on the
  picks before it, so while the replay agrees with the dump they are the
  compiler's own), and stops at the first pick that differs; replaying
  every one of 4,246 dumped first-schedule blocks on its own input gives
  the dumped order. Only `same` moves are scored: the first schedule
  keeps its order, so the colouring graph is the dumped one and
  numbering alone acts, which the colouring simulation prices exactly.
  `changed` and `unknown` moves are printed as unreliable (numbering
  only) and never listed in the report; a constant crossing a call is
  never listed. Checks: on the 82 drafts' dumps the `same` rows equal
  the private model's on line, target, numbering, wrong vregs and
  predicted score (2,298 rows, no gate contradiction; the model's
  `changed` rows that cross a call in a pressure block are `unknown`
  here, since the moved pcode joins a ready set the dump priced without
  it); live, func_0203f708's kept move undone predicts 71 (71 before
  it), func_020d52e0's line-168 move undone 46 (46 before it), and the
  same move on its pre-edit dump 30 (30 after). Limits: cross-block moves
  and `changed` gates (the liveness lever, func_ov003_0213e018's second
  move) need each block's successors, which the dump does not give
  (branch targets are label pointers); adding them to the hook changes
  its key, so every checkout would rebuild its hooked compiler, and
  that was left out. The cut flag is now any statement or target in a
  block with a 100-pcode cut, so uncut blocks entered at 90 or more are
  no longer flagged. `--move` takes the first statement of a line that
  holds several, and the score filter can list a move that adds a wrong
  vreg while lowering the score.
- Temps made by a later backend pass number backward within a block.
  The first live use of the move what-if, func_ov003_021372b8's line 100
  moved after line 97 (one statement: a field load, a `mul` and the
  `/4096` expansion), predicted 37 and scored 39, unchanged (claude). The
  gate was right (`same`, no call crossed, propagation off); the
  numbering was not. The expansion's temps (`asr #11`, `add lsr #20`,
  `add asr #12`) are made by a backend pass after code generation, which
  numbers the blocks in order but walks each block backward, so a later
  statement's later-pass temps take lower numbers; load-address temps
  (`lda`) go forward. Over the 82 dumps, consecutive later-pass temps of
  one block go down in statement 477 times and up 247 (179 of the up
  steps `lda`); across blocks up 1,079, down 26. A fixture with two
  `/4096` and two `/10` statements, the one moved above the other,
  keeps the moved statement's expansion temps below the other's, as the
  rule says. xray now places a moved statement's later-pass temps among
  the block's later-pass temps in reverse statement order (a temp
  counts as later-pass when it is past a population cut or numbered
  after a temp of one of the next eight statements) and code
  generation's temps as before: the fixture's moved text is predicted
  exactly (12 lines off before the fix), func_ov003_021372b8's move
  predicts 39, its report lists no move, and every check above keeps
  its score. On the 82 dumps 396 `same` rows renumber differently and
  30 change wrong count or score. Limit (the test is local): a
  later-pass temp of a function's last statements has no later
  statement to compare with and is renumbered forward if moved.
- An unchanged block keeps its dumped order. xray's what-if text
  rescheduled every block after allocation, and the dependence edges
  into a block's last instruction reordered blocks whose registers all
  stay: func_020d52e0 with its own colours scored 50 against 46 (also
  func_02026fa0 51 against 49, func_020486b0 5 against 3, func_020d1e80
  16 against 14). A block whose registers all stay is no longer
  rescheduled; the predicted scores of existing what-ifs move where that
  applied.

**Spill choice and rematerialisation** (binary read, fixtures, and
`xray passes` on unmodified drafts).

- Which values: at the end of graph build (`0x50b5e0`), `0x50b4a0`
  records each node's definition; a second definition after
  coalescing rules the node out. `0x501000` then keeps only
  unconditional `mov rD,#imm`, literal-pool constants, global
  addresses, `add rD,sp,#imm` on the frame base and copies of the
  frame or RWPI base. So a value is rematerialisable when it has
  exactly one definition in the function and that is one of these;
  `mvn`, a negated `mov; rsb`, computed values, loads, copies and
  conditional definitions are not. Fixtures: 169, `0x12345678`, `&gv`
  and a stack array's base are re-emitted at the use; `0xffffff00`
  goes to the stack and `-300` stays held, then is stored one value
  later. Inferred: the peephole
  turns a pool constant into `mov`, `mvn` or `mov; rsb` before
  colouring, so only `mov` and pool forms reach the list.
- Cost (`0x592340`, read in full from the binary): a rematerialisable
  node costs L - D - C, a node with flag `0x8000` 2L - 1 - C, any other
  2L + D - C (`0x592898`-`0x5928e9`). The counts: every node's L, D and
  C (node `+0x10`, `+0x14`, `+0x18`) are reset to 0, and `0x592200`
  marks the values confined to one block. Each block has a weight w,
  its loop weight (`0x5483d0`: depth 0 to 4 give 1, 8, 64, 512, 4096,
  each deeper level 1 more), or 1 when the size option byte
  (`0x63d6de`) is set.
  The block's pcode is walked backwards, and for each instruction, in
  this order: (1) a register copy adds 1 to C, unweighted, at both
  ends, a physical register included (only copies that survived
  coalescing are left, so a coalesced copy costs nothing); (2) each
  definition adds w to D and takes the value out of a pending set;
  (3) at each argument that is the last use of a register, every
  pending value adds w to L and the set is emptied; (4) each read puts
  the value in the pending set. At the block's start the pending
  values add w to L once more. A single-block value with no last use
  of any register between its definition and its last read gets node
  flag `0x80`.
- What L counts (an observer trace of an unmodified draft from a hooked
  copy whose objects equal the original's; the rule above reproduces
  594 of 594 node costs and 13 of 13 picks). The last use of any
  register ends a run, physical ones included: an argument copy's read
  of r0, a call's reads of r0-r3 and sp, a compare's last read. So L
  is the weighted number of read runs, not of reads: two reads with no
  last use between them cost one L, a read in another block another,
  and a definition ends a run (reads before a redefinition start a new
  one). A compare counts like any other read.
- Costs are computed only when simplify needs a pick: in 1,233 of 1,233
  passes without one every cost is 0. A constant hoisted to the preheader
  and read once in the loop costs 7, or 6 when that read is a copy into an
  argument register; a value read in the loop 17 or more; one live across
  the loop and read only outside it about 3. The pick (`0x513590`) is the
  lowest cost per degree, replaced only by a strictly lower one in a scan
  of descending vregs, so a tie goes to the highest vreg. So the victims
  are values not read in the loop, then rematerialisable constants, then
  the loop's values.
- Placement (`0x592c50`, `0x592ba0`): the spilled definition is
  deleted and a clone inserted before every instruction that reads
  it; the clone coalesces into its user (`mov r1,#169` straight into
  the argument register). Two stores of one constant in one block give
  `mov r0,#169; str; mov r1,r0; str` (the second clone a copy,
  inferred to be post-allocation CSE). A conditional copy of such a
  constant becomes `movne rX,#1`.
- Trigger (fixtures): in a loop with a call, eight values held in
  r4-r11; a ninth costlier than the constant (a loop-carried sum, a
  second constant written after it, an `mvn` constant, a hoisted
  computed value) re-emits the constant, while a value live across
  the loop but not read in it is spilled to the stack and the
  constant stays. A call-free loop has room for 14.
- On func_ov004_02135ca4 (`xray passes`, unmodified draft) two
  constants cost 6: 169 is coloured and 1000 spilled (`mov r3,#1000`
  at the use). Every propagation-on spelling of `(s16)(z + 1000)`
  with a zero `z` folds to the literal; with propagation off and a
  zero local the `add; lsl; asr` is hoisted and held and 169 is
  re-emitted, the ROM's shape (fixtures).
- xray's model (hooked compiles of the 1,428 unmodified unmatched
  drafts). Its simulation of simplify follows `0x513590` rule for rule
  and reads each node's cost from the dump (the compiler's own): in
  all 378 passes that needed a pick its uncoloured set is the
  compiler's spilled set and every colour is equal. `xray.py passes`
  now lists as spilled only nodes with flag 1, the binary's spilled
  set (a coalesced node also has no colour): right in 354 of 354
  passes of the spilling drafts, 249 before. It labels each spilled
  vreg rematerialised or stack (the `0x50b4a0`/`0x501000` rule above)
  and each pick with its cost formula: before, every spilled vreg was
  called a stack value, right for 590 of 1,839; now 1,839. Of those
  (183 spilling passes in 171 drafts) 1,249 are rematerialised (68%:
  `mov #imm` 1,006, an address 197, a pool constant 46), and every
  inserted clone copies a spilled vreg's one definition. The
  frame-base branch never occurred, so it rests on the code alone.
  Not modelled: a what-if merge sums the two nodes' costs, while the
  compiler prices the union as 2L + D - C (two definitions, never
  rematerialised), so the sum understates when either half was
  rematerialised. xray's `constants()` (renumbering hints) is a wider
  class: 443 of its temps have two definitions (`mvn`, `mov; rsb`).
- A tie that needs new code. func_ov007_0213a70c's last colouring pass
  picks the second of two call results over the first, both 2 at
  degree 14. The first is read in two blocks and has three copies (in
  from r0 after its call, out to r0 and r2 as arguments): L 2, D 1, C
  3, 2 x 2 + 1 - 3 = 2. The second has one copy and one read, the
  `add`: L 1, D 1, C 1, 2 + 1 - 1 = 2. Raising the second needs a
  second read in another run, a second definition, or no result copy
  (the ROM has `mov r5,r0`); its `0x80` mark needs no last use between
  its definition and the `add`, and the other call sits there.
  Lowering the first needs a fourth copy (a copy between two values
  survives coalescing only when its ends interfere, so it is a real
  `mov`) or both reads in one block. Every one changes the
  instructions. The ROM's shape is the second result living in the
  object coloured r5: xray's what-if merging the two leaves 0 vregs off
  the ROM (a coalesced copy keeps the lower number, so the first then
  wins the tie), and that needs a second reaching definition at the
  `add`, new code. A neutral fixture with the same block shape (eight
  values across the calls) reproduces the tie and the costs; a fresh
  function-level local for the result, `register`, propagation off,
  an argument passed through a local, the add's operands swapped, and
  both calls inline in the test each leave the result a temp with the
  same tie, and a `goto` loop against a `for` keeps the later loop's
  weight 8. So a single-definition call result read in its own block
  stays a temp numbered in code order.
- Other ties. 162 tied picks (equal cost per degree) in the last
  colouring pass of 102 drafts, 99 of them unmatched (found on an
  earlier dump of every draft, so a tie gained since is missed).
  Flipping each on the current unmodified draft (xray what-if, the
  chosen cost raised by 0.001) helps three: func_ov007_0213a70c (2 ->
  0 vregs off), func_020f28a0 (5 -> 4; two `@N` values hoisted out of
  the loop, both L 8 D 1 C 0, ordered only by hoist order) and
  func_ov004_02135ca4 (28 -> 27; both L 64 D 8 C 0). Every other flip
  is equal or worse. None of the three has a spelling: equal counts
  leave only numbering, that is which value is an object or `@N`. A
  tie in a pass that spills was not flipped (it changes which value
  spills, so the code).
- What can change one value's cost and not the code: (a) a copy to or
  from a physical register the value is then coloured into (deleted
  after allocation, but counted in C; inferred from the rule, no
  fixture); (b) the loop weight, from the optimizer's loop depth; (c) a
  second definition that a later pass deletes. Measured without effect
  (above): a copy through a local, `register`, a fresh local, operand
  order, a named or inline call result, propagation off. Node flag
  `0x8000` (cost 2L - 1 - C) has no setter in `.text` by byte search.

Matcher rule (a spill-pick tie in `xray.py passes`): count L as read
runs, D and C as above; a different cost needs different code, so look
for a numbering instead (the other value an object or `@N`, a
declaration or a block-scoped pointer).

Matcher rule: for a ROM `mov rX,#K` in a loop where ours holds `K`,
count the values live into the loop body on each side (callee-saved
ones if the loop calls). The ROM holds one more value costlier than
`K`: a computed invariant where ours has a literal, an index kept
apart from an address, a value ours folded or CSE'd, or a
loop-carried value. Reverse it when ours re-emits. Both such edits
lost on the game (claude; func_ov004_02135ca4 and func_02072ffc in
"The unmatched game drafts", second round).

**Colouring order and the 8-clique rule** (binary read, fixtures, the
drafts' dumps). The allocator's loop is in `mwcc-regalloc.md` ("The
allocator"). Simplify `0x513590` pushes nodes with degree below 14 in
ascending scans and, when a scan makes no progress, the lowest cost
per degree, ties to the highest vreg ("Spill choice and
rematerialisation"); colour `0x513930` pops in reverse and takes the
lowest set bit of the current set minus the colours of coloured
neighbours (a pair node, flag `0x200`, the first free even pair). An
empty mask calls `obtain_nonvolatile_register` `0x4fe4c0`, which adds
the next register of the class list `0x639858` (r4, r5, ...; lr first
when the list puts it first), skipping registers whose state byte is
set, and retries. Nothing reads a node's copies, history or cost:
there is no biased colouring. Coalescing keeps the lower vreg ("Who
owns the merged counter"), and a value merged into a physical
argument register never reaches colouring. Inferred from the bit
order: once obtained, r4-fp (bits 4-11) come before ip (12) and lr
(14), so a value live across no call takes an obtained callee-saved
register whenever its coloured neighbours block r0-r3.

- The rule. When eight values are live across calls together (all
  eight callee-saved registers used), each has degree 7 (the others)
  + 7 (the call-clobbered physical registers) = 14 once the rest has
  simplified, so simplify stalls on exactly those eight in any order.
  The pick is the cheapest (equal degrees, so the cost; on a tie the
  highest vreg) and is coloured last: fp. The other seven then
  simplify in one ascending scan and take r4, r5, ... sl in descending
  vreg number. A member with one more physical neighbour (degree 15)
  is still at 14 after the pick, waits a sweep and is coloured first
  (r4). Fixtures (eight named locals of equal cost): the first
  declared gets fp, and declaring another first moves fp to it; a
  value read once fewer is the pick whatever its number. Both drafts
  below stall this way.
- Levers (fixtures; three pragma contexts: default, propagation and
  CSE off, invariants/CSE/SR/lifetimes off):

| lever | what it changes | result |
|---|---|---|
| declaration order of locals live across blocks | the object's number (first declared highest) | reorders; can toggle an `ldm` |
| declared in a nested block or at the head | the number (a later block lower) | same instructions, other registers |
| one read more or fewer in the clique | the cost, so the pick (fp) | reorders |
| more values live with it (degree 14 or more) | a later sweep, coloured before the first sweep's values | reorders |
| a constant or base held in a local, propagation off | a temp becomes an object, numbered by declaration | reorders |
| an integer I/O base held across a loop, re-assigned at the loop bottom, propagation on | an object, no extra instruction (the pool load moves to the entry, before the loop guard) | reorders |
| a global's address held across a loop in a plain pointer local declared after the counter, propagation on | an object, no extra instruction (for a global array or struct the load moves to the entry, before the loop guard) | reorders |
| a constant, integer base or zero held in a plain local, propagation on | none: propagated back to a temp (re-assigned at the bottom, a zero becomes an object but adds a `mov`; a constant, two `mov`s and a saved register) | no change |
| a pointer local for an address used in straight-line code | none: the address is re-loaded at each use | no change |
| statement order of independent cross-block assignments | degree only | no change |
| a parameter copy `y = x` | coalesced: keeps the parameter's number | no change |
| `u8` or `s32` for a held load | none | no change |
| one variable reused or two, a named or inline expression, the scope of a single-block local | none: a single-block value is a temp | no change |
| nine spellings of a call result passed in r2 (clamp, `?:`, casts, `s16`/`u32`, declaration place) | none: always coalesced into r2 | no change; an extra read after the call gives `mov rX,r0 ... mov r2,rX` with added code (the one lever: "Copy coalescing before colouring") |

Matcher rule (registers permuted among callee-saved values, same
instructions). (1) Replay simplify on the draft's dump (`xray.py passes`):
a spill pick with eight values left at degree 14 means the rule decides;
the ROM's fp is its pick, the ROM's r4-sl the other seven by descending
number. (2) For objects the required order is a declaration order (among
the seven, first declared r4), with the ROM's fp value numbered above the
current pick when they tie. A code generator temp needed below an object is
out of reach of declarations ("Vreg numbering and xray's what-ifs"): the
temp must become an object (propagation off; with it on, a pointer local
for an address held across a loop, by kind below) or a cost must change.
(3) Without a stall, colour order within a sweep is descending number and
sweep membership is by degree. (4) A value callee-saved on one side only
and live across no call: look for a merge into an argument register in
xray's unions, and at whether r0-r3 are blocked when it is coloured. (5)
Predict with `xray.py whatif --order` and the new permutation of the
current numbers: exact for a pure declaration move when no moved variable
owns a live split web (inferred; webs follow the variable chain,
`mwcc-regalloc.md` "Numbering", rule 5). An order that leaves the ROM's fp
value below the pick at a tie misses.

On the game. func_02065780 stalled on eight values with two tied at
cost 5; ours picked the higher, the ROM has the other at fp. The else
block's locals declared with `s5` and `s6` first (moved out of an
inner block) and the ROM's fp value above the other tied one: 99 ->
78, predicted 76; with `tz` and `tx` swapped at function level, 75,
predicted 74, kept (claude). Left: an argument value the ROM keeps in
r6 (`mov r6,r0 ... mov r2,r6`) is coalesced into r2 in ours and never
coloured; no spelling found (nine tried; "Copy coalescing before
colouring" below). func_020d4be0's cheapest
stall member gets fp where the ROM has a costlier one, and the ROM's
r4-sl order puts two code generator temps (a zero and an I/O base)
between named locals: none of the 5,040 declaration orders of the
seven locals leaves fewer than 15 wrong vregs (the current order is
best), and a what-if with both the order and the costs set predicts 23
from 73. Its instructions equal the ROM's, so the costs differ
through the order before allocation (inferred). Untested lead:
propagation off with the base and zero held in locals declared in the
ROM's order. The base made an object through the loop-bottom
re-assignment (the lever that matched func_020525e8, next) helps in
xray only together with a change to another value's cost, and the zero
has no code-free spelling with propagation on, so the pointer-local
survey below lists no move for it.

Two values with the same neighbours. In func_020525e8 the 4 wrong
vregs were a loop counter (ROM r8, ours sb) and the I/O address its
loop stores to (ROM sb, ours r8), in each of two arms. Replaying
simplify on the draft's dump, the two have the same neighbours apart
from each other (14 left at one sweep, 9 at the next, where both are
pushed), so no degree lever separates them and the order in that sweep
is by number alone. The address is a code generator temp numbered at
its first use and reused by the loop body; the counter is a named
local, which numbers below every temp, so it is always coloured after
the address. The edit makes the address an object numbered below the
counter, the lever-table row "an integer I/O base held across a loop,
re-assigned at the loop bottom":
the function-level `s32 i;` deleted; in each arm's block, after its
other declarations, `s32 i;` and then `vu32 *q;` (declared after `i`,
so numbered below it); `q = (vu32 *)0x4000444; *q = 0;` for each
arm's first store to the address; the loop body's store as `*q = 0;`;
and `q = (vu32 *)0x4000444;` at the loop bottom, which emits no code
and keeps `q` an object (propagation on). The game matched (claude,
18 -> 0; xray's what-if with the address numbered below each arm's
counter had predicted 2). `attempts.tsv` records that a named `vu32 *`
local is propagated away: so it is without the bottom re-assignment,
which gives bytes identical to the current form, as does the pointer
declared before the counter. On fixtures of the mechanism the counter
at function level swaps the registers in the first arm only; the
counter and pointer declared in each arm's block swap both. The
evidence was a whole-function fixture: neutral constants and the
draft's structure (both arms, their loops, the inner loop with its
if-chains, the tail), 579 of 579 instructions equal to our draft's
with registers kept (immediates and branch targets blanked), and the
same 50 first-schedule blocks with the draft's sizes and pressure-pick
counts; with the edit, 579 of 579 equal to the ROM's. The two fixture
versions have the same instructions in the same order, relocations
equal, and 18 lines differing only in registers; every block's input
order before allocation is unchanged, so the pressure-mode caveat on
statement moves ("Vreg numbering and xray's what-ifs") does not apply.

The pointer-local lever, generalised (fixtures with propagation on
unless stated; a survey of the unmatched drafts; two game results).
A code generator temp k can be numbered below an object u at no code
cost when all of these hold:
1. k is a constant temp whose one definition is an address (`lda`) or a
   literal-pool word; a `mov #imm` constant has no code-free spelling.
2. u is an object (a named local, or an `@N` web whose variable can be
   re-declared in its block) that interferes with k; u < k already,
   since objects number below every temp.
3. xray's what-if with k numbered just below u leaves fewer mismatches
   and predicts a lower score. It is most reliable when both are pushed
   in the same sweep with near-equal neighbour sets, so that number alone
   orders them.
4. k is held across a loop (a hoisted load). In straight-line code the
   address is re-loaded at each use and a pointer local changes nothing.
5. The spelling depends on k's kind:
   - a global's address: a plain pointer local declared after u's
     variable, assigned where the hoisted load sits, not re-assigned at
     the loop bottom. On one fixture shape (the address of a global
     pointer) the re-assignment gives the temp back; on
     func_ov003_0213be28's whole-function fixture it keeps the swap but
     turns a `mov r4,#1` into `movne r4,#1`.
   - an integer I/O address (a pool word): the pointer re-assigned at the
     loop bottom, as in func_020525e8; a plain local is propagated away.
   - a small constant: none with propagation on (a plain local is
     propagated; re-assigned, it adds two `mov`s and a saved register).
   - under `opt_propagation off` a plain local is already an object, for
     any kind (xray's "needs a pragma" hint).
6. Not modelled by the what-if: the load moves to the pointer's
   assignment. For a global array or struct (plain or re-assigned) and
   an I/O address it lands at the function entry before the loop guard,
   lengthening k's live range; check with a context fixture that the
   instructions stay the same.

A survey of 77 unmatched drafts (the simulation reproduced the compiler
on all 77; single moves plus a greedy combination, so a lower bound)
found 15 drafts with one helpful move, 8 of them with an address or
pool constant, and one with both a gain and a code-free spelling. The
rest: a pool word that is a `/ 31` reciprocal (no source spelling); a
zero stack argument, whose held form changes code (also under
propagation and CSE off); `mov #imm` constants (func_020fb4c4,
func_ov008_02138168); straight-line code; locals already tried
(func_ov003_02133ecc); one point on a draft with pending structural
fixes; no gain on seven others.

The hit, func_ov003_0213be28: in the ROM's `--` loop the counter `idx`
is r5 and the hoisted `ldr =data_ov003_0213f0a0` r6; ours has them
swapped. The edit: in that else-if block, `s32 idx = G->cur; St **gp;
gp = &data_ov003_0213f0a0;` before the loop, the loop's reads through
`(*gp)`, no re-assignment, `G->cur = idx;` after the loop unchanged.
The evidence was a whole-function context fixture: 380 of 380
instructions equal to our draft's with registers kept (one pool word's
text aside); with the edit, the same instructions in the same order,
relocations equal, ten register rows of the `--` loop swapped, and that
loop equal to the ROM's; differing units 47 -> 37 against xray's 46 ->
36. Game: 46 -> 36, kept, exactly as predicted (claude). The same form
in the `++` loop on top: 36, no change, as predicted: there the ROM
colours `idx` before three temps (a `mov` constant, the address, a
zero); the address alone predicts no gain, and the two constants have no
spelling. xray's report section "addresses a pointer local could
hold" applies this precondition and prints the spelling by kind and
propagation state; on the 77 drafts it agrees with the survey (one
known false positive: the reciprocal pool word gets the propagation-off
hint). It misses an address that is a pool word plus an immediate
(func_020525e8's `sub` off its I/O base's pool load, before that draft
matched), whose kind it does not take ("Vreg numbering and xray's
what-ifs", xray's hints).

Hoisted constants and the loop's own values (func_020866b4's
whole-function fixture, every vreg equal to the draft's; simplify
replayed on its dumps; the hoisted numbers in "Backend loop-invariant
motion and unswitching"). In the ROM the first loop's base and three
constants are coloured before every value of that loop's body: base
r0, constants r1, r2, r4 (r3 is a physical neighbour: the loop test
loads into it; inferred from the colour rule and the ROM's preheader
registers). Ours does this in the second loop, not the first: there
three body values (an object pointer, a table load, a count load) still
have degree 14 to 16 at their second-sweep visit, are pushed in the
third sweep after the four, and so are coloured first and take r0-r2.
The other loops are not the cause: no value of the second loop is a
neighbour of a first-loop constant, so the order in which the two
loops' constants are pushed cannot change the first loop's colours.
Why the first loop and not the second (inferred from the adjacency):
the outer counter is held in a register across the first loop, and the
second loop's is spilled. The exact condition (what-ifs on the fixture
graphs): all four must still have degree 14 or more at their
second-sweep visit, so that they too go in the third sweep, after the
body values. With the g product also held in a local, each is one
neighbour short (13, 12, 11 and 10 as each is pushed); one more common
neighbour left unpushed (a body value kept past the second sweep, or
the b table load numbered above the base) gives the ROM's order and
takes the first body from 43 rows off to 22, the fixture from 127 to
106. On the graph now in the game (the b product held only) no
colour-order what-if goes below the fixture's 121: no colour-only gain
is left there. 44 constructs compiled on the fixture (constant
spellings, a shared constant local or `static const`, declaration
orders and types, clamp forms, loop forms, the counter or `e` in a
block, statement orders with g held) each give one of the two graphs'
colour classes or add code. The g-held graph alone is 6 rows worse on
the fixture, so a lever there would replace the kept spelling.

**Copy coalescing before colouring** (binary read; a hooked copy that
prints every scan, byte-identical output, the decision replayed from
the captured graph on every scan; fixtures). The driver `0x50b610`, for
class 0 only, resets the parent array (`0x50ac50`) and repeats liveness,
graph build (`0x50a5d0`) and the scan `0x50ad60` until a scan merges
nothing; CodeGen calls it twice (`0x471afa`, a generic phase, and
`0x471bed`, a target phase), and the allocator's build `0x50b5e0` runs
the same loop on every colouring round. The graph and liveness are
rebuilt after every scan that merged. The scan walks blocks in list
order and pcode forward; each copy with flag `0x10` whose source class
is the current class is tested, in order: equal roots, delete; an edge
(`0x50a0a0`), keep; a physical endpoint whose state byte is 2, keep; in
the generic phase, either endpoint physical, keep; on Thumb only a
neighbour test (`0x526e40`); the higher root in a pinned set (filled
from call operands; empty in C, inferred), keep. Otherwise the higher
root points to the lower, which gains its neighbours, and the copy is
deleted. There is no Briggs, George or degree test on ARM. Edges: each
definition interferes with every live register except a copy's own
source. So a value merges into an argument register R unless R is
defined while it is live (a call, whose clobbers give call-crossing
values edges to r0-r3, ip and lr; another argument copy into R on any
path), or something merged earlier overlaps it. Argument copies are
emitted r0 first, so a value passed in r2 has no r3 edge.

On func_02065780 the value passed in r2 (ROM `mov r6,r0`, two `mov
r2,r6`; ours one `mov r2,r0`) is refused in the generic phase
(physical) and merged into r2 in the first target scan. Fixtures of
that shape merge it under every lever tried: `s16`, `u16` or `int`
local, return or parameter; levels 1-3, `optimize_for_size`,
propagation and CSE on; `*&r =`; the variable reused later for a
call-crossing value with lifetimes on (the reuse is a separate web);
lifetimes off alone; a store of it, or a stack-argument use, between
the clamp and the call. Only lifetimes off with the variable reused
for a call-crossing value (on the same path or the other branch) kept
it out, giving the ROM's three instructions: the shared vreg crosses a
call, so it has edges to r0-r3. Lifetimes on, a read joined by its
value and a later conditional definition also keeps it, but adds the
read; a use after the call keeps it callee-saved, with added code.
This is lifetimes off's boundary-copy result (A) ("What lifetimes off
adds").
Lifetimes off keeps the numbering rule (first declared highest); only
the `@N` webs disappear (fixtures). Two edits followed from it: the
`r8 = 1;` statement moved above the call (the ROM sets it before the
`bl`), and `opt_lifetimes off` with the index of the `fl & 4` block
held in the same variable as the argument value, `fl`'s three webs then
split by hand into new variables. A colour-only what-if on the draft's
graph rebuilt with the value unmerged predicted 73 for the first alone
and about 51 for both; the game scored 77 and 93, and the draft stays
at 75 (claude). The what-if models neither the statement move's new
order nor the code lifetimes off changes. A survey of 89 drafts (99
merges of named variables or `@N` webs into r0-r3) found this the one
case where the ROM's register disagrees at every aligned instruction.

## The pragma itself

- Handler `0x4682c0` (descriptor `0x5de796`): accepts 0-4, pushes the old
  level (`0x4677d0`), writes `+0x1fb`, re-runs the initializer and the ARM
  overrides. An `opt_*` pragma before it is overwritten; one after it
  applies. Fixture: `opt_common_subs off` then level 2 gives one `mul`
  (CSE on); level 2 then `opt_common_subs off` gives two.
- `#pragma optimization_level reset` pops the level and recomputes the
  options from it; it does not restore earlier `opt_*` pragmas.
  `#pragma push` / `pop` save and restore the whole block, level included.
  The handler rewrites 64 option bytes on both paths, including fixed ones
  such as `opt_removetailrecursions`; `optimize_for_size` is never touched.
- Scoping is exact: `optimization_level 2` ... `optimization_level reset`
  (or `optimization_level 4`, or push/pop) gives level 2 inside and exact
  `-O4` after, second pass included. Trap: an `opt_*` pragma set before the
  scoped level is lost after `reset`; push/pop keeps it.
- Placement measured for ten `opt_*` pragmas (CSE, propagation, dead
  assignments, dead code, LI, SR, lifetimes, rotation, empty loops,
  nonreg) at levels 2 and 3 on 91 fixture functions: on every function
  the pragma affects when placed after the level, placing it before gives
  the plain level output.
- `opt_unroll_count`, `opt_unroll_instr_count` and `opt_full_unroll_limit`
  also re-run the initializer, so they reset every `opt_*` byte as well.
- A function is compiled with the options live at its closing brace: a
  level pragma between two functions affects only the second; one on the
  last line inside a body applies to that whole function. Saved bodies
  (inline candidates) get a snapshot (`0x4a1c90` via `0x477e90`, restored
  by `0x4784e0`); that path is static only.
- `-O4,p` reaches the same byte through the "ARM Global Optimizer" panel
  (`0x4329a0` writes it at `0x432f0e`); `optimization_level 4` is identical
  to `-O4` on every fixture tried.
- Command line: `-O2,p` equals level 2; `-O4` equals `-O4,p`; `-O4,s`
  equals `optimize_for_size on`; `-pragma "opt_rotateloops off"` equals the
  source pragma. `-help all` lists no rotation keyword, and the legacy
  `-opt nostrength|noloop|nolifetimes|noprop|nocse|nodead` keywords change
  nothing (5 fixtures).

## Loop rotation: `opt_rotateloops`

`IRO_RotateLoop` `0x596240` (dump string `0x5eec2a`), called from
`IRO_DoCommonLoopTransformations` `0x54e0a0` (Ghidra 242526) when `+0x219`
is set, turns `goto cond; body: ...; cond: if (c) goto body;` into an
inverted copy of the test before the body. Propagation then folds the copy
with the start value: `cmp n,#0; pople` for a signed counter, `movs rX,n;
...; popeq` for an unsigned one; with a constant bound the guard and the
entry branch disappear. Without rotation the loop is entered by `b cond`.
The PPC compiler has no such pass. `optimize_for_size on` stops it only for
unknown trip counts.

| C spelling | level 2 / rotateloops off | -O4 |
|---|---|---|
| `for`, `while` with one compare | `b cond`, test at the bottom | guard, body, bottom test |
| `for` from 0 to a constant | `b cond` | no entry test or branch |
| do-while | bottom test | same |
| `&&` condition | `b cond`, two tests at the bottom | same (not rotated) |
| `for (;;) { if (i >= n) break; ... }` | top test, `b top` | same |
| `goto cond; body: ...; cond: if (c) goto body;` | `b cond` | same (not rotated) |
| `cond: if (!(c)) goto out; goto body; out:` | `b cond` | rotated |

So a ROM loop entered by `b cond` with the test at the bottom is either a
goto/`&&` loop or a for/while compiled with rotation off.

No compiler build turns rotation off by default: 24 mwccarm builds (2.0,
1.2, DSi) rotate the same 24 of 54 fixtures at `-O4,p` (DSi builds also
rotate goto-spelled loops), and every one has `IRO_RotateLoop`
and accepts `opt_rotateloops`.

**Functions IRO skips.** `IRO_Optimizer` skips everything it does (both
passes, rotation, strength reduction, CSE, propagation, folding; Ghidra
175066-175363) when predicate `0x545850` fails; the backend runs as usual.
It fails for two causes (fixtures compiled at `-O4` equal a copy patched to
fail it):

1. a non-empty inline asm statement (`asm { }`, `__asm__`, or asm in an
   inlined helper, which skips the caller), unless option byte `0x63d6df`
   (`optimizewithasm`, `+0x1fd`, above) is set, which no source can do;
2. an expression naming an object declared `__attribute__((aligned(N)))` or
   packed (static, extern, local, or through a typedef), or a dereference
   of a cast to such a type (`0x545720` finds qualifier bits `0x1f000000`).
   Pointer parameters, aligned struct types or members, `sizeof`,
   `volatile`, address-taken locals and varargs do not trigger it.

A skipped function compiles the same at every level and under every
`opt_*` pragma. WMi_InitCore (ov013) is the only function naming the
32-byte-aligned bss buffer `data_ov013_0213f660`; a fixture with an
`aligned(32)` buffer reproduces its two unrotated loops and three `i<<8`
instruction for instruction (loop 2's registers differ), and rotates
without the attribute (that the SDK declares it aligned is inferred).
Sign: `b test` loops in a rotated region, or the same product twice in
one block, while the draft's output does not
change with level or pragmas. src/ allows no inline asm, so for a draft
the usable cause is the second: declare the referenced extern or static
`__attribute__((aligned(N)))` (as its bss or data alignment allows).

In the ROM, the skip shows only in the SDK: 7 functions have nothing but
unrotated `b test` loops inside the rotated SDK region (02009e18, 0200a0bc,
0200f304, 0200f55c, 020102e4, 02010c58, WMi_InitCore); the skip explains 5
(02009e18 and 020102e4 confirmed by rnd, 0200f304 on fixtures, 02010c58 and
WMi_InitCore inferred), 0200a0bc's loop does not rotate anyway (rnd), and
0200f55c fits a skip but cannot show it: its 18 instructions equal a
skipped fixture and also goto, `optimize_for_size`, rotation-off and
level-2 spellings. 0200f304's 32 instructions equal a natural if/else +
`while (c->state != -3) sleep_on(c->q);` only with IRO skipped; every
IRO-on spelling (goto, size, rotation off, level 2) keeps the loop
unrotated with `mvn r8,#2; b test` but adds `mov r1,r4; ldr r0,[r1,#8]` and
puts the three values in other registers, level 1 differs too, and an empty
`asm {}` does not skip. The trigger is per function, not per object:
`0x545720` fails on any expression node whose type carries alignment bits
(`0x1f000000`), so an `aligned(32)` extern declaration (no aligned
definition) or a local pointer of an aligned typedef (`typedef Ctl CtlAl
__attribute__((aligned(32))); CtlAl *c = (CtlAl *)&ctl;`) skips one
function while others that use the same object rotate. That fits
`data_02120b20`, which rotated SDK functions also use: 0200f304 and
0200f55c sit in an address run with no other loops, so a file-level
declaration fits (inferred). The matched draft reaches 0200f304's bytes
with IRO on only through goto and `(G *)(u32)&data_02120b20` (read, not
compiled); the aligned-typedef `while` is the natural candidate. The ones
that name a cache-maintenance target (`0x02007b44`-`0x02007bb8`, DC/IC
range routines by their CP15 operations, names inferred) have no rotated
loop. rnd confirmed two on the matched drafts (`game-build-flags.md`,
"Aligned externs in the SDK region"): func_02009e18 as a plain `for`
matches with `data_0211f060` declared `aligned(32)`, also without its
strength-reduction pragma; func_020102e4 as a plain `while` matches with
`data_02121160` or `data_02121140` aligned. No unmatched game function
shows a sign of a skip: none passes a named object to a cache routine, and
the share that names a 32-byte-aligned object (24 of 124) is about chance.
A skip cannot be told from `optimization_level 2` by loop shape alone; the
one skip-only sign (an indexed global's field offset left unfolded) also
comes from `T *t = &arr[i]` with IRO on.

Where the ROM has rotated loops (lib/game split by loop shape at
`0x0201d9d0`: below it 137 guard-and-bottom-test loops and 10 `b cond`
loops, above it 32 and 2918):

- the main-region SDK;
- itcm's boot code, in one function, func_01ff85b8 (see "itcm by
  population");
- the doubly linked list module `0x020415a0`-`0x020416c4` (append, prepend,
  unlink, find, membership, count; 4 loop functions need rotation, its
  neighbours are unrotated): one file built with rotation on (inferred);
- ov013 from `0x02135db0`: NitroSDK's WM library (WMi_SendCommand,
  WM_GetDispersionBeaconPeriod/ScanPeriod, WM_StartDataSharing,
  WMi_CheckStateEx; identified by behaviour and callees, inferred). Its
  WMi_InitCore keeps two unrotated loops because IRO skips it (see
  "Functions IRO skips"; inferred: no SDK source);
- func_ov007_021378ac's loop is the compiler's struct-copy loop (`mov
  r2,#4; ldrh; ldrh; ... subs r2,r2,#1; bne`), produced by a 16-byte struct
  assignment under every setting.

Each of these has a level-neutral spelling with the rotated bytes (guard +
do-while, constant-trip do-while, struct assignment), so the ROM shows
rotation-equivalent code, not that the source was built with rotation on.

## Loop tail branch: `opt_optimizenonregaccess`

`IRO_OptimizeNonRegAccesses` `0x5963e0` (called from `0x54e0a0` when
`+0x21a` is set) gives a single-exit loop a dedicated exit block
(`0x54d3b0`); cleanup then folds the tail to `b<c> body; b exit`. With the
byte off (level 2), the branch goes where the `if` skips:

| tail spelling (exit not the next block, e.g. a switch case) | level 2 | -O4 |
|---|---|---|
| `if (c) goto body; break;` | `b<!c> exit; b body` | `b<c> body; b exit` |
| `if (!c) break; goto body;` | `b<c> body; b exit` | `b<c> body; b exit` |

Loops with a second exit keep `b<!c> exit; b body` at `-O4` too when the
tail is `if (c) goto body;`, with or without rotation off. Under
`opt_rotateloops off` (the game's setting) the inverted `if (!c) goto
exit; goto body;`, a `for` or a `while` gives `b<c> body; b exit`
(fixtures: they differ from `if (c) goto body;` only in those two words;
with rotation on the three rotate). On the game (claude) this took
func_ov003_0213ca88 83 -> 82 and func_0205691c 34 -> 33. When the exit
is laid out right after the back branch all spellings fall through.

## Loop counters merged into `@N` temps

At `-O4` with the usual draft pragmas (strength reduction, propagation and
loop invariants off), the first `IRO_CommonSubs` call leaves one `@N =
(ulong)i` conversion per provider chain; the second pass's `IRO_CommonSubs`
finds them redundant (temp unification `0x579e00`), creates one `@51 =
(ulong)i` at the loop top, and that temp (vreg v16) becomes the
loop-carried counter. The named `i` stays in its own, inactive node. At
levels 2 and 3 there is one pass and the counter keeps the named vreg (v33
on the fixture, after every CSE temp).

Causal checks with a hooked copy: forcing only `+0x20a` on turns level 2/3
objects into the `-O4` ones; forcing it off turns `-O4` into level 2/3;
skipping only the second CSE call (propagation off) gives the one-pass
object. CSE preparation `0x579430` (no-op here), lifetimes and the backend
level gates are not involved. With propagation on, pass-2 propagation and
CSE together also turn three `mul`s into one.

One pass can still merge the counter when the bare conversion is the
largest shared expression (the same counter indexing tables of different
strides); the absorber is then the first temp pass 1 creates, numbered next
to `i`, not at v16.

**Keeping the counter named at `-O4`** (fixtures; zero extra instructions).
The copies come from an if-body whose call argument's address feeds a store
to the same element after the call: CSE call 1 saves that address chain,
leaving `(ulong)i` copies for call 2 to unify. Taking the store address
before the call, with an index conversion of a different type, stops it:

```c
if (X[i].p) { E *q = &X[(s32)i]; rel(X[i].p); q->p = 0; }
```

`(int)i`, `X + (s32)i`, `(E *)((char *)X + i * 0x14)`, `(u32)i` on a signed
counter and a function-scope `q` also work; `(u32)i` on a `u32` counter
does not (call 2 matches integer conversions by result type:
`u8`/`u16`/`u32` indexes become `unsigned long`, `s16`/`s32`/enum `long`).
It gives level 2's exact bytes on the base fixture, affects only that loop,
and needs strength reduction and propagation off (and `opt_rotateloops off`
for for/while). `long`/`size_t` counters also stay named but share one
product.

**A cast in the compare.** func_020d1020's merge came back with a cast in
the counter compare. A compare cast pairs only with a conversion of the
counter to the same type (`int`/`uint`) in the loop body: a call or
`static inline` parameter of that type, or an implicit conversion (an `s32`
counter against a `u32` limit, a `u16` counter promoted to `int`). Index
conversions are `long`/`ulong` and never pair. This happens in the first
`IRO_CommonSubs` call (`0x579fa0`): equality `0x519710` compares result
types through `0x5430f0`; availability `0x5796d0` (Ghidra 272917-272998)
takes the intersection over the body's predecessors, so the test's
conversion becomes the provider (temp from `0x579e00`) only when every
predecessor computes it:

- goto loops tested at the bottom merge at levels 2, 3 and 4;
- rotated for/while (and a test copied by hand before the loop) merge only
  with propagation off or a non-constant start, since propagation folds a
  constant start into the copied test;
- `for (;;) { if (c) break; ... }` never merges.

Fixture pair (an `s32` counter passed to an inline `u32` parameter, level
2): plain keeps `n` as owner; `(u32)n` in the compare makes `@28` the
owner. `(unsigned long)n` keeps the same unsigned compare without merging.
Level changes only which temp absorbs the counter. With strength reduction
off it is a register swap only, so no ROM sign shows it. For a draft: if
xray shows the counter owned by a low `@N` of the compare's type and the
ROM keeps it separate, declare the counter with the parameter's type
(func_020d1020's fix) or cast to `(unsigned long)`/`(long)`; if the ROM
merges it, cast the compare to the type the body passes the counter as.

**Who owns the merged counter.** After CSE leaves `@N = (conv)n`, two
backend steps decide the counter's register. Backend local CSE (`0x505100`,
Ghidra 189297-189323) walks blocks in emission order; each unvisited block
starts a new region (reset `0x503d90`), and the table passes only to a
successor that has a single predecessor and comes later in the list
(`0x505020`); within a region `0x504d50` rewrites reads of a copy's
destination to its source. If any read of `@N` stays unrewritten, the copy
survives dead cleanup (`0x509d00`) and the coalescer (`0x50ad60`, called
from `0x50b5e0` and `0x50b610`) merges `n` into it, keeping the lower vreg
(`parent[max] = min`, Ghidra 193288-193297): `@N`. A top-tested loop keeps
`n` because its body follows the test and inherits the test's table; a read
of the conversion after an if-join merges even there. IR propagation, dead
stores, lifetime splitting and the lowering of `n++` do not decide it
(identical IR and PCode shapes; `opt_lifetimes off` gives identical bytes).

To keep the counter named without changing the instruction set: cast the
compare to `(unsigned long)n` (at level 2 and at `-O4` with SR/prop/LI
off, with or without rotation; at plain `-O4` + rotation off it changes
the instruction count), or use a parameter that is dead by then as the
counter (its lower vreg wins; every header tested). Declaration order
changes nothing. Ownership changes bytes only when the vreg number
changes the colouring. xray logs these merges
(`0x50ad60` is called from `0x50b5f4` once per colouring pass, spill
retries included, and from `0x50b664`; it is re-run until it returns 0;
the parent array is `s16` at `[0x617490]`, length `[0x63d00c + 4*class]`,
still valid after the call; only class 0 is ever coalesced) and reports a
named variable merged into an `@N` temp whose register is wrong. On the
unmatched game functions it found such merges in 36, mostly not counters
(rnd, unpublished). On four current drafts with such a record, numbering
the union as the named variable (an xray what-if; an approximation of
the unmerged graph) fixed no mismatch (read-only xray, this study;
"The unmatched game drafts").

**Constants: a copy or a new `mov`.** The same backend local CSE
decides whether a constant is materialised again (fixtures, hooked
copy). In a region (a root block and the successors with exactly one
predecessor, walked as a tree), a later `mov rX,#K` becomes a copy of
an earlier holder of `K`. Every `if`, `?:`, `(c == 0)`, `&&`/`||`, loop
head or two-predecessor label starts a new, empty region, if-converted
or not ("Backend pass order"); both arms inherit from the block before
them. A goto loop's body is a root too (listed before its only
predecessor, the bottom test). A call ends reuse: before allocation it
invalidates every holder (`0x504c50` -> `0x504150`), after allocation
the call-clobbered registers. A store does not. 0 acts like any `K`.

| call | what it does with a constant |
|---|---|
| `0x471a7d`, before expansion | `mov vN,#K` becomes a copy of an in-region holder (full 32-bit value compared) |
| `0x471e39`, after expansion | a value that is not a `mov` immediate (`0x501390`; `mvn` is not tested) is built from the first in-region holder whose difference encodes (`0x504720` -> `0x501bb0`): `sub rD,rH,#d`, `add` or a shift; -2 after -1 is `sub r2,r0,#1` though `mvn r2,#1` exists |
| `0x502130` veto, in the pre-allocation calls | a constant backend LICM hoisted to a preheader is not replaced before allocation |
| `0x471caa`, after allocation | `mov rX,#K` becomes `mov rX,rH` when `rH` still holds `K` in the region; only the source changes, `rX` is colouring's |

Backend LICM puts a loop's constant in a single-predecessor preheader
after the code before the loop, or in the join itself when an `if` ends
just before the loop; it becomes a copy (after allocation) only when the
earlier holder is in that region. Named constants: with propagation on,
`k = 3; ... k` is the literal at each use and follows the rules above;
with propagation off `k` is held in one register across joins and calls
(callee-saved across a call), and under pressure it is rematerialised at
its use instead of spilled. Select arms: `moveq rT,#1; movne rT,#0` means
no holder of 1 in the region before the select; `moveq rT,rH`, an arm
copying a holder that is live later; `mov rT,#1 ... movne rT,#0` with no
`moveq`, an arm copying a dead holder, then coalesced.

Matcher rule: for a ROM `mov rX,#K` against our `mov rX,rH`, or the
reverse, walk back from the constant's statement to the holder's: a
join or a call between them gives a new `mov`, none a copy. Ignore where
the ROM's `mov` sits relative to predicated code (the final scheduler
moves it). For a hoisted preheader constant only the copy's source
changes; a different destination register is colouring. A constant
built from another where the ROM has `mvn` or `mov`: write that constant
before the other (`k = -100;` before `one = 1;` gives `mvn r6,#99`, the
other order `sub r6,r8,#101`; on func_ov003_0213d528 it scored 54 from
19). Moving a constant also changes how long its holder lives, so the
push set can change.

A holder in a callee-saved register keeps serving after allocation
across calls (fixtures; post-allocation CSE `0x471caa` by pass order,
the site not hooked): a 1 set before three calls is copied by a later
`moveq r1,r5`. Putting the holder's statement before a join takes the
later sites out of its region: each gets its own `mov #0` or `mov #1`,
two instructions fewer on the fixture. On func_02065780 that move
scored 107 from 99 (108 without widening a `u8` local to `u32`).

A holder set before a call gives the store after it a fresh zero
(fixtures; func_ov003_0213e018). The draft zeroed a flag after a call
and then stored 0 to an index: the store reused the flag's register
(`str fp`). The ROM sets the flag's `mov fp,#0` before the `bl`, then
`mov r3,fp` and `str r3`. With the flag's `= 0` before the call the
pre-allocation holder dies at the call, so the index store's zero is a
fresh `mov vX,#0`, coloured by its own neighbours, and after allocation
`0x471caa` turns it into a copy of fp, which still holds 0. That move
alone gave a worse shape on the game (18, an earlier batch) and on the
fixture: the flag's first `if` arm (`mode = 0;`) becomes a copy of the
new zero, so it lives until that arm, and with the element's start
field loaded before the three flag tests that load is also its
neighbour (16 in all): it is pushed in the second sweep, coloured 11th
and takes r0. With the start field read after the three tests (the
second move) it has 15, degree 13 at its scan, below 14: pushed in the
first sweep, coloured late, it takes r3, and the `1` holder then takes
r4: the ROM's region. The margin is one neighbour. A context
fixture (an invented struct, the same entry statements, loops only to
set the spill choice and the callee-saved pool) reproduced our draft's
26 entry instructions register-exact, and with both moves differed from
it in exactly the five lines where the ROM differs; the second move
alone gave our bytes. The game matched with both moves (claude, 8 ->
0, as predicted). Spellings that did not give the ROM on the fixture: a
second `= 0` after the stores (the first removed as dead, also with
`opt_dead_assignments off`); the index stored from the flag; other
flag types; the first arm removed or emptied; `f = f`, `|= 0`, `&= 0`,
an if/else, an inverted arm, a label after the stores; stores or tests
through `static inline` helpers.

## Reproducing a level with pragmas

- Level 2 == `optimization_level 3` + the seven effective bytes off
  (`opt_loop_invariants`, `opt_strength_reduction`, `opt_lifetimes`,
  `opt_vectorize_loops`, `opt_removeemptyloops`, `opt_rotateloops`,
  `opt_optimizenonregaccess`): byte-identical on all 301 functions of the
  pragma study and all 54 of the signature study.
- `-O4` + those off == level 2 on 288 of 301 and 51 of 54. The exceptions
  are the second IR pass: mostly a 20-byte-struct array indexed by `i`
  across calls, where `-O4` shares one `i*20` product and level 2
  recomputes it after each call. Forcing `+0x20a` to 0 at level 4 closes
  every one of them.
- No `opt_*` set reproduces level 2 everywhere. Adding
  `opt_dead_assignments off` fixes the stride/call cases but breaks
  dead-store ones; `optimize_for_size` also changes division by constants.
- Level 3 == `-O4` with the pass count and the backend propagation limit
  both forced to 1 (all 10,560 generated functions; the pass count alone is
  not enough on the derived-pointer fixture). At runtime the pass-loop
  count is always 1 + byte `0x63d6ec`, across 216 optimizer calls.

## Asm signs of a lower level in a ROM function

From 54 neutral fixtures under 48 pragma headers, then a read-only survey
of the ROM:

- **S1, loop entered by `b test`, single-compare test at the bottom.**
  Every level-2 output of a for/while loop has it; no `-O4` output does
  except via the goto spelling (`goto t; b: ...; t: if (c) goto b;`),
  `opt_rotateloops off`, or `optimize_for_size` (variable trip counts
  only). A constant-bound version (`mov rI,#0; b t ... cmp rI,#C`) is not
  produced by size mode.
- **S3, entry guard before a bottom-tested loop.** Never produced by level
  2 from a for/while; evidence against level 2 only when the draft spells
  that loop for/while (a source guard + do-while gives the same shape).
- **S4, an empty counted loop that survives.** Level 2 keeps it; `-O4`
  deletes it (`opt_removeemptyloops`).
- **S5, the same index register multiplied by the same constant in several
  call-separated blocks.** The missing second pass. Weak alone (1 of 4
  positives; counted by a tool with a known branch-classification bug,
  `bl*`-prefixed branches read as calls; effect unmeasured).
- Not signs: one `mul` per use inside one block (level 2 shares it too),
  push sets, and the tail-branch form of `opt_optimizenonregaccess` (0 of
  4192 ROM loops have it).

Signs of level 3 or lower from the level-4-only effects (10,560 generated
functions; level 4 with both effects patched off equals level 3 on all of
them; the second pass changed 12.9% of ARM functions, address modes 0.2%):

- **L-sink.** A register-only value computed before a `bl`, held in a
  callee-saved register and used once after it (it had a dead second use).
  `-O4` holds the operands instead and computes after the call. Not unique:
  `opt_dead_assignments off` or `opt_propagation off` gives the same bytes
  in most cases.
- **L-products.** The same `counter*size` product formed twice per
  iteration (constant in two registers); `-O4` forms it once and holds the
  element address across the call.
- **L-stackload.** A stack-passed argument used as a loop bound is loaded
  just before the loop (after the last call before it) instead of in the
  prologue: the loop depths are missing (see "Pass 2 restores loop
  depths"). Level 2 also loads late for goto loops and kept copies.
- **L-addr (ARM only).** A surviving `add rX,rB,#K` whose uses could all
  have absorbed `K` (`mov r0,rX` call arguments, `[rX]`), from a pointer
  built in two steps (`q = p + K1; r = q + K2`, `q` used elsewhere). `-O4`
  folds `K` into each use. No `-O4` pragma set reproduces it; Thumb never
  shows it. Level 3 holds it only when both link variables are reassigned
  or each link is used twice ("Functions without loops").

ROM survey (boundary `0x0201d9d0`): counts above. All 1592 matched drafts
without a level pragma whose ROM has S1 loops and no S3 loop spell them
with `goto` (this study, old boundary). rnd's sweeps over the matched
drafts (`game-build-flags.md`) confirm it: the game region was built with
loop rotation off, not at level 2 (level 2 breaks 188 of 1717 matched game
goto drafts at boundary `0x02020000`, rotation off none), and goto loops
were the workaround for rotation.

Rule for `brief`: S3 on a loop the draft spells for/while, the loop was
rotated (SDK code, or one of the few rotated game files); S1 and a
for/while draft, `opt_rotateloops off` (the game default) or the goto
spelling; S5 while the draft shares the product, `optimization_level 2` or
`3` for that function. func_0204f6c0 matches at levels 2 and 3 through the
block split above and has no loop, so no ROM sign finds it; only a level-3
compile does. A read-only prototype of these rules (private, this study)
reproduces the survey's loop counts exactly and also flags `opt_*` pragmas
placed before a level pragma.

**Level 4 in the game region, by absence.** Detectors for the
level-4-only effects over all 7,620 ARM functions (counts are functions /
sites):

| region | instructions | L-sink | L-products | L-addr | L-stackload |
|---|---|---|---|---|---|
| SDK (main below `0x02020000`; at `0x0201d9d0` the SDK has 24,321 instructions and the same zeros) | 30,694 | 0 | 0 | 0 | 0 |
| itcm | 2,846 | 0 | 0 | 0 | 0 |
| game | 334,594 | 0 | 13/38 | 4/4 | 3/4 |

The level-4 counterparts are plentiful in the game (130 sites computed
after a call, 308 folded address offsets), and on generated code at level
3 + rotation off the L-sink form takes about 37% of those sites; the game
has 0 of 130. The game hits are explained: L-products in func_020d1020
(level 2), drafts with propagation, CSE or strength reduction off, and two
unmatched functions; L-stackload only in `opt_propagation off` drafts;
L-addr in func_0204f944 (matched at `-O4`: its pointer is assigned on two
paths, which gives the same shape at every level) and three unmatched
functions. So the game is consistent with level 4 + rotation off; 12 of the
6,591 game functions show an L3 form only with `opt_propagation off`,
`opt_common_subs off` or a level pragma; 4 more matched drafts show one
that plain `-O4` reaches (differently typed indexes, a two-path pointer).
The level-4 forms alone prove nothing: one-step pointers and sources
without a dead use give them at level 3 too. These ROM signs are too sparse
in the SDK and itcm to decide between levels 3 and 4; a compile does: with
`optimization_level 3` first, 21 of the 814 matched SDK and itcm drafts
break (rnd, `game-build-flags.md`, "SDK and itcm at level 3"), including
the six predicted from analogs modelled on the drafts (a fixed-point cross
product and distance through the second IR pass, a once-read stack argument
loaded in the prologue, three declaration-order cases; analogs deleted,
rnd's compile is the evidence). So the SDK was built at level 4 with
rotation on.

**itcm by population.** itcm's 60 functions (56 C, all matched; 4
hand-written) fall in three groups, read from the ROM and the drafts (no
compile):

| population | range | functions | loops | likely setting |
|---|---|---|---|---|
| boot/card/DMA | `0x01ff8000`-`0x01ff864c` | 8 C + 4 asm | one rotated (func_01ff85b8) | SDK-like, `-O4` + rotation on (weak) |
| script VM | `0x01ff864c`-`0x01ff92cc` | 25 | 24 loop-free, one goto loop | undetermined |
| game-like | `0x01ff92cc`-`0x01ffad04` | 23 | 9 `b test` loops, all goto | `-O4` + rotation off |

func_01ff9218 belongs to the VM (its context struct has the VM's layout:
`top` at `0x200`, `glob`/`loc` at `0x2c8`/`0x2cc`). The boot group's only
rotated loop is func_01ff85b8's middle `while`: the ROM repeats `cmp
r8,#0; beq` before the body and keeps the loop invariants inside that
guard, which a `while` under rotation off does not give. func_01ff83a8's
guard is a source guard + do-while (level-neutral); the other boot loops
are empty polls, rotation-neutral (inferred from one game analog,
func_0208f29c). So the boot group's rotation rests on one function as
spelled, and a rotated-region test must end at `0x01ff864c`, not before
func_01ff85b8. The VM leans game-like only by its goto loop (inferred).
The game-like group uses game globals and callees and the game's pragma
trio (lifetimes, propagation, strength reduction off); its level 4 rests
on func_01ffa5b4, itcm's one level-3 break (a level-3 respelling may
exist), and rotation off is inferred (goto hides it). No itcm function
has a stack-argument loop bound, `u64` code or a byte/word update at
offset `0x100` or more, and no itcm draft needs a level pragma. Which
level-4 extra breaks func_01ffa5b4 is inferred by elimination: not the
loop depths (four register parameters, and its `opt_propagation off`
removes the recompute), not expression propagation (also gated by
propagation), not the shifter iterations (no `u64`), the address-mode
iterations unlikely (offsets below `0x70`); most likely pass 2's
`IRO_CommonSubs` (a value shared across a branch or call at `-O4`), not
yet compiled.

For a draft: L-addr in the ROM while the draft folds the offset, assign the
pointer on two paths or put `optimization_level 3` first; L-sink,
`opt_propagation off`; L-stackload, the copy spellings under "Pass 2
restores loop depths".

**Pragmas with no compiled trace in the ROM.** No compiled function shows
the shape of loop unrolling (any variant), `avoid_byte`,
`opt_unpromotetypes on`, `big_switch`, `opt_transformcounterloops` or
`opt_reverseloops`; every hit of a pragma-specific detector is in
hand-written asm (`swpb` lock routines, `tools/asm_functions.txt`).
Unrolling never applies to a goto-spelled loop, so the 117 compiled
functions that keep a loop the unroller would transform (89 game matched,
13 game unmatched, 15 SDK) are evidence against it only if their sources
used for/while.

## Functions without loops

In a function with no backward branch, level 2 differs from level 3 only by
`opt_lifetimes` (719 of 3,600 generated loop-free functions; level 3 +
`opt_lifetimes off` equals level 2 on all of them). The other six bytes
level 2 clears change nothing (0 of 3,600 and 0 of 1,300): every loop pass
starts from the loop-header list (`0x54ded0`), empty without a back edge.
The cause is `IRO_SplitLifetimes` (call `0x4f4b35` to `0x5811f0`). Its
clearest shape is a fifth or later stack parameter assigned twice: with
lifetimes on, its first new value is stored to the incoming argument slot
(`str r1,[sp,#16]`, 4 more bytes); with them off it stays in a register.
Otherwise the change is registers, a call-result copy or order, when some
variable has two independent webs. Rotation changes nothing here.

Level 3 vs `-O4` differs on 1,208 of the 3,600: second IR pass only 653
(588 through pass 2's expression propagation, a sink shape; 28
through the block limit), address-mode iterations only 90, both 465 (554 of
the 555 with a two-step pointer or an add-immediate chain: L-addr); the
shifter iterations none. `opt_propagation off` reproduces level 3 on 353 of
the 653 and none of the 555.

All 653 second-pass-only functions are explained by skipping pass-2
calls (patched copies, one skip site at a time and all 528 pairs, 34
sites): one call in 627 (expression propagation 588, the first dead-store
call `0x4f4886` 207, CSE `0x4f46d6` 32, `DoTransformations` `0x4f4a06`
9, `SimplifyIfThenElse` `0x4f4900` 6; overlapping), a pair in 26, none
needing three or the block limit. Of the 26, 20 are two independent
rewrites both needed: expression propagation pastes a pass-1 cast-temp
chain while CSE re-shares a conversion (`(u16)(s16)z`) that copy
propagation and dead stores then remove; or `DoTransformations` turns
`@15 + @15` into `@15 * (1 + 1)`, folded to `<< 1`; or
`SimplifyIfThenElse` drops an `if` whose arms now give the same value.
In 5 one skip covers the other, in 1 either alone suffices. The
`SimplifyIfThenElse` cases change registers or drop a temp (one an
8-byte frame); `DoTransformations` can leave the constant sign below.

The 465 joint cases are mostly one two-step pointer folded by two
alternative routes. With X(p, a) = p IR passes and a address-mode
iterations: X(1, 4) equals `-O4` on 347 (the iterations fold every
chain), X(2, 1) on 200 (pass 2 folds them), both on 149, neither on 67;
iteration 2 is always the last that matters. Rewritten with each chain
in one step (`p + K1 + K2`), 317 of the 465 have `-O4` equal level 3.
The 118 where one pass alone already differs carry a separate pass-2
effect. The joint class needs reused pointer variables: 2 of 107
functions with one `pc = q + K` assignment, 411 of 526 with three or
more. Mechanism: expression propagation (`0x568650`) pastes a link only
if its assignment's use count (summed over every later web of that
variable in the node) is 1 and `0x567980` (PPC
`IRO_VarIsUsedInOtherFNodes`) passes; without def/use lists that check
fails if any other node uses the variable at all. Pass 1 runs copy and
expression propagation before any use-def (inferred: the lists are
empty then), pass 2 has them. On fixtures, `pc = q + 20; pi = pc + 4;`
with both reassigned after an `if` is 48 bytes at `-O4` (`str
r1,[r4,#24]`) and 56 at level 3 (`add r0,r4,#20; str r1,[r0,#4]`); the
same with the second pair in new variables is identical at every level.

Matcher rule (L-addr, loop-free): at level 3 a two-step pointer is held
(`add rX,rB,#K1+K2` kept for `[rX,#off]` or `mov r0,rX`) only when pass 1
can paste neither link: (a) both link variables are reassigned (in
another block, or later in the same one), which pass 2 lifts, so `-O4`
folds by either route; or (b) each link's own web has two or more uses,
which holds in every pass, so only the address-mode iterations fold it
(no `-O4` pragma stops those). ROM holds while a level-3 draft folds:
reuse the pointer variables (a) or use each pointer twice (b). ROM
folds while a level-3 draft holds: give the later pair its own
variables (a), or write the address in one step. Treat "pass 2 +
address modes" as L-addr; look for pass-2 signs (L-sink and others)
only where they show elsewhere in the function.

A new level-3 sign: `mov rA,#1; add rA,rA,#1` feeding an `rsb` or `mul`
where `-O4` shifts. Level 3 can leave `DoTransformations`' `x * (1 +
1)` unfolded and emit it literally (`mov r0,#1; add r0,r0,#1; rsb
r0,r0,r0,lsl #1; mul r0,r6,r0`, 176 bytes, against `-O4`'s `lsl
r0,r6,#1`, 156). On the generated functions the pair (within three
instructions) appears in 18 at level 3 and 2 at `-O4`, none in both;
so it points to level 3 but `-O4` can give it (inferred: when the two
operands become equal only in pass 2's cleanup). No ROM function has it
(7,620 ARM functions, checked with def-use: the add must read the `mov`'s
value; a text-only scan gives 5 false hits where the register is
reloaded in between), so it cannot place any ffta2 function.

A reassigned stack parameter stored to its incoming slot: lifetime
splitting (`0x4f4b35`) runs before CountUsage (`0x4f43b1`); the parameter
keeps its entry web and its earliest reassigned one, later values get `@N`
locals. If what the parameter keeps weighs less than 4 at `0x4fb550`
(the definition counts, hence "3 uses"), it gets no register and each of
its definitions is stored to the slot (`[sp,#16]`, `#20`, `#24` for the
fifth to seventh; `strh`/`strb` for narrow types). A threshold of 1 gives
level 2's bytes on all 11 fixtures. In loops each reference weighs
4^depth, so the store appears there only with stale depths. At plain
`-O4`, putting the first new value in a fresh local removes the store and
gives level 2's bytes. A different store looks the same at every level: a
stack parameter that has a register but is spilled goes to its own slot
(`0x50b260`), seen as `ldr rX,[sp,#N]; str rX,[sp,#N]`; leave the draft as
it is for that one. In the game ROM (6,667 functions, 308 reading stack
parameters), 24 show only the spill form; func_02077520 (spilled
registers) and func_020b7218 (one web, prop off) store new values, and
func_020585b4's conditional `streq r0,[sp,#0x40]` into its seventh
parameter's slot is a spill-back: its prologue has the entry `ldr
r0,[sp,#0x40]` ... `str r0,[sp,#0x40]` pair, which exists only for a
parameter that got a register and was spilled (`0x50b260` makes the
incoming slot its spill temporary; a parameter weighing under 4 has no
register and no such pair). A fixture with ten locals live across a call
loop gives the ROM's `ldr r1,[sp,#N]; bl; cmp; moveq r0,#0; streq
r0,[sp,#N]; ldr r2,[sp,#N]` per site, lifetimes on or off; the draft's
parameter weighs 6 or more (read from its text). So no game function
shows the split store of a first new value. Of the 417 game drafts with
`opt_lifetimes off`, 8 reassign a stack
parameter, and rnd's check (unpublished) found none of them explained by
this store: with lifetimes on they differ in registers or come out
shorter.

For a loop-free draft: level 2 is never needed (`optimization_level 3` then
`opt_lifetimes off`); a store into a reassigned stack parameter's slot
means lifetimes on (draft has it, ROM not: `opt_lifetimes off` or a fresh
local); a sink difference: `opt_propagation off`, then level 3; L-addr, a
`mov rA,#1; add rA,rA,#1` constant or a reorder inside one long block:
level 3.

## Plain `-O4` spellings for the game drafts' pragmas

The game region was built at `-O4` + `opt_rotateloops off`, so a draft's
`opt_*` pragma stands for some other original spelling. 1,078 of 6,546
matched game drafts (boundary `0x0201d9d0`) carry one: strength reduction
off 628, lifetimes off 417, propagation off 322, loop invariants off 188,
CSE off 145; two use `optimization_level 2` (func_0204f6c0;
func_020d1020, whose opt_* pragmas come before the level pragma and are
overwritten by it). Fixture results
(identical `.text` and relocations at `-O4` + rotation off):

- **Strength reduction off** equals converting the counter to the opposite
  signedness at every product site in the loop: `(long)k` for a `u32`
  counter, `(unsigned long)k` for `s32`/`s16` (16 shapes: goto, for, do,
  search loops, nested, `k += 2`, countdown, counter passed to a call; also
  with the other pragmas on both sides). Basis: `IsSafeTypcon` `0x545240`,
  called from `Reducable` `0x596d10`. Use the `long` forms (`(u32)`/`(s32)`
  matched 14 of 16; on an `s16` counter `(u32)` turns `smulbb` into `mul`);
  every site needs it. An inline accessor whose index parameter has the
  other signedness does the same (that the game used one is inferred). With
  loop invariants also off, an index with a constant addend (`i*K + c`)
  still differs. Scaled indexes need nothing: ARM never reduces a directly
  dereferenced 2^k-element index (below). On the drafts (rnd): of all 635
  matched drafts (all regions) with `opt_strength_reduction off`, 85 still
  match with it removed and 550 need it or a spelling. The cast at each
  product or index site replaced the pragma in all 11 drafts tried (e.g.
  func_020597e8 `(unsigned long)i * 0x54` at three sites, func_02066134
  `a[(long)i]`, func_0207ba74 `s->e[(unsigned long)i].f64`, and with
  `opt_loop_invariants off` kept, func_020ac130 and func_ov004_02134798).
  Strength reduction acts on 32-bit, `s16` and `s8` counters used in a
  `mul`/`mla`, a shift-add (`i*3`), a shifted value used as a call
  argument, compare or escaped `&A[i]`, or an unscaled `[base,i]` with an
  invariant non-parameter base; it leaves power-of-two subscripts, pointer
  walks, `u8`/`u16` counters, bases reloaded each iteration and counters
  with conditional second updates. That rule predicted "needs it" correctly
  (397 of 406 drafts it put in the cast class), but 49 of the 101 drafts it
  called inert still need the pragma. The missing sites, mostly visible
  only in the draft text: a pointer local `p = &A[i]` (or `o->arr + i`)
  with two or more uses or a use in another block (any use with propagation
  off; propagation folds only a single same-block use) (23 drafts); a cast
  address `*(T *)(b + i*K + c)` (12); a bit-field of an indexed element,
  because the ARM hook marks a subscript only on a direct add and the
  bit-field access wraps it (call sites `0x547418`, `0x548bd5`) (5); `k =
  i * 2` kept in a local, `i + n/2` passed as a value, and a 1-byte global
  whose base is reloaded from the pool in the loop. With these the
  draft-text rule separates the 49 from the 52 exactly (tuned on those
  drafts). The opposite-signedness cast at the site gives strength
  reduction off's bytes for all of them on fixtures; rewriting a pointer
  local as a subscript does not. With loop invariants also off: a pointer
  rebased at the field (`((T *)&A[0].f)[(unsigned long)i]`) or a
  byte-offset form, and `A[(unsigned long)(i + c)]` for counter plus
  constant; nothing found for `A[i*K + c]` or a nested `A[i*K + j]`.
- **CSE off** equals a different conversion spelling at each repeat (`i`,
  `(u32)i`, `(unsigned long)i`; 5 shapes; `&r[i]`/`r + i` and commuted
  operands do not work). Of all 148 matched drafts (all regions) with
  it, 33 still match with it removed and 115 need it (rnd).
- **What CSE off changes.** Byte `+0x1ff` gates exactly the two
  `IRO_CommonSubs` calls (`0x4f46d6`, one per pass): a copy skipping them
  equals `opt_common_subs off` on all 11,200 generated functions, and one
  skipping only the preparation `0x579430` equals `-O4`. Backend local
  CSE (`0x505100`) depends on the level, not on this byte, and merges
  same-block repeats either way. On two generated corpora at the game
  setting (751 of 6,400 and 1,335 of 4,800 functions changed), 60% and
  87% of the changes are visible repeats (a product, sum, shift or field
  load again after a call or join; a stack argument reloaded after a
  call; a repeat folded into a shifter operand); the rest are operand
  order (the other operand takes a commutative op's shifter slot),
  registers (a global read twice in one block), schedule order, and a
  stack argument kept in a register (inferred: its usage weight). It
  interacts with the other pragmas: with strength reduction off it acts
  on 408 and 86 functions where it is inert at the game setting (SR off
  leaves index products for CSE), never the reverse; with propagation
  off it acts on 35 and 519 more and stops acting on 27 and 21. So in a
  draft with both, the CSE pragma may be needed only because
  propagation is off. Spellings that give its bytes on fixtures (at the
  game setting and with SR, propagation or lifetimes off): a product in
  a size context as `n * sizeof(T)` (a `size_t` product, so another
  expression; not for an `s16` count, where `smulbb` becomes `mul`, and
  in a loop with SR on it also stops SR on that product); an inline
  accessor whose index parameter has the other signedness, at one of the
  two sites only (`static inline T *at(T *a, u32 k)` for an `s32` index;
  at both sites they merge again); for a load on both sides of a join,
  only another lvalue type at one read (`*(u32 *)&v->h`), natural only
  through a second typedef view. No spelling for commuted operands, a
  shift form of the product, a named temp (CSE on's bytes), operand
  order, or a global read twice. ROM shapes (read only, 115 drafts that
  need the pragma against 300 control drafts): the same load twice with
  no store or call between, across an if-converted join (`ldr r3,[r5];
  ldr ip,[r5]`), 11 against 0, a CSE-off sign; a stack argument reloaded
  after a call, 15 against 6 (also a propagation-off shape); one element
  address in two forms (`ldrb rX,[rB,rI,lsl #k]` + `add rP,rB,rI,lsl
  #k`), 26 against 2, but plain `-O4` makes it too.
- **Propagation off, on the game.** Of all 339 matched drafts (all
  regions) with it, 55 still match with it removed and 284 need it (rnd).
  Read from the ROM, the pragma's shapes are: a value computed before a
  call and used once after it (sink), constant arithmetic left unfolded, a
  constant kept as a `movcc`
  source or loop operand, a product formed again after a call, the
  stack-bound depth case, a constant held across a call. But those shapes
  do not predict which drafts need it: of 191 drafts with none of them, 161
  still need the pragma, so most of its effect in the game is on
  instruction order or register choice, which the ROM alone cannot show.
  On fixtures the sink also yields to the self-test (`t = E; if (t != E) t
  = 0;`), a matching device; no natural spelling is known for the
  constant shapes. Two `-O4` shapes look like pragma shapes and are not:
  `mov rX,#K; rsb rX,rX,#0` (how `-O4` builds `-K`) and `umull` + `mla` for
  a 64-bit multiply by a literal (propagation off gives `smull`).
- **Propagation off when only order or registers differ.** On two
  generated corpora at the game setting (6,400 and 2,400 functions),
  propagation off changes 2,445 and 788; 619 and 398 of those differ
  only in order or registers, and 149 and 313 of those show none of the
  ROM shapes above. Copies that skip one propagation-gated call at a
  time decide each: expression propagation 373 of the 462 invisible
  cases, self-assignment propagation 74, copy propagation 3; pass 2's
  depth recompute decided none of the 1,017 order and register cases.
  - Expression propagation (`0x568650`) pastes a named temp's expression
    into its use when the temp has a single use in the same flowgraph
    node, no store or call between kills its inputs, and the types agree;
    the definition then dies. Code generation walks the use's statement
    tree: the scalar binary handler `0x537830` reserves the parent's vreg,
    then emits the left operand, then the right, then the operation, with
    no cost or register-need ordering; an assignment (`0x4f6790`) emits
    the value before the address, call arguments go left to right, a
    compare left then right. So at `-O4` a pasted temp is computed, loads
    included, at its operand's position in a left-first walk of its use;
    with propagation off each temp is computed and numbered at its own
    statement. The first schedule follows that input order where its
    keys tie. In register-pressure mode it follows it wherever
    pressure costs tie, which is most picks there ("Register-pressure
    mode"). With scheduling off on both sides the differences stay.
    On ARM a conversion of a variable (`s16 e1 = b`) is pasted at every
    use, even a second one (observed, not traced).
  - The frontend (`0x4e3700`) puts the cheaper operand of an inline `+ *
    & | ^` first, but a named temp is a cost-1 leaf, so pasted temps keep
    source order. Propagation off evaluates operands in definition order
    but combines them in source operand order (`sub rd,u,t` with `t`
    computed first); no single `-O4` expression does both.
  - The swap exactly (`0x4e3700`, whole function; PPC `CExpr.c`): an
    integer constant right operand keeps the order; an integer constant
    left is swapped right; a float constant goes left; a result type
    other than integer or float keeps the order; otherwise the operands
    swap when the left cost is greater than the right (unsigned). Ties
    keep source order; nothing else is tested (no option, pragma,
    `volatile`, call, signedness or width). It runs at parse time in each
    operator builder, before any IR pass, at every level and under every
    pragma, for `+ * & | ^` and also `==` and `!=` (and member offsets).
    Never swapped: `- << >> / %`, `< > <= >=`, `&& ||`, op-assigns,
    pointer compares; pointer + integer puts the pointer left whatever
    the source order. A temp that becomes a constant only through IR
    propagation is not a constant here.
  - Cost (the node's cost byte, a register-need count): constants and an
    object's address 0; any variable read 1 (parameter, local, global,
    `volatile`, a named temp), as are `p->f`, `*p`, a cast, `-x`, `x++`
    and `b << 4`; a binary node takes the larger child cost, plus 1 when
    they are equal (cap 200); an integer multiply adds 1 after the swap
    (`a*b` 3, `a*12` 2); a call is 4 whatever its arguments. So `a+b`,
    `q[i]` are 2, `a*b`, `(a+b)+(c+d)`, `c ? a : b` 3, `f()*b` 5.
  - Where the costs are written (binary read; 39 probes through a
    traced copy, each `(s64)(T) * (F)`). Leaves (`0x4cbfe0`, zero-filled):
    integer and float constants and an object's address cost 0. The
    one-operand builder `0x4cc0b0` (indirection, conversion, `-`, `~`)
    keeps the child's cost and makes a 0 into 1, so a read of a variable
    is 1, and so is a cast of an array object, `(char *)tab`. The
    two-operand builder `0x4cc100` (add, subtract, shifts, `& | ^`,
    compares, the comma, a member offset) gives the child cost plus 1
    when the two are equal (cap 200), else the larger, so a constant
    child never raises it. The multiply builder `0x4cc220` adds 1 after
    the swap (`0x4cc362`) for an integer result wider than two bytes;
    `x*0` and `x*1` are folded first and leave no node. An index or a
    pointer-plus-integer (`0x4ccbb0`) is scaled through that multiply
    builder, then added: a variable-index read of 4-byte elements is
    IND(ADD(address 0, MUL 2)) = 2 (every spelling tried: `k[t]`,
    `*(t+k)`, 2-D, through a pointer or parameter, cast or negated
    index, 2-byte elements, `*(s32 *)((char *)t + (k << 2))`, whose cast
    makes the base 1); byte elements, scaled by 1, cost 1. Field reads
    of a local or parameter cost 1 in every spelling (`(&w)->q`, `((s32
    *)&w)[1]`, `(s64)w.q`, identities such as `w.q ^ 0`, `- 0`, `/ 1`,
    `1 ? w.q : 0` fold at parse time); a comma `(k, w.q)` and a field at
    a variable index cost 2. A `?:` with constant arms costs 2.
  - A natural cost lever: `v * 16` for `v << 4`. The multiply costs 2
    (a shift by a constant 1) and the optimizer emits the same `lsl`, so
    it raises an operand to 2 with no new code; a cost tie then keeps
    source order (fixture: exactly one `orr`'s operands exchange). Sent
    for func_020d52e0's line-129 `orr`, where a `?:` with constant arms
    (2) faces the shifted field (1): predicted 33 -> 32 rows, not yet
    compiled on the game. A scan of the unmatched drafts for exchanged
    commutative sources found only this and func_ov000_01ffd29c (below);
    the others are colouring, slots or statement order.
  - After the swap, codegen keeps the tree's order (`OP rd,rL,rR`, `mul
    rd,rL,rR`, `cmp rL,rR`; `mla` takes the product's order), except that
    a shift-by-constant operand of `+ & | ^` always takes the shifter
    slot and an immediate on either side of a compare is folded (`5 < a`
    is `a > 5`). `x = y OP x` (commutative OP; a local, global or field)
    becomes `x OP= y` in the IR, so `x` is the left operand (site
    `0x560580` inferred from static reading). Calls in one expression are
    emitted in a left-first walk of the swapped tree: `f0() + f1(a) +
    f2()` calls f2, f0, f1; `f0() + (f1(a) + f2())` calls f0, f1, f2; `-`
    keeps source order. With propagation off the classes are the same (66
    fixture families). Thumb: the same swaps, but two-address
    `ands/orrs/eors/muls` let the allocator pick the destination, so
    several ties no longer differ.
  - Call order (fixtures, ARM, game setting; propagation off, Thumb and
    struct-returning calls not tested): calls run in a left-first
    post-order walk of the swapped tree: a callee after the calls in its
    own arguments, arguments left to right (stack arguments too), the
    left operand's calls before the right's, and every call of a
    statement before any of its other code (loads, arithmetic, the
    store). So "value before address" above holds for the non-call
    parts only: `ps()->a = g()` calls ps, then g; `q[f()] = g()` calls
    f, then g. Every call node gets cost 4 at `0x52879a` (in `0x528730`,
    PPC `CExpr_FuncCallSecondPass`), whatever its arguments; a cast or
    unary `-` keeps the 4. The IR passes keep calls inside expressions;
    after them ExpandIR1 (`0x5818e0`, reducer `0x582200`) reduces a
    binary node left then right, a call's callee then its arguments in
    list order, and then hoists the call (`0x581b80`) into `@t =
    call` plus a use of `@t`; ExpandIR2 (`0x582620`, reducer `0x582b70`)
    emits each hoisted assignment as its own statement before the user
    statement, in reduction order. On 103 fixture functions the hoist
    order equals the `bl` order exactly; runtime helpers (`_s32_div_f`,
    `_fadd`, `_fmul`) are made later and follow their operands' calls.
    `&&`, `||` and `?:` keep source order. A statement `t = f();` is
    never pasted into its use, nor is a load into a named local before
    a call (why expression propagation skips them was not located), so
    the "pasted past the call" rule below holds for loads and
    arithmetic, not for named call results. Gotchas from the costs: a
    named local costs 1 and goes left of a call (`t = f(); g() + t`
    calls f, g and gives `add r0,t,g`); `f()*2` costs 5, so `f()*2 +
    g()` calls g first while `(f()<<1) + g()` calls f first; `f() -
    g()` costs 5, so `f() - g() + h()` calls h first; `==`/`!=` swap
    (`f() + g() == h()` calls h first), `<` keeps source order. The
    first call is the leftmost-deepest call of the swapped tree, so no
    single expression runs a call before its left sibling's (or a left
    ancestor's) calls, or a load before a call of its own statement.
    Those orders need a named local: `bl f; bl g; add r0,g,f` is `t =
    f(); u = g(); u + t`; `bl g; bl f; sub r0,f,g` is `t = g(); f() -
    t`; `bl h; bl g; bl m2` with `m2(g(), h())` is `t = h(); m2(g(),
    t)`; g before `ps()` is `v = g(); ps()->a = v`; a load before the
    call is `t = p->a; t + g()`; `bl f; bl g; bl h` summed `(f+g)+h`
    is `t = f(); t + g() + h()`.
  - Matcher rule (fixtures, ARM) for one `OP rd,rX,rY` (OP `add and orr
    eor mul`, an `mla` product, `cmp` of `==`/`!=`): cost(X) = cost(Y),
    write `X OP Y` (the other order swaps the operands); cost(X) <
    cost(Y), both orders give identical bytes, stop trying the other
    order; cost(X) > cost(Y), no inline order gives it: if Y is `v <<
    n`, write `v * (1 << n)` (cost 2, the same code, a tie); otherwise
    put X in a named local, which can renumber (below) (`t = X; ... t
    OP Y`; cost 1, pasted back at `-O4`), as for
    `add rd,sum,c` from `a+b+c` or `eor rd,mul,a`. An integer constant is
    always the immediate; a soft-float constant is always argument 0
    (`_fadd(2.0f, a)`; `float k = 2.0f; a + k` gives `_fadd(a, 2.0f)`).
    For `OP rd,rY,rx` with rd = x, write `t = Y OP x; x = t;`. `<`, `>`,
    `-`, shifts and pointer compares follow the source order. Reorder or
    regroup calls so the swaps give the ROM's call order, or split the
    statement (`t = f1(a); t + f0()`).
  - The named temp renumbers (func_ov000_01ffd29c; a fixture equal to
    the draft's 46 instructions with registers kept, hooked dumps). In
    the ROM's `smull` the high half shares a register with Rs, which
    holds a record field, so the table entry is the first operand. A
    variable-index table read `tab[k]` costs 2 (as `q[i]` above) and
    a field 1, so `fxm(tab[k], l.y)` becomes (field, table)
    whatever the source order; equal costs (two tables, a constant
    index) keep it, and every field-side spelling costs 1 (above). A
    named temp for the table read
    (the lever above; the draft's third product already has it) gives
    the ROM's operand order but 39 rows off where the draft has 4: the
    staged load and its address number in their own statement, ahead
    of the previous product's temps, and the sweep order changes. The
    graph is the same role for role, and renumbering only the table
    addresses changes no colour, so the ROM looked like our graph and
    numbering with the table as the first operand and no temp. A zero
    term confirms it: `fxm(tab[k], l.y + (i - i))` (or `(i ^ i)`) gives
    the field side cost 2, the tie keeps the source order, the
    optimizer deletes the term, and the code generator's tree is ours
    with the multiply's operands exchanged, no temp: the fixture is
    ROM-exact, 46 of 46 instructions with registers. `(i & 0)` and `(0 *
    i)` fold at parse time (cost 1, unchanged) and the comma keeps the
    order but puts the field in a temp (17). So the original had
    something on the field side costing 2 at parse time that the
    optimizer removed; what is not known. 54 staging placements and
    orders, block scopes, an inline helper, and table reads spelled as
    byte-pointer sums (new shift code) all stayed at 35 or more. The
    zero term was sent as an edit (predicted a match; not natural code),
    not yet compiled on the game.
  - Matcher rule: read the ROM (the first-schedule input, `xray.py sched`,
    where the scheduler lifted a taller chain) as a left-first walk per
    statement; a single-use local is computed where it is used, wherever
    its definition stands. If the operands are computed in source operand
    order, write them so; for `+ * & | ^`, a costlier operand computed
    and listed first needs a named temp (`t = big; x = t | small;`). If
    the right operand is computed first but listed second (two register
    operands), no `-O4` expression gives it: when the late operand is a
    shifter operand, swap the commutative operands; otherwise the early
    one comes from a kept statement (a second use, an earlier block, or a
    store or call between that may alias its load); with none of those,
    propagation off is likely. A single-use value computed before a call
    and used after it is pasted past the call; if it feeds a value used
    twice, compute that value before the call. Spellings derived this way
    fixed 7 of the 373 expression-propagation cases (the shifter-slot
    swap; a kept consumer moved before a call), so most have none.
  - Self-assignment propagation (`0x56a3b0`; only skipping both its calls
    undoes it): `x = E; x op= c;` before a goto or do-while loop is
    merged into one statement (registers renumber, the `orr`/`lsl` moves
    after the counter's `mov #0`). Natural spelling: join it, `x = E |
    1;`, or read a new variable `y = x | 1;` in the loop (identical with
    lifetimes, SR, CSE or LI also off); it equals propagation off on 75
    of 97 generated functions where the pragma acts, but changes 91 of
    303 where the pragma is inert, so use it only where the pragma acts.
    `x = x | 1`, reordering and retyping do not. 45 of the 74 need pass
    1's stale depths; every `+=` case does, so at correct depths `+=`
    seems exempt (inferred: `0x569c20`, not traced).
  - Copy propagation, order only: a constant argument held in a variable
    (`{ s32 a = 7; f(GP, 0x11, a, ...); }`: propagation off sets `r2`
    before `r1`; 13 spellings failed), and the 0-first boolean (below).
    No spelling either for loads into named locals, or for a stored
    constant read back by its high half (an instruction difference,
    `lsr #16` against `asr`).
- **A named variable in the wrong register.** A value takes the lowest vreg
  among the copy endpoints that survive backend CSE (numbering stages in
  "Vreg numbering and xray's what-ifs"). A named local loses its number
  when a temp copy of its value is read outside that copy's region: merged
  by the coalescer, or all its reads forwarded, or folded away by IR
  propagation (the last two leave no merge record). Four shapes make such a
  copy: the same no-op conversion computed twice, one read after a join
  (CSE); an expression assigned and repeated after a join (CSE); the value
  of `x[k++]` used (assignment serialisation); an if/else or `?:` assigning
  one variable (code generation). On fixtures the first flips with
  `(unsigned long)` in the compare or the conversion's type declared, the
  third by splitting `x[k] = ...; k++;`, the second only with a different
  push list, the fourth not without new instructions. Casts on two game
  drafts (func_02085c0c, func_020a88d8) did not flip them. Two later
  game results (whole-function fixtures register-exact with the drafts
  before the edit): func_02085c0c's `u8` local was coalesced into a CSE
  conversion temp (numbered below the declared locals in that fixture,
  so coloured after two pointer locals); one use written as the conversion itself, `(u8)(v
  >> 3) * tw` for `r6 * tw`, leaves one conversion use and no temp;
  with `r6` then declared after `r5` and the two pointer locals'
  declarations swapped, the colour order is the ROM's: 17 -> 12, as
  predicted (claude). The rest is one block the ROM computes in
  statement order where our first schedule (no pressure pick) orders
  by height; every statement and declaration order, labels and an
  empty `if` left it unchanged on the fixture. Under
  `opt_lifetimes off` func_ov011_0213ec38's copy loops,
  `a[k++] = s[i++];`, coalesced every post-increment temp into `i` and
  `k`, and each union kept a temp's low number, so `i` was coloured
  after four locals; split as `a[k] = s[i]; i++; k++;` the counters keep
  their declaration numbers. With `i = 0;` at the head of each arm
  (the zero holder then leaves an else-if test's region, which gives
  that test's `moveq r0,#0`) and `i` reused as the final loop's counter:
  37 -> 0, matched (claude; the fixture: 287 of 287 instructions equal
  to the draft's before, the ROM's after, registers exact, immediates
  blanked; lifetimes off alone 79 rows off, with the split 18).
- **Propagation off**, one case: constant arithmetic done at run time
  matches when the value is read back from the field just stored (`s.a =
  C; s.b = s.a - D;`); the stale-depth case has the self-test above.
- **A boolean flag set 0 first.** The ROM's `cmp; mov<cc> rD,#0;
  mov<!cc> rD,#1` (the 0 under the tested condition) is what drafts got
  with `fl = c ? 0 : (fl = 0, 1);` and propagation off; plain `-O4` gives
  `mov<cc> #1; mov<!cc> #0`. The frontend lowers `c ? 0 : 1` and `if (c)
  fl = 0; else fl = 1;` to the same diamond. RebuildCondExpressions
  (`0x56f640`, from `IRO_RegenerateExpressions` `0x571760`, gated by
  `opt_rebuildconditionals` `+0x214`) sends a join node with exactly two
  predecessors to `0x56e480`, which builds `fl = ECOND(c, 0, 1)` when
  each arm holds nothing but an assignment to the same local; then
  `0x563bf0`, in `IRO_DoTransformations` (`opt_arithtransformation`
  `+0x213`), folds an ECOND with arms {0, 1} into a compare value, which
  code generation gives 1 first. A diamond left alone is if-converted
  then-arm first, the ROM's order (both lowerings observed, not traced).
  Propagation off keeps the comma arm as two statements (`@12 = 1; @9 =
  @12`), so `0x56e480` rejects it; any one of the copy or expression
  propagation calls left on reduces it and the rebuild fires. ROM census
  over the drafts: 0-first pairs 20 in propagation-off drafts and 71 in
  plain `-O4` ones, 1-first 107 and 919. Natural spelling (fixtures; the
  same bytes with and without propagation off): give the join a third
  predecessor, an else-if chain into one variable ending in one
  `return`: `if (A) fl = 0; else if (B == K) fl = 0; else fl = 1; return
  fl;`. Only the last guard has to join the chain (earlier `return 0;`
  guards may stay), a `goto` to the shared return works too, and the
  last test may sit in an `else` block after other work, or follow a
  guard arm that calls and then sets 0. Arm order is source order:
  writing the 1 arm first gives 1 first. On the game (rnd): func_0205ba88
  and func_02061d18 match with the chain, with and without `opt_propagation
  off`, so neither needs the comma device or the pragma (the matching
  guide now gives this form first). Whether the 71
  plain 0-first drafts all have such a join is not checked. No spelling
  for a single two-armed diamond with no other way into its join: `fl =
  (a == b)`, `!x`, `c ? 0 : 1`, if/else, `if (c) return 0; return 1;`,
  `fl = 1; if (c) fl = 0;`, a one-case switch and a store to a field in
  both arms all fail (as the flag, a return value, an argument or a
  field). There, `opt_rebuildconditionals off` or
  `opt_arithtransformation off` with a plain spelling gives the device's
  bytes on fixtures (one field store only with the latter); both are
  function-wide and act elsewhere. Those fixtures tested the diamond at
  the function's start. For `if (c) return 0; return 1;` what decides
  it is the number of edges into the block that holds the test (41
  fixtures, the same with propagation off). RebuildCondExpressions'
  dispatch (`0x56f640`; PPC the same `if / else if`) offers a node with
  exactly two predecessors only to `0x56e480`, which declines a return
  diamond, and never to the return rebuild `0x56f370`; so the diamond
  is if-converted in source order, 0 first. With 0, 1 or 3 or more
  predecessors `0x56f370` builds the compare value, 1 first. 0 first:
  right after an if/else, an if without else (also an outer join over a
  nested if), a one-case switch with default, a loop with one `break`,
  or an earlier guard `return` followed by an if; statements between
  the join and the test do not matter. 1 first: at the function's
  start, after a call in the same block, after a plain loop exit (one
  predecessor with rotation off), after an earlier `return` alone, an
  else-if chain or a two-case switch with default. Unrebuilt polarity
  is source order (`if (v != 0) return 1; return 0;` gives `movne #1;
  moveq #0` both ways), and a rebuilt `u8` return keeps an `and
  r0,r0,#0xff` after the pair. A flag held in a variable (`fl = c ? 0 :
  1`, if/else into `fl`, `return c ? 0 : 1;`, `return v != 0;`) is 1
  first after a join too (its own join is the node rebuilt); a field
  stored in both arms is never rebuilt and is 0 first anywhere.
  func_02061488 (matched; rnd) fits: its tail `if (*(s32 *)(o + 0x25c8)
  == 0) return 0; return 1;` is entered from the then-arm (a nested if)
  and the else-arm, two edges, giving `moveq r0,#0; movne r0,#1` with no
  pragma. Rule: ROM 0 first with an if or if/else just before the tail,
  the plain if/return tail; ROM 1 first right after such a join, `return
  c ? 0 : 1;`, a flag variable or `return x != 0;`; ROM 0 first with no
  two-way join before it, the else-chain above. Not compiled: two
  `break`s or a 4-way switch (predicted 1 first), and a `for` exit with
  rotation on (predicted 0 first).
- **Loop invariants off.** Of all 191 matched drafts (all regions) with it,
  17 still match with it removed and 174 need it (rnd). The pass
  (`0x54e0a0` to `0x57f0c0`/`0x57efc0`/`0x57f180`) hoists a load only from
  a node flagged must-reach (node `+0x3b`): with rotation off, the loop
  test and do-while bodies, never a for/while body; the ARM callback
  `0x472260` refuses `p + K` with K up to `0xfff`. Visible effects at the
  game setting: a pointer-based bound reloaded at every test, widened
  narrow stack arguments, and register order. On fixtures an operand write
  the pass sees but a later transformation deletes (`x = (0, x);`, or `x +=
  z;` with `z = 0`) gives the pragma's bytes, but no programmer would write
  it, so the pragma stays the tool. Natural code covers two cases. A loop
  bound read through a pointer in the loop test (no store or call in the
  loop) stays in the loop when its struct field is declared `volatile`; on
  the game that replaced the pragma in func_020334f0 (`volatile u16 cnt`)
  and func_020fee04 (`volatile u8 b85`) (rnd). A narrow fifth or later
  stack argument declared `s32`/`u32` is loaded in the prologue as with the
  pragma on fixtures, but on two game drafts it did not match
  (func_020934d0, func_0203dde0). No natural spelling for global or
  address-taken loads or register arithmetic. Nothing found for
  func_020d1020's level-2 product placement.
- **Lifetimes off** keeps all webs of a variable in one object, so they
  share one vreg. `IRO_SplitLifetimes` (`0x5811f0`) runs once after the
  pass loop; it splits non-volatile locals and parameters without a
  bitfield type (two webs join through a reaching definition or a
  read-modify-write). Its first and last connected definition/use components
  retain the original Object; renamed middle components become `@N` Objects
  prepended through `0x4a49c0`/`0x4a3e90`. Their list positions, not their
  names, place them before older Objects. For an ordinary overwritten local,
  the retained components are commonly the synthetic entry and earliest real
  web; see [mwccarm-lifetimes.md](mwccarm-lifetimes.md). No free construct joins two webs (dead reads, `v =
  v`, `volatile`, block scope: none). Declaring one variable per web
  matched lifetimes off on 49 of 120 neutral functions, but on three game
  drafts the hand split was identical to just deleting the pragma (the
  compiler splits those webs itself), so it is not a spelling for the game.
  What does work on the game: of 10 lifetimes-off drafts that reuse no
  variable, 8 still match with the pragma deleted.
- **What lifetimes off adds.** Where it makes a function longer
  (generated corpora: 11 to 158 functions per corpus, never shorter
  except in one high-pressure loop-free corpus), the one cause is the
  shared vreg: it is live across a call if any web is, and interferes
  with everything any web interferes with. Four results: (A) boundary
  copies, a web that alone would sit in `r0`-`r3` (an incoming
  argument, a call result, an outgoing argument) now needs a `mov`
  (`mov r6,r3 ... mov r0,r6` for `mov r0,r3`; `lsl r8,r7,#1; mov r0,r8`
  for `lsl r0,r7,#1`); (B) a `v = w` copy is no longer coalesced: a
  temp that swaps two bounds into order and is then reused as the loop
  counter (`j = ay`) keeps `mov r5,r2`, since its swap web holds the old
  value while the other is rewritten; (C) one
  more callee-saved register pushed, which can turn a frame whose local
  sits in the pushed `r3` slot (`push {r3,...}`, `add rX,sp,#0`, no
  `sub sp`; 126 ROM functions have that frame) into `sub sp,sp,#4` plus
  an `add sp` per return; (D) spills under pressure (inferred from
  counts). It adds no store of a new value to an incoming slot.
  - When `-O4` keeps webs together: two webs of a variable share one
    object only if a real use joins them, if it is a parameter (the
    entry web and the earliest reassigned web), or if it is read
    uninitialised on some path (`IRO_SplitLifetimes` never renames the
    entry component).
  - Spelling for (A) on a parameter (fixtures): keep the parameter for
    the web that is computed and live across calls, and give the
    call-result web a fresh local; that equals lifetimes off on 84 of the
    95 generated parameter functions where it is longer. For a local,
    none of 13 spellings and 4 type variants gave (B) (block temps, one
    temp for both swaps, xor swap, min/max, an inline `order(&a, &b)`,
    the counter assigned before the swap, a dead parameter as counter,
    narrower types), so keep the pragma.
  - On the game (ROM read, drafts not compiled): func_020976e0's `mov
    r5,r9` before its loop with `push {r3, r4-r10, lr}`, `sub sp,sp,#4`
    and `add sp` on 3 returns is (B) plus (C), the swap fixture giving
    the same 5 instructions (its 0x14 bytes); func_02097344's `mov r5,r2`
    is (B); func_02077520 looks like (D) (inferred). None has a parameter
    with two independent reassigned webs, so all keep `opt_lifetimes
    off`.

**Scaled indexes in ARM.** The ARM backend's `IRO_IsAddressMultiply`
(`0x472320`, installed by `0x4eac10` in a callback table at `0x5e5e56`; no
function is defined there in the older Ghidra export) returns true in ARM
for an integer shift by a constant or a multiply by a power of two (EMUL
inferred: no fixture reached it), and false in Thumb (`cmp byte
[0x63d4fc],0` at `0x472332`). `MarkSubscript` (`0x545520`) then flags the
shift and its add as a subscript, which
strength reduction skips (`0x51e820`, `0x51e910`). Patched either way it
flips; Thumb with the patch gives ARM's counts on 81 of 81 fixtures. At
`-O4` + rotation off ARM keeps `[rB,rI,lsl #k]`, `add rT,rB,rI,lsl #k;
[rT,#off]` and `lsl rT,rI,#1; ldrh/ldrsh/strh [rB,rT]` for directly
dereferenced 2-32-byte elements, and reduces 1-byte global arrays,
12/20/24-byte strides, `&A[i]` passed to a call, a cast between `*` and
`+`, and `A[2*i]`; `u8`/`u16`/`s64` counters are never reduced. A ROM loop
with a scaled index is `base[i]` with an `s32`/`u32` counter and needs no
`opt_strength_reduction off`.

**Stack-array bases.** Level 4's extra address-mode iterations never
change a stack base `add rX,sp,#K` (0 of 2,200 generated functions; the
use predicate `0x512570` refuses stack addresses into `mla` and
`[rB,rI]`). func_0206776c's base recomputed per read at level 3 is a side
effect of a freed register: the second iteration folds an unrelated
two-step chain, a callee-saved register frees up, and the base stays in
it. So a per-read stack base points to level 3 only when the function also
has a register-freeing partner (a held two-step address, or a value held
across a call). `0x569c20` (whether a self-assignment step is cheap) and
Delinearize's other callers have no level-dependent output.

## Other compiler builds

All ten 2.0 builds (base, sp1 to sp2p4) contain the same level machinery
(same instructions and constants at every point above; sp2p3/sp2p4 move the
level byte to `+0x1fd` and add the pragma `aggressive_hoisting`), and on
fixtures the functions whose output depends on level, rotation, the second
pass, the propagation limits, stack-load placement, the block limit,
counter merging, the tail branch and the IRO skip are exactly sp1p5's in
every build. So a build switch (`tools/compiler_overrides.txt`) and a level
pragma can be tried independently, and no level or rotation shape points
to a build. Build-specific ARM shapes found: base/sp1/sp1p2 at levels 2-4
miscompile `t = a >> 2; use(t + (t >> 2))` into an `add r0,r4,r5,asr #4`
reading a never-written r4; sp2p2-sp2p4 drop the `mov #0` and second `mla`
of a `u64` multiply by a value with a zero high word. The first is a
peephole fold of `mov t,s,SH #k1` into `OP d,t,t,SH #k2` that misses Rn
being t; sp1p5 adds a guard (`0x5895b0`-`0x5895e1`) refusing Rn == Rm. Its
visible form (an unpushed callee-saved register read before any write) is
absent from the ROM. base/sp1/sp1p2 also drop the `lsl #24; asr #24` of
`(signed char)(u >> 9..24)` (no ROM trace). sp1p6 and sp1p7 differ from
sp1p5 in one interference-builder change (`0x50a760` in sp1p6) that alters
allocation in 9 of 1,040 spill-heavy generated functions (plus
EvaluateConditionals/SimplifyConditionals changes with no fixture
effect).

## Thumb

The findings of the first study round hold in Thumb (148 fixtures, both
modes) except: the address-mode iterations change nothing (Thumb cannot
encode the offsets); strength reduction also turns a power-of-two-scaled
index into a pointer step (`adds r5,r5,#4; ldr r0,[r5,#0]` at `-O4`,
`lsls; ldr [r5,r0]` at level 2; ARM indexes at both), so
`opt_rotateloops off` alone equals level 2 on none of 13 indexed loops,
and with `opt_strength_reduction off` on all 13;
`opt_lifetimes` changes straight-line code on one fixture; head copies
are never hoisted (flag-setting copies); the depth-consumer, loop-free,
dead-step and field-split studies were ARM only. The level-2 loop enters
by `b.n T`; the `-O4` guard is a conditional branch past the loop (Thumb
has no conditional return). The ROM's 27 Thumb functions are 18 BIOS SWI
stubs and 9 hand-written matrix fills, so none of this applies to game
code.

## Guide recipes under the game's setting

79 neutral fixtures, each with the naive spelling and the guide's, compiled
under `-O4`, `-O4` + `opt_rotateloops off`, level 3 and level 2:

- Rotation workarounds: every goto-form loop recipe tested (plain, with
  SR/prop/LI off, `continue` + label, `i = 0; goto cond;`, constant
  count 8) gives the same bytes as a plain for/while under `opt_rotateloops
  off`.
- Still needed under rotation off: the top-tested `w: if (c) { body; goto
  w; }` (a `while` gives `b cond` + bottom test), the do-while count loop,
  and the tail-branch spellings (`p = 0;` dead store, `else { r = r; }`).
- Second-pass workarounds: the pre-call `void **pp = base + i*K` recipe and
  the dead-use sink are the naive spelling at level 3; level 2 is not
  needed.
- Recipes that only level 2 reproduced name one `opt_*` byte: a volatile
  loop bound and an `s8` trailing parameter equal `opt_loop_invariants
  off`; a kept empty loop equals `opt_dead_code off` or
  `opt_removeemptyloops off` with rotation off.
- 36 recipes are level-independent (base/offset, stack, register, store,
  constant and addressing spellings); 26 were not reproduced by their
  fixtures.

## The unmatched game drafts

A scope check (read-only; xray, `xray.py sched` and `match.py lines` on the
current drafts, no variant compiled): of 93 unmatched functions, 13 differ
in size; all 80 others (46 schedule, 18 mixed, 15 registers, 1 slots) were
examined (before the second round) for counter merges, 100-pcode cuts,
stack-argument loads, the IRO skip and held field addresses, and none had a
difference those explain; the second round below found mechanisms with game
gains in ten of them (six mixed, four schedule), and later edits in
seventeen more (func_02065780, func_ov004_0213a670, func_02072ffc,
func_ov011_0213ec38 and func_02085c0c, mixed;
func_ov004_02136d70, func_02043c68, func_ov003_021372b8, func_020b2ff0,
func_0208d128, func_020866b4, func_ov004_02134948,
func_ov003_02137820, func_0205b37c and func_ov005_0213563c, schedule;
func_020525e8 and
func_ov008_021389e8, registers), plus two size-class drafts,
func_ov003_0213e018 (-4 bytes) and func_02094eb4 (+0x10). Merged
`@N` roots with the wrong register (4 functions, func_020fb4c4's counter
among them): the what-if left every mismatch (func_02085c0c got worse;
it later gained by removing the merge itself, "A named variable in the
wrong register").
Cuts at 100 pcodes (16 cuts in 8 functions): the ROM orders no pair across
the 12 cuts that stay separate; the 2 crossings are at cuts whose blocks
are later scheduled together. A ROM-only cut leaves no record in our
compile. Stack arguments: 13 one-sided `ldr rX,[sp,#N]` are prologue
reorders, late loads in another register, or local slots; none loads in the
prologue on one side and before a loop on the other. IRO skip: no draft or
header names an `aligned`, `packed` or `asm` object. Held field addresses:
func_02026fa0's already match ("Who holds the field address, and how it
splits"). A later triage (observer compiles of every unmodified draft,
late in the second round): 81 unmatched functions with drafts (size
above 4 bytes, not hand-written asm), 75 of them never reproduced by a
whole-function fixture; the two at score 2, func_020a0024 and
func_ov005_0213563c, were then given one each (the second matched;
second round and below).

What causes the first inversion (xray sched's first pair; the pair's
pick read in the block's first and after-allocation schedules, then
each draft read against its source and ROM; no variant compiled) of
the 46 schedule-class drafts:

| class | n | drafts |
|---|---|---|
| after allocation: a spill store or reload, sp-address resolution `0x4fcfa0` or conditional move-up `0x5024e0` made one of the pair | 14 | 02031dbc 020455fc 0204d770 02071d24 020733c8 020743ac 020a0024 020a6fd4 020c4364 020e72e0 ov000_01ffb8bc ov003_0213be28 ov003_0213e294 ov007_02139b10 |
| after allocation: the pair in two first-schedule blocks merged later | 4 | 02041af8 0204af24 0207413c 020b2ff0 |
| after allocation: the first schedule has the ROM's order, the reschedule inverts it | 4 | 02043c68 02045218 ov003_021372b8 ov004_02135b34 |
| tie-break: opcode rank at equal keys | 9 | 0201fa3c 020264fc 02041130 0205a7ac 0207c7a0 0208d128 020f28a0 ov003_02133ecc ov004_02134948 |
| tie-break: equal pressure between one call's argument moves | 3 | ov003_02137820 ov004_02136d70 ov005_0213563c |
| dependence shape: a key or a RAW producer decides | 5 | 0203f708 0205b37c 020866b4 0209c930 ov009_0213456c |
| memory or call edge | 3 | 020e91e8 020b3684 020aa33c |
| input order (source order reaches it) | 4 | 020aa964 ov000_01ffd29c 020ff458 020b3cf8 |

Rank ties do not move with input order: in 5 of the 9 the ROM's
instruction was already first in the input and lost on rank (an add or
copy against a load or constant), and swapping inputs flips only
through an earlier cycle against a third candidate. A pair can leave
the tie by landing in two first-schedule blocks: func_ov004_02134948
matched once backend LICM put its address in a preheader block of its
own after the load's ("Scheduler tie-breaks"). The argument-move
ties follow argument order, which no inline spelling changes (call
order in "Propagation off when only order or registers differ"; a
matched draft sets `r2`/`r3` for the same call in both orders); a
table argument as its own statement under propagation off does, on
fixtures ("Scheduler tie-breaks", `ldr r1` first). The dependence-shape
cases are all already in `attempts.tsv`.
Edits tried on the game (claude): func_020e91e8, the load statement `pc
= r5->h24;` after `pf8 = FX(r5->f8);` (a load written before a call stays
before it: the call is in the write list) grew the function by 4 bytes
and scored 427 (from 16); func_020aa964, `o += 0x1c;` moved into the `if`
arm or its call argument, removed the inversion but swapped two
registers (21, from 18). func_020b3684,
func_020aa33c and func_ov000_01ffd29c already have an order-fixing edit
in `attempts.tsv`, which costs registers (for func_ov000_01ffd29c, the
named temp that undoes the frontend cost swap renumbers: "Propagation
off when only order or registers differ"). The other 40 had no edit in
the first round.
`xray.list_schedule` does not model pressure-mode picks (12 of the 46
deciding blocks use them); the model in "Register-pressure mode" does.

**Second round.** Edits derived from the backend mechanisms above
(read on the current drafts and on fixtures; results are claude's):

| function | mechanism | edit | claude |
|---|---|---|---|
| ov003_0213ca88 | two-exit tail ("Loop tail branch: `opt_optimizenonregaccess`") | rotation off; `if (!(k < 8)) goto next; goto a4;` | 83 -> 82, kept |
| 0205691c | same | same | 34 -> 33, kept |
| 02051794 | constant region ("Constants: a copy or a new `mov`") | `i = 0; z = i;` after both diamonds | 9 -> 7, kept |
| 020de878 | unswitching ("Backend loop-invariant motion and unswitching") | one goto loop storing `flag != 0 ? z : one`, the draft's `opt_propagation off` deleted (with it 31; a `for` 37) | 27 -> 19, then `s8 z` 18, kept |
| 020de878 | constant region | `one = 1;` after the select | 27 -> 31 (ROM's instructions; registers cost while the shift is hoisted) |
| 020d52e0 | held stack address; one `mul` destination; `u16` callee | `o = out;` before each site's first call; `(s32)((u32)sc * (u32)a)`; `func_020d70e0` and `col` as `u16` | 130 -> 114, size matches, kept; then 51 (claude) |
| 020b3208 | L-addr at level 3 | `optimization_level 3` first; `q = (u8 *)self + 0x24; cnt = q + 0x12;` in the row body, `q` passed to the calls | 55 -> 52, kept |
| 020f28a0 | rank tie ("Scheduler tie-breaks") | `opt_loop_invariants off` | 18 -> 51 |
| 0210414c | post-allocation preheader copy | `i = 0;` after `if (k & 1) a = b;` | 22 (the zero's register is colouring's; inferred) |
| 020d4be0, 02072ffc, ov004_0213a670, 02065780, ov003_02134b0c | held stack address; `buf + 4 + i * 0x2c` grouping; literal -100 argument; `u8` -> `u32`; `u32 r` for `movhi` | as listed | no gain |
| 020486b0 | stack bound with an `s32` `for` counter | rotation off, `s32 i`, `for`, the dead-parameter copy dropped | 3 -> 19 |
| ov003_0213d528 | constant built from 1 | `none = cur = -1;` before `prev = 1;` | 19 -> 54 (other order 20) |
| 020f2d3c | outer-loop LICM size gate ("Backend loop-invariant motion and unswitching") | bottom-tested outer loop plus `v = func_020f21b8(i)->b2 & 0xff;` (a redundant byte extension: one counted pcode, removed by a later peephole) | 48 with the loop alone; 0 with the extension: MATCHED |
| 020508f0 | `s16` re-extension at `s16` parameters; pack order ("Shifter operands and u16-pair packs"); inline helper; early subtract (all on fixtures) | `s16 t1, u;` and uncast `s32 c, ya, yb` (no `(s16)` casts); G3_Vtx packer hi first; `G3_TexPlttBase(func_020a37dc(t, 0), t->b6);`; `ys2 = ys - 0x800; ye2 = ye - 0x800;` before the packs, passed for ys/ye | types: size gap +0x3c -> +0x4 (250); + hi first +0xc (244); + inline: lo first -0x4 (239), hi first +0x4 (204); + ys2/ye2: exact size, hi first 216 (lo first 239), from 224, kept; the draft later 180 (claude), 149 with the later 020508f0 row (which moves `ys2`/`ye2` after the call) |
| 020c59e4 | missing narrow type; CSE scope (fixtures) | `u8 yy` for `u32 yy`; `opt_common_subs off` | `u8`: size gap +0x14 -> +0x10 but 108 -> 118; with CSE off 118; CSE off alone 108; draft kept |
| ov003_021352f4 | loop CSE scope (fixtures) | `opt_common_subs off`; `t = i << 12;` named once for both divisions | named shift alone 104 (unchanged); with CSE off 179 |
| ov005_0213563c | `ldr r1` first, pressure pick ("Scheduler tie-breaks") | propagation off; `p = data_ov005_02138d94; func_020a41dc(0, p, 3, 0);` | 2 -> 14, line 113 still `mov r0,#0` before the `ldr`; without propagation off 2; draft kept |
| ov003_02137820 | `ldr r1` first, cut before the call | the same spelling at line 195, useful only if the 100-pcode cut falls between the two statements; alone it leaves the cut before the next call (`p =` entered at 94), so +5 or +6 trace-free pcodes earlier in the block are needed (counts on the unmodified draft; a fixture with those counts gives the ROM's order) | not compiled alone (a whole-function fixture later gave identical bytes); the match is the later ov003_02137820 row |
| 020aa964 | 100-pcode cut ("Moving a cut with trace-free pcodes"); then the element pointer numbered below the product ("Vreg numbering and xray's what-ifs"; a fixture of the draft's region, register-exact on both sides; xray predicted 0) | padding copies (+6), then a natural spelling (+5), both given in that section; then `e = &data_02130c80[i];` before `o = i * 0x28;`, `o += 0x1c` in the arm | 18 -> 2 both; the natural spelling kept; left: `o += 0x1c` at 0x8d8, the ROM's at 0x8ec; into the arm alone 5, as fixtures predicted (`e` computed in the arm 3); `e` first with the add in the arm 0: MATCHED |
| 020866b4 | channel types order the extracts (fixtures) | `u8 g2` -> `s32 g2` | 141 -> 177 |
| 020e91e8 | a load before a soft-float call stays before it (fixture of the exact shape) | `pf8 = FX(r5->f8);` before `pc = r5->h24;` | 427, from 16 (the try above, made before the fixture) |
| 02041af8 | outer-loop LICM gate, hoisted constant (fixtures at lower pressure) | `u32 three; three = 3;` after `ten = 10;`, passed in the second call only | 4 -> 52 (in the third call too: 53) |
| 020d4be0 | statement order around a select (fixtures) | line 146 `y0 = ...` moved after `xs[3] = xs[2];` | 82 -> 73, kept |
| 02065780 | callee-saved constant holder across calls ("Constants: a copy or a new `mov`"; fixtures) | `s34 = 0; r8 = 1;` above `if (y < r6) r6 = y;`, `r8` as `u32` | 107 (`u8 r8`: 108); 99 kept |
| 020a88d8 | one variable in two roles under lifetimes off (inferred); index order (fixtures) | `n1` split at lines 269/279 (`res`, a new `s32`, or `j < x->b1`); then `e->f4 = data_0211d2bc[i3 + kk];` | 105 / 60 / 60; with the second 108 / 63 / 63; 59 kept |
| ov003_0213be28 | element pointer numbering ("Vreg numbering and xray's what-ifs"; fixtures, xray predicted 51 or less); then a global's address numbered below the `--` loop's counter ("Colouring order and the 8-clique rule"; a whole-function context fixture, register-exact against ours before and the ROM's `--` loop after; xray predicted 36) | `It *it` dropped, items indexed directly in the compare; then `St **gp;` declared after `idx`, `gp = &data_ov003_0213f0a0;` before the `--` loop, reads through `(*gp)`, no bottom re-assignment | 64 -> 46, kept; then 36, kept; the same form in the `++` loop on top 36 (no change, as predicted); left: the prologue schedule, the `++` loop, three tail groups |
| 0203f708 | block-local index numbered after volatile stores (fixtures, xray predicted 62) | `i = (ang >> 4) * 2;` after the three stores | 71 -> 62, kept |
| 0203f708 | pressure-mode input order (scheduling model only) | `xb` and `yb` statements swapped, on top | 112 |
| ov004_02135ca4 | rematerialisation ("Spill choice and rematerialisation"; fixtures, the draft's spill costs) | `opt_propagation off`, `z = 0;` by `k = 0;`, 4th argument `(s16)(z + 0x3e8)` | 129; without the pragma 121 (unchanged, as predicted) |
| 02072ffc | rematerialisation, second loop (ROM asm read) | `e` dropped, `buf[i].f28.b10`, `.f0`, `.f8`, `.f28.b12` | 107 -> 161 |
| 020e72e0 | narrow spill alias set; 100-pcode cut ("Moving a cut with trace-free pcodes"; cut count-exact with the draft's split record) | two `u16` locals and an `s32` temp for a field read passed twice, given in that section | 2 -> 0: MATCHED |
| 02065780 | 8-clique rule ("Colouring order and the 8-clique rule"; xray what-if with the new declaration order, predicted 76, then 74) | else-block locals declared `s5`, `s6` first (out of an inner block), the ROM's fp value above the other tied one; then `tz`/`tx` swapped at function level | 99 -> 78, then 75, kept |
| ov004_02136d70 | 100-pcode cut ("Moving a cut with trace-free pcodes"; the draft's counts, a fixture count-exact with them, an earlier +8 game test) | `extern s32 func_0201f188(s32 a);` (+1 per call, seven calls) | 4 -> 0: MATCHED |
| 02043c68 | macro against inline numbering ("Vreg numbering and xray's what-ifs"; xray on the draft's graph and a fixture of the block, both predicted 9); then the cut with it (the fixture predicted about 2 and the leftover); then a statement split that puts the cut inside line 57 ("Moving a cut with trace-free pcodes"; a fixture count-exact with the draft, predicted 0) | line 55 through the macro, as line 53; then `sn` a static inline and line 57 through the macro; then line 57 as `zb =` the inline's term, `za =` the macro's term, `out->z = za + zb;` with `s32 za, zb;` | 17 -> 9, then 2 (the inline alone 33, line 57 alone 69), then 0: MATCHED |
| 020b3208 | declaration order (what-if survey, "Vreg numbering and xray's what-ifs"; xray predicted 45; fixture: same instructions and order) | the declarations of `col` and `cnt` swapped | 52 -> 45, kept |
| 020d52e0 | load numbered after a product (same survey; predicted 46) | line 138 split: `ya = (s32)((u32)wd * s->h4a[i]) >> 12; ya = s->h12 + ya;` | 51 -> 46, kept |
| ov003_021372b8 | block-local load under propagation off (same survey; predicted 40) | `oy = g->ff0;` dropped, the field read inline in `y`'s subtraction | 49 -> 40, kept |
| 020b2ff0 | numbering, a block in pressure mode (same survey, not fixture-checked; predicted 3) | `{ B *bp = &e[cnt].b; func_02009544(u2, bp); bp->f3c = ...; bp->f3d = ...; bp->f38 = ...; }` | 21 -> 0: MATCHED (a block-local pointer to the whole element 21) |
| 0208d128 | numbering, a block in pressure mode (same survey; predicted 8) | the `s->f6` load first through a second inline helper with that argument order, for the line-94 call only | 19 -> 14, kept (any other call converted: worse) |
| 02031dbc | 100-pcode cut at slack 1 ("Moving a cut with trace-free pcodes"; the unstaging counted on the draft, the fold a low-confidence lead; no fixture, no predicted score) | a staging copy of `tt` removed and the index folded, `idx = (u16)((u16)ang * (u32)-1) >> 4;` | 7 -> 20 (the fold alone 14, the unstaging alone 13); draft kept |
| 020525e8 | counter and address with equal neighbours ("Colouring order and the 8-clique rule"; a whole-function fixture register-exact against ours before and the ROM after; xray predicted 2) | `s32 i; vu32 *q;` in each arm's block, stores through `q`, `q = (vu32 *)0x4000444;` at each loop bottom | 18 -> 0: MATCHED |
| ov003_0213e018 | a zero holder set before a call ("Constants: a copy or a new `mov`"; a context fixture register-exact against our region, predicted 0) | `mode = 0;` moved above the call, `i = e->start;` below the three flag tests | 8 -> 0: MATCHED |
| 0205691c | operand grouping of an indexed load (a fixture changing exactly two instructions, not register-exact on the draft; predicted 31-32) | line 175's source offset grouped before adding the base, `r7 + (r6 * w4 + ((r5 << 2) + ((r4 * w4) << 3)))` | 33 -> 32, kept |
| 02065780 | copy coalescing into r2 ("Copy coalescing before colouring"; a colour-only what-if on the draft's graph, predicted 73, then about 51) | `r8 = 1;` above the call; then `opt_lifetimes off`, the `fl & 4` block's index held in `r6`, `fl`'s webs split into new variables | 77; with both 93; 75 kept |
| ov004_0213a670 | an assignment's target reserved before its operands (second what-if survey, "Vreg numbering and xray's what-ifs"; a fixture register-exact with the draft's tail, same instructions after; xray predicted 17) | `s32 n = s->f10;` before the multiply, `c = (u8 *)(n * 0x118);` | 20 -> 17, kept; left: the load-order schedule rows (lines 28-30) |
| 020866b4 | a local's declaration place sets its number ("Vreg numbering and xray's what-ifs"; a whole-function fixture with every vreg equal to the draft's, which also reproduced the `s32 g2` loss above; predicted about 138) | `u8 g2;` deleted, `s32 g2;` declared after `s32 r2;` | 141 -> 134, kept |
| ov008_021389e8 | an argument-less call's live count ("Register-pressure mode"; a whole-function fixture, register-exact against ours before and the ROM after; predicted 0) | `extern void func_021013f4(void);` as the callee is defined, called with no argument | 5 -> 0: MATCHED |
| ov004_02134948 | loop-entry rank tie split across preheader blocks ("Scheduler tie-breaks"; fixtures of the case's loop entry: our order with the current spelling, the ROM's instructions in its order with the edit; a colouring simulation on the draft's graph left every colour unchanged; predicted 0) | case 16's `r2 = (s32)(Q + 0xd91);` moved from the preheader to just after `find_cond:` (the earlier move to the body top had swapped two registers) | 2 -> 0: MATCHED |
| 020d52e0 | statement move numbering a temp ("Vreg numbering and xray's what-ifs", statement moves; the draft's rebuilt graph with the first schedule unchanged, predicted 30; a region fixture with the same instructions in the same order and the ROM's swap) | line 168 `W(0x4000480, col);` moved up directly after line 166, before `w3 = yal \| xrl;` | 46 -> 30, kept |
| ov003_02137820 | `ldr r1` first, the cut placed between call 6's table and its call ("Scheduler tie-breaks"; a whole-function fixture equal to the draft's 780 instructions and statement counts before, the ROM's after; predicted 0) | `#pragma opt_propagation off`, `u8 *p;`, the eight calls at lines 190-197 as `p = tbl; func_020a41dc(0, p, K, 0);` | 5 -> 0: MATCHED |
| 020866b4 | input order at a tied pressure pick ("Register-pressure mode"; the whole-function fixture above, with the first body's live-in checked equal to the ROM's; predicted about 125, 122-128) | in the `APPLY` macro, `s32 db;`, the b product as `db = (data_0212eb3c.cnt * (t)->b[jj]) >> 12;` and `b8 = db + b8;` (one spelling for all three bodies) | 134 -> 123, kept |
| 020508f0 | an inline that gives the ROM's translate; a value computed before a call and spilled; block-scoped differences numbered after the first quad's temps; a wider type ("The unmatched game drafts"; a whole-function fixture with every vreg equal to the draft's; predicted 172, then about 169, then about 149) | E3: the six-line translate as the draft's unused `G3_Translate(a->h4, a->h6 + 9, a->w0);`, `vx, vy, vw` dropped; E1: `xe = (x0 + w) << 12;` after `ye = (y0 + h) << 12;`, passed to the four `G3_TexCoord` calls; E2: the early `ys2`/`ye2` dropped, assigned as `u32` locals in a block around the second quad after the first quad's `G3_End();`; E4: `u` as `s32` | E3 172; with E1 + E2 161; with E4 149, kept (E3 and E4 without E1/E2: 189) |
| 02094eb4 | an `(s8)` extension kept in both arms: backend LICM's own preheader, out of head-copy hoisting's reach; one `cur` vreg under lifetimes off ("Head copies of an if/else"; a whole-function fixture equal to the draft's 112 words with registers, the ROM's 108 after; predicted MATCH) | `#pragma opt_loop_invariants off` and `opt_lifetimes off` added (propagation and SR off kept); `r2 = 0; r1 = 0;` for `r2 = n; r1 = n;`; the `cur = c;` / `cur = b;` before each if moved to the head of each arm in place of `s32 bx = (s8)b;` / `s32 cx = (s8)c;`; in the loops `r1 = b;` / `r2 = c;` for `r1 = bx;` / `r2 = cx;` | 9 -> 0 (size +0x10 closed): MATCHED |
| ov003_021372b8 | statement move numbering a temp (xray's `--move` what-if, `same` gate; predicted 37) | line 100 (`x = ...`, a load, a `mul` and a `/4096` expansion) moved after line 97 | 39 -> 39, no change; draft kept. The prediction had the expansion's later-pass temps numbered forward; numbered per block backward, as the compiler does, the corrected what-if predicts 39 ("Vreg numbering and xray's what-ifs") |
| 0205b37c | a record copy's load order split from its reloads by backend LICM ("Scheduler tie-breaks"; a whole-function fixture, 181 of 181 instructions equal to the draft's with registers kept before, the ROM's after; predicted 0) | `#pragma opt_loop_invariants off`; the start values `(s16)v1.x` / `(s16)v1.z` and their differences written inline in the first ramp loop, the unused locals dropped | 4 -> 0: MATCHED (the pragma alone or the in-loop reads alone fail on the fixture) |
| 02072ffc | instruction shape of the second loop; declaration order (a whole-function fixture, 243 of 243 instructions register-exact with the draft; predicted 104, then 101) | in one compile, the loop's two `f0` reads through the raw address `*(u32 *)((u8 *)buf + i * 0x2c)`, `e` kept for the bitfields and `f8`, and `s32 found;` declared after `s32 acc;` (either part alone 149 or 107 on the fixture); then on top a declaration order found by search (no mechanism) | 107 -> 104, then 101, kept |
| ov011_0213ec38 | under lifetimes off, post-increment temps coalesced into the counter ("A named variable in the wrong register"; a whole-function fixture, 287 of 287 instructions equal to the draft's before, the ROM's after; predicted 0) | `opt_lifetimes off`; each `a[k++] = s[i++];` as `a[k] = s[i]; i++; k++;`; `i = 0;` at the head of each arm; `i` reused as the final loop's counter | 37 -> 0 (0x480 bytes): MATCHED |
| ov005_0213563c | `ldr r1` first at a pressure pick; a held constant's deleted copy gets the call block rescheduled after allocation ("Scheduler tie-breaks"; a whole-function fixture, 222 of 222 instructions register-exact with the draft and every first-schedule decision equal before, the ROM's words after; predicted 0) | `#pragma opt_propagation off`; `s32 one;` and the six `one = 1;` dropped, `c->cb(1);`; `u8 *p;`, line 110 as `p = data_ov005_02138d94; func_020a41dc(0, p, 3, 0);` | 2 -> 0: MATCHED (the earlier try without the literal 14, above) |
| 02085c0c | a local coalesced into a CSE conversion temp (same section; a whole-function fixture, 94 of 94 instructions register-exact with the draft; predicted 12) | `r11 = (u8)(v >> 3) * tw;` for `r6 * tw`; `u8 r6;` declared after `u8 r5;`; `u8 *r7;` before `u8 *r8;` | 17 -> 12, kept; left: a block the ROM computes in statement order, and one post-allocation tie |

The held stack address (fixtures): `o = out;` written after the calls
gives a fresh `add rX,sp,#K` at each use; before the site's first call,
one `add` before the `bl` and `mov` copies for the argument and the
compare (the ROM's form; alone it cost func_020d4be0 82 -> 112). The
`mul` cast gives both arms one result
register; a `u32` call result stored to `u16` fields keeps one shared
`lsl; lsr #16`, a `u16` callee into a `u16` local none. An indexed read
`*(u32 *)(base + (q * w + (rest)))`, the offset grouped before the base
is added, gives `mla rA,q,w,off; ldr [base,rA]`; the ungrouped form
gives `mla rA,q,w,base; ldr [off,rA]` (a fixture: exactly these two
instructions change in a 256-instruction function).

The size-class leads (fixtures written to each mechanism; drafts read
with `match.py align` and `lines`). `int` locals holding `(s16)` casts
and passed to an `s16` parameter are re-extended (`lsl; asr #16`) at
every call; `s16` locals once per value (70 against 60 instructions);
a sum kept uncast `s32` gives the ROM's `add; add; sub` (`yb = ya -
h` from the untruncated `ya`), so `ya`/`yb` stay `s32` and `t1` is
`s16` because `u` uses it truncated. Hi first, the non-constant packs
are A and the `-2` packs B through one `sub rK,rZero,#0x20000`. A
call result and a byte field passed through an inline helper load the
`ldrb` before the `bl` and compare after it, as the ROM does. A
difference named and assigned before the first use (`ys2 = ys -
0x800;`) is subtracted before its spill store and reloaded with no
`sub`; written at the use, the raw value is spilled and subtracted
late. Where it is assigned matters too: func_020508f0's ROM subtracts
after the call, and the early assignment kept at 216 was later moved
there, in a block, once `xe` was held across the call (the later
020508f0 row). `u32 yy = y & 0xff` spills `y` and hoists a second
`and`; `u8 yy` (with or without `& 0xff`) keeps `y` in a register with
one `and`.
With CSE off a frame-struct field read in the loop test is reloaded
at each use (on, it is held from the test); in a loop whose exit
reuses the test's load, CSE off reloads in the body and keeps the
exit's reuse, while a `volatile` read loses the reuse. With CSE off a
value used on both sides of a clamp is computed twice; named once
(`t = i << 12;`) it gives CSE on's bytes.

What converted (counted from the table's rows from func_020aa964 on). Edits
whose score was predicted on the draft itself converted in 36 of 39, all 36
kept (func_020508f0's first two as steps of its kept 149, func_02072ffc's
first as a step of its kept 101): the cut
count read from func_020aa964's own compile (+5 needed, +4 not: 2 and
23 on the game), the same count on func_020e72e0 (+3 from the
types, -3 from the temp, the cut back at 102: matched) and on
func_ov004_02136d70 (+7: matched); two xray what-ifs whose fixtures showed
the same instructions in the same order (func_ov003_0213be28 46 against 51
or less, func_0203f708 62 against 62); func_02065780's declaration-order
what-if (78 against 76, then 75 against 74); func_020aa964's last edit (a
fixture register-exact on the draft's region before and after, and a
what-if on the draft's graph: matched); func_02043c68's three (9 against 9
from xray and a fixture of the block, then 2 against about 2 from that
fixture, then 0 against 0 from a fixture count-exact with the draft:
matched); three from the what-if survey, each exactly at xray's score
(func_020b3208 45, func_020d52e0 46, func_ov003_021372b8 40); two of its
pressure-mode what-ifs, which no small fixture can check, off the predicted
score but kept (func_020b2ff0 0 against 3: matched; func_0208d128 14
against 8); func_020525e8 (a whole-function fixture, register-exact against
ours before the edit and the ROM after, every block's input order
unchanged: matched, 0 against xray's 2); and func_ov003_0213e018 (a context
fixture register-exact on the draft's region, differing after the edit in
exactly the ROM's lines: matched, 0 against 0); two exactly at the
predicted score from later surveys, each with a fixture showing the same
instructions in the same order: func_ov004_0213a670 (17 against 17, a
fixture register-exact with the draft's tail) and func_ov003_0213be28's
pointer local (36 against 36, a whole-function context fixture);
func_020866b4's declaration move (134 against about 138, a whole-function
fixture with every vreg equal to the draft's, which had also reproduced an
earlier loss); func_ov008_021389e8's prototype fix (a whole-function
fixture equal to the draft's 151 instructions before and the ROM's after,
its pressure picks counted on the draft's dump: matched, 0 against 0);
func_ov004_02134948's address moved to the loop test (fixtures of the
case's loop entry giving our order with the current spelling and the
ROM's instructions in the ROM's order with the edit, and a colouring
simulation on the draft's graph leaving every colour unchanged: matched,
0 against 0); func_ov003_02137820's tables through a pointer local under
propagation off (a whole-function fixture equal to the draft's
instructions and statement counts before, the ROM's after: matched, 0
against 0); func_020d52e0's line-168 store moved up (the statement
move model on the draft's rebuilt graph, the first schedule unchanged:
30 against 30); func_020866b4's product written as the left operand
(the same whole-function fixture as its declaration move, the first
body's live-in checked against the ROM's: 123 against about 125); and
func_020508f0's three steps (a whole-function fixture with every vreg
equal to the draft's: 172 against 172, 161 against about 169, 149
against about 149); func_02094eb4's four steps (a whole-function
fixture equal to the draft's words with registers before, the ROM's
after: matched, 0 against 0); and six from later whole-function
fixtures, each register-exact with the draft before the edit:
func_0205b37c's loop invariants off with the reads in the loop (the
ROM's code after: matched, 0 against 0), func_ov011_0213ec38's four
steps (the ROM's code after: matched, 0 against 0),
func_ov005_0213563c's three (the ROM's words after: matched, 0 against
0), func_02072ffc's two
(104 against 104, then 101 against 101) and func_02085c0c's three
together (12 against 12). The type change was predicted only on
top of the other edits; on the translate edit alone it scored 189
(against 172).
The three that failed: two colour-only what-ifs on
func_02065780's draft graph for edits that change code, a statement moved
across a call without a fixture check (77 against 73, above the 75 kept; a
statement move's prediction is a lower bound) and, on top, `opt_lifetimes
off` with new variables (93 against about 51), which the what-if does not
model; and xray's first `--move` prediction on func_ov003_021372b8 (37
against 39, unchanged), a renumbering error in the what-if (later-pass
temps placed forward), not the gate; corrected, it predicts 39 ("Vreg
numbering and xray's what-ifs"). What-ifs that only renumber
(declarations, or a statement move a fixture showed keeps the
instructions and their order) held, apart from the numbering error
just named; ones whose edit adds a pragma or new variables did not.
Edits backed only by small
fixtures, a scheduling model or the ROM's asm gained in 2 of 10
(func_020d4be0 82 -> 73; func_0205691c 33 -> 32, inside the 31-32 its
fixture predicted); the other eight lost score. A paired cut lead with a
count on the draft but neither a fixture nor a predicted score lost
(func_02031dbc 7 -> 20). Fixtures also predicted one loss correctly
(func_020aa964's in-arm `o += 0x1c`, 5). Observed: func_02041af8's fixture
hoisted a constant into a register that the draft keeps literal, and which
constant is re-emitted turns on a ninth value held across calls or a
fifteenth without ("Spill choice and rematerialisation"). Inferred: small
fixtures carry fewer live values than the drafts, so their colouring and
spill picks differ. Earlier xray what-ifs that moved statements without
such a fixture check also failed (registers class, below). The fixtures
that converted reproduced the draft's own region (its counts, or its code
register-exact before the edit, or the whole function); the ones that lost
did not (func_0205691c's, not register-exact, gained one point). Matcher
rule: before compiling a fixture-derived edit, check that the fixture gives
the draft's current code or counts, then check the edit on the draft's own
dump or with an xray what-if; do not trust a colour-only what-if for an
edit that adds code, a pragma or variables.

No edit found: func_02026fa0's store block needs another first-schedule
order (on its dump, no statement order, block scope, store order, volatile
global or extra live value gives the ROM's colours in simulation; claude:
without `optimization_level 3` 81, `a` declared last 49, `volatile` dropped
from `a` 75; a numbering what-if, line 101's sum above line 103's,
falls in that block, which is scheduled in pressure mode with six
pressure picks, all stores tied at cost 12 and broken by program order:
lowering line 101 after line 103 would lose the store order claude
already fixed, and the rows with `q` in r0 would stay, inferred, not
compiled); func_020486b0's argument split is the CSE temp order, so its
propagation off stays ("Vreg numbering and xray's what-ifs"); func_02035660
keeps its dead store ("Where a cut must fall for a store order");
func_02094eb4's two `(s8)b` instructions, hoisted above the branch by
head-copy hoisting, looked like a dead end (`cur = c;` first in both
arms did not keep them there: fixtures, and claude 9 -> 75, size +0x10
-> +0x20), but that held only for the combinations tried; with loop
invariants and lifetimes off it matched (second round, "Head copies of
an if/else"); func_020a42d0's packs
are form A with the hi zero-extended in a register, every tried spelling B;
func_ov007_0213df34's size gap (+4) is a `u8` increment and a -1 built
from an in-region zero ("Constants: a copy or a new `mov`"), and both
fixes, compiled in an earlier batch, closed the size but not the score
(92): the rest is register allocation; func_ov011_021376b0 differs in a
spill pick (func_ov003_0213e018's copy register, listed here before,
matched in the second round). func_0201fa3c differs in two swapped
registers (a base load and the sum built from it); with the ROM's
colours the after-allocation keys give the ROM's order too (inferred;
xray's what-if text moved an instruction past the block's branch, a
model artifact). A whole-function fixture register-exact with the draft
(125 of 125 instructions; only the two pool words differ) keeps the
pair under every spelling tried: over 120 (address forms, base and
pointer locals, `p`/`q` forms and orders, loop forms, placements of the
constant 1) and all 840 orders of the preheader's statements. On the
draft's graph (simulation, inferred input) the base is coloured first
only if numbered above the sum, which reads it; a degree change needs
five more neighbours of the base alone at its first-sweep visit, and
none exist in its range; and a named local absorbs it only if its range
crosses blocks, since one with a block-local range is propagated away.
One edge gives the ROM's colours exactly and moves no other colour:
between the sum and the loop's hoisted constant 1 (`r0` on both sides).
It needs the sum live into the constants' preheader block, that is `q =
sum + 1` hoisted there by backend LICM as an invariant inside the loop,
while the base dies before it. No spelling found makes that add a loop
invariant without new code; the count load written in the loop-test
block, the lever that matched func_ov004_02134948, keeps the base live
into that block instead, the wrong value, and scores worse on the
fixture. func_020743ac's entry load needs a memory
edge to a home store, which only narrow types give, and they change the
loads (`attempts.tsv`). A whole-function fixture (154 of 154
instructions register-exact with the draft, the same three rows off)
narrows it: in the entry block's after-allocation schedule the load of
the stack argument `m` has height 19 and the ROM picks it against a
`mov` of height 20 that comes earlier in the input, so it needs 21. An
edge to `src`'s home store would order that store first, against the
ROM, since it precedes the load in the input; an edge from the load to
`n`'s home store at the load's latency 2 gives 21 (the latency inferred
from the read-to-write rule of `mwccarm-scheduler-memory.md`; no fixture
produced the edge). It needs the two slots to share an alias, which
`u32` parameters never do. About 20 declarations tried on the fixture
(`(void)&m`, `register`, `const`, signedness, narrow and pointer types,
`volatile`, a ninth parameter) keep the rows or move the spill choice:
every added conversion changes which value spills.
func_0205691c's other lead, a plain `buf` instead of its volatile reads
(the ROM's slots put `buf` below a spilled local, as a spilled vreg
numbered by its declaration would be), is a knife edge on the draft's
graph: with the cost a fixture measured, `buf` takes fp and two other
values spill, where the ROM keeps one of them in fp (simulation,
inferred input). A whole-function fixture (422 of 422 instructions
register-exact with the draft, the draft's 32 rows off the ROM)
confirms the loss: with the five volatile reads made plain it is 61.
`buf` (spill cost 1045) takes fp and the destination base, a
rematerialisable stack address (cost 1016), is spilled. At the
competing spill pick `buf` has 44 neighbours left and the base 43;
`buf` would need a cost of 1039 or less, or one more remaining
neighbour (the only value adjacent to `buf` and not to the base is a
lifetimes-off local). A search over declaration orders, the glyph
call's argument spelling and that local's type found nothing below 61
with plain `buf` (and nothing below 32 with the volatile reads).
func_02072ffc went 107 -> 101 as its whole-function fixture predicted
(second round). Its spill slots show what is left: they go to spilled
vregs in ascending number ("Vreg numbering and xray's what-ifs"), and
the ROM's first slot
is the pointer parameter's, so the ROM spills the parameter itself,
not a `volatile` local copy; the draft's `volatile` local takes a slot
after the spill slots and shifts every slot, so in that form the slot
rows cannot match. At the call where 15 values are live and 8
callee-saved registers exist, the ROM keeps eight values there, three
of them byte locals, and spills the parameter, five other locals and a
fourth byte local; ours keeps another local and spills two of the
byte locals. With the parameter used directly the first colouring pass
picks the parameter last and colours it optimistically; the
simulation gives the ROM's spill set exactly when those three byte
locals cost 5 or more (now 3 each), which needs a second read run
separated by a kill, or another definition in the same web. Reordering
the field stores around them leaves their cost at 3, and a search over
natural edits in that form reached 121 at best.
func_02041130's four rows are an after-allocation pick: a field load
of height 5 loses to an `asr` of height 6 at one cycle, so it needs
another dependence graph, not another order; on a whole-function
fixture (265 instructions register-exact with the draft) all 30 orders
of the five statements around it, the zeros written together, the
field read into a local in three places, an array for the pair, other
types, block scopes and two negation spellings left it there or made
it worse (7 to 14). The byte-identical twins func_ov003_02134b0c and
func_ov004_02135a80 (32) are not colouring only, as `attempts.tsv`
says: on a fixture register-exact with the draft, the best colour
order over every renumbering of its interference graph still leaves 9
wrong vregs, and one vreg gets conflicting ROM registers, so the ROM's
graph differs (liveness or the first schedule). 2,880 variants
(pragmas, locals, types, declaration places, clamp forms) all stayed
at 32 or above; the loaded halfwords stay anonymous temps in every
spelling, where the ROM loads them into two locals' own registers, and
the ROM's third-channel shifts land outside those registers, so each
of the two is not one web there (inferred: lifetimes on, or the shifts
not assigned back). Tie-breaks: func_0208d128 and
func_ov004_02134948 flip with the address written in the loop body
(tried earlier: the order comes right, registers cost; func_0208d128
later gained through numbering, and func_ov004_02134948 matched with
the address written in the loop-test block, second round); for
func_ov005_0213563c and func_ov003_02137820 see the second round.
Colouring blocks the rest of three drafts: func_02065780's last two
words are argument copies from a value the ROM keeps callee-saved and
ours coalesces into
`r2` before colouring (the lifetimes-off edits it implies lost: "Copy
coalescing before colouring"); func_020d4be0's callee-saved order
interleaves two code generator temps with named locals, which no
declaration order gives (temps number above every local; all 5,040
orders tried in xray, "Colouring order and the 8-clique rule");
func_020a88d8's
`lsl` before its address `mul` has no spelling (five tried). Its `add`
operand order: the sum written inline in the test and in the else
store gives the ROM's order on a fixture (an Rn/Rm effect xray does not
model) but moves `fa` out of r0, where ours already has the ROM's
register, and its numbering on the draft's graph leaves 24 wrong vregs
against 23 (predicted 59): not tried. An embedded assignment `((v = a +
v) - b)` is split into its own statement first (fixtures: identical
bytes).
func_020866b4's three inner loop bodies (the `APPLY` macro's
expansions): its whole-function fixture ("Vreg numbering and xray's
what-ifs") reproduces them, and no spelling gives any of them
exactly: about 3,200 spellings (statement, clamp, operand and store
orders, `+=`, product temps, channel types, an
inline function, function-level locals) and 600 declaration orders
never went below the fixture's base, since the bodies' values are temps.
With the ROM's colours forced, the first body's after-allocation order
still differs (our order gives an anti-dependence critical path of 32,
the ROM's 19), and no
single pcode move gives the ROM's order: the ROM's first schedule of
that block differs, and with it the interference graph. The block is in
register-pressure mode at 8 of 29 picks. Diagnostic fixtures (not
natural code) that change what is live into the first loop move its
body a lot without touching it, but the live-in is not what differs:
the ROM's loop holds the same eight values, and over every
interleaving of the body's statement chains the ROM's order needs
exactly that live-in; it differs in the input order at a pressure pick
tied between a truncation and two multiplies ("Register-pressure
mode"). The b channel's product held in a local written as the left
operand gave 134 -> 123 (kept). Left: the first loop's constants and
base, which the ROM colours before that loop's body values and ours
after three of them. It looked like colouring order across the loops
(the ROM's low constants in the first loop and high ones in the
second, ours the reverse), but the loops' constants never interfere,
so that order cannot matter; the condition and the 44 constructs tried
are in "Colouring order and the 8-clique rule" (hoisted constants and
the loop's own values). Three different spellings of the macro, one
per use, lower each
region on the fixture (found by search, not a mechanism; not compiled
on the game).
func_020508f0 (180 before the edits below) was rebuilt as a
whole-function fixture written from scratch: 260 of 260 instructions
equal to the draft's with registers kept, every vreg's number, colour,
cost, degree and push position equal, every first-schedule block and
the 100-pcode cut equal. xray printed no register-only lever (every
what-if worse); the differences were structural. Read from the ROM and
checked on the fixture: `(x0 + w) << 12` is computed once before the
`func_020a37dc` call, spilled to `[sp]` and reloaded (`ldr ip,[sp]; lsl
ip,ip,#8`), where the draft adds after the call with the shift folded
into an `lsl #20`, and declares `xe` unused; the two differences
`ys2`/`ye2` are subtracted after the call (`sub r6,r6,#2048; str
r6,[sp,#8]`), and since slots go to stack-spilled vregs in ascending
number (`0x592a10`) with a pack temp of the first quad between `xe`
and them, they number after that quad's temps, which function-level
locals never do; assigned in a block around the second quad they are
temps numbered there, and the fixture's spills take the ROM's slots.
The draft's own unused `G3_Translate` inline gives the ROM's code for
its six-line translate, registers included apart from the parameter's.
Four edits, in the second-round table, converted as predicted or
better (180 -> 149); the early `ys2`/`ye2` kept before (224 -> 216)
had only made up for the missing `xe`, and with `xe` held across the
call they move after it. The rest is one colouring: on the fixture
with `xe` and the moved differences every helpful what-if of over 600
(renumberings, edge removals, late pushes) lands on the same colouring
(rows off the ROM 166 -> about 70), in which the cross-call values take
the ROM's registers and the two `-2` vertex constants share one, so
post-allocation constant CSE deletes the second `sub` and the size is
exact. Each is a one-degree or one-position change (the first quad's
first vertex pack numbered after `(u16)t1`, or one overlap less for
`(u16)t1`, `ya` or the rematerialised I/O base), and no spelling found
makes one: about 12,000 search variants (declaration order and scope,
statement order, the placement of the differences) and some 60 hand
spellings (packers, parameter and local types, `ya`/`yb` forms).
At 46, func_ov003_0213be28's two else-if counters shared a register only
under `opt_lifetimes off`, and its element copies needed a numbering no
spelling of nine gives; func_02071d24's spill-slot order most likely needs
three base locals that keep their own vregs (inferred), which no spelling
found does.
func_ov004_02134948's case-16 preheader `add r2,r0,#0xd00` won a
first-schedule tie with the `ldr r1` on rank (2 against 3), and no key
change in that block gives the ROM's cycle. The edit that matched it
moves the pair apart instead: the address assignment written just after
the loop-test label is hoisted by backend LICM into a preheader block of
its own after the load's, and program order then puts the load first
("Scheduler tie-breaks"; second round).
func_020a0024's entry block is rescheduled after allocation, where `mov
sl,r0` beats the spill store `str r1,[sp]` on uncovers; the store would
need height 14, and every edge it could gain gives at most 13 (inferred
from the keys). A whole-function fixture (324 of 324 instructions
register-exact with the draft, first-schedule and after-allocation
decisions equal in all 133 blocks) confirms it from the block's
dependence graph: `mov sl,r0` has height 13 (an anti-dependence into
`mov r0,#0` and the field loads), the spill stores 12 with the `bl` as
their only successor at latency 0. The store first needs height 14 (a
latency-1 edge to `mov r0,#0`) or a full tie (a latency-1 edge to the
`bl` and a place before `mov sl` in the input); a spill store is
inserted after the first schedule, behind `mov r0`, and its only edges
are anti-dependence or memory edges at latency 0, so no spelling that
keeps the parameter a spilled register value reaches either. Tried,
each identical in that block or worse elsewhere: `(void)&param`, an
`if (0)` use of its address, a block-local pointer to it (no stack
home, identical bytes), the parameters copied into an array (promoted,
identical), `volatile` local copies (homes at the frame's top, every
slot shifted, 91-110 rows), `volatile` parameters (158 or more), types
and statement orders. Left: an extra node or edge in the entry block
that leaves no instruction, or a store the after-allocation pass does
not reschedule (not a spill insertion), neither found.
func_ov007_0213a70c's two swapped values (a call result read twice, as two
argument copies, and the next statement's call result) tie in the last
colouring pass's spill pick: nothing is left below degree 14, both cost 2
at degree 14, and the tie goes to the higher vreg, the second result, which
is pushed first and takes fp ("Colouring order and the 8-clique rule"). On
the draft's graph a cost of 3 for it, 1 for the first, or the first
numbered above it each leave 0 wrong vregs; no degree change can, since the
two have the same neighbours apart from each other and a sum already
pushed, and no value live with only one of them exists without new code. A
call result is numbered after its call is lowered, never reserved before
the arguments: comma expressions around either call, and both calls inline
in the test, keep the order (small fixtures). The cost route is closed:
both costs follow from instructions the ROM has, and the ROM's shape
(the second result in the object coloured r5) needs a second reaching
definition, new code ("Spill choice and rematerialisation").
func_020a6fd4's three swapped values at lines 198-206 (an `@N` bound, a
pointer, the loop body's load through it) all go in the first sweep, so
colour order is number order, and the ROM needs the `@N` object numbered
above the load, out of reach of declarations; xray's what-ifs that fix all
three still predict a score of 3: an `add rX,sp,#K`/`ldrb` pair ordered by
the first schedule on height and kept by a tie in the reschedule, so both
would have to move together.

xray what-ifs on the registers class (claude): every statement move
tried scored at or above the current score, where registers alone
predicted 0-5. func_ov003_0213a300 4 -> 13 with `m` read first (14 as
`u32`; the block is scheduled in pressure mode); func_020525e8 18 with
a `vu32 *` local, 517 with propagation off added (it later matched with
the pointer re-assigned at the loop bottom, second round); func_020970d8
8 -> 55 and func_0204e4ac 12 -> 145 with `opt_lifetimes off`;
func_ov007_0213a70c, func_ov008_02138168, func_0208b840 and
func_ov008_021389e8 unchanged (5, 21, 10, 5; func_ov008_021389e8
later matched through a callee's prototype, "Register-pressure mode").

Prototypes against their callees (a survey of the 73 unmatched drafts
that declare and call a function, every call checked: observer
compiles of the unmodified drafts, the ROM's call sites, fixtures;
nothing compiled on the game). No correction left changes our output,
by any of the three ways a prototype reaches code:
- Argument registers (func_ov008_021389e8's lever, "Register-pressure
  mode"). No call passes a register the callee does not read and the
  ROM leaves unwritten before the `bl`, and every register the ROM
  writes just before a `bl` and never reads again is already passed, so
  every draft's argument count agrees with the ROM's call sites. Not
  visible in the ROM: an argument whose value was already in its
  register and that the draft omits; and whether a callee reads a
  register is judged heuristically (one forwarded to a deeper call
  counts as read).
- Return type. An unused non-void result adds one pcode per call but
  nothing to the pressure count ("Register-pressure mode"), so it acts
  only through a 100-pcode cut ("Moving a cut with trace-free pcodes").
  Flipping every unused-result call in each first-schedule block moves
  or creates a cut in four drafts only: in three the callee is `void`
  (a hand-written memset, a veneer to a `void` function, a matched
  `void` definition whose callers never read r0) and the fourth is far
  (func_020f0518, 155), so none is a lever. No unused non-void call sits
  before a cut.
- Narrow types and `()`. A `u8` or `u16` return assigned to an `int`,
  added, stored or shifted gives the same code and the same per-statement
  pcode counts as `s32` (the caller never re-extends a narrow return). A
  `u8` or `u16` parameter adds one extension (an `and`, or `lsl; lsr`;
  one pcode) for a computed `int` argument only, none for a constant or
  a byte or halfword load. Unprototyped `f()` declarations against full
  prototypes (pointer and `int` arguments): identical code and counts
  (fixtures).

The ROM's call sequences agree: the 29 rows where ours differs at a
mismatched callee's `bl` or its argument moves are all register
colouring or a shift from elsewhere, none an argument move or extension
one side lacks. Matcher rule: do not narrow a parameter where the ROM
shows no extension at the call and the draft passes a computed value; a
narrow type there adds an instruction (seven drafts have such calls).
The other mismatches (`void` declared for callees that return a value,
narrow returns, constants passed to narrow parameters, `()`
declarations, matched callee definitions the ROM's callers contradict)
are correctness only, predicted to leave every score unchanged.

## Open questions

- How many pcodes each CSE chain link adds before the block limit.
- What makes func_02065780's argument value interfere with r2 in the
  ROM: on fixtures only lifetimes off with a call-crossing reuse does,
  and that edit lost on the game (93), so the ROM's source differs
  elsewhere too ("Copy coalescing before colouring"); and which order
  before allocation makes func_020d4be0's ROM fp value its cheapest
  ("Colouring order and the 8-clique rule").
- Why the loop-bottom re-assignment gives the temp back for a global
  pointer's address but makes an object of an integer I/O address
  (observed only; the pass is not identified), whether `lda` also
  defines stack-object addresses (the fixtures cover globals only), and
  which source colours func_ov003_0213be28's `++` loop counter before its
  three hoisted temps ("Colouring order and the 8-clique rule").
- Which natural construct keeps func_020866b4's first-loop constants
  and base at degree 14 or more until the third sweep, so they are
  coloured before that loop's body values (one more long-lived value
  in the body would do it on the g-held graph; "Colouring order and the
  8-clique rule"), and
  which spelling makes one of the one-degree or one-position changes
  that give func_020508f0's remaining colouring, such as the first
  quad's first vertex pack numbered after `(u16)t1` ("The unmatched
  game drafts").
- What makes a single-definition value an `@N` or object other than
  CSE, loop invariants or two reaching definitions (the only lever left
  for func_ov007_0213a70c's spill-pick tie), what sets node flag
  `0x8000` ("Spill choice and rematerialisation"), and a spelling that
  moves func_020a6fd4's colour order and its `add`/`ldrb` order
  together ("The unmatched game drafts").
- A declaration that makes func_020743ac's stack-argument load and
  another parameter's home store share an alias without a narrow load
  ("The unmatched game drafts").
- A spelling that gives func_020a88d8's `add` the ROM's operand order
  while keeping `fa` in r0 ("The unmatched game drafts").
- A code-neutral way to give func_0205691c's plain `buf` one more
  remaining neighbour at its competing spill pick, or a cost of 1039
  or less (now 1045), and a source shape that keeps
  func_0201fa3c's sum live into its loop's constant preheader block (an
  invariant `sum + 1` inside the loop, hoisted there by backend LICM)
  without new code ("The unmatched game drafts").
- What gives three of func_02072ffc's byte locals a spill cost of 5
  or more (a second read run, or another definition in the web) while
  the fourth stays a spill pick; with that and the pointer parameter
  used directly, the simulation gives the ROM's spill set ("The
  unmatched game drafts").
- The natural field-side spelling in func_ov000_01ffd29c that costs 2
  at parse time and leaves no code (a zero term `+ (i - i)` does it, so
  the original had something the optimizer removed), and which pass
  deletes such a term under propagation off ("Propagation off when only
  order or registers differ").
- Whether a parameter's spill store can be placed by a pass that leaves
  its block out of the after-allocation reschedule, which would keep
  func_020a0024's entry block in its first-schedule order ("The
  unmatched game drafts").
- What puts func_02085c0c's remaining block in statement order in the
  ROM, where our first schedule orders it by height with no pressure
  pick (pressure mode, or a block boundary), and which source gives
  func_ov003_02134b0c's twins the ROM's interference graph ("The
  unmatched game drafts").
- Whether the operand-first, result-first and statement-split numbering
  edits also convert with propagation on: xray hints them only with it
  off, since every conversion had it ("Vreg numbering and xray's
  what-ifs").
- Why `0x4ffcd2`'s boundary moves with pass 2 on real code (only invented
  and renamed fixtures).
- Which rule after the first peephole removes a byte load's `& 0xff`
  that has another use ("Extension peephole").

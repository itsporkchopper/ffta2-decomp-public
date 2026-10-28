# Decompiling mwccarm 2.0/sp1p5 as a research instrument

rnd, 2026-10-26. A proposal and briefing for the `mwccarm-rnd` session.

## Summary

The matching work on ffta2 is limited by what we can explain about the
compiler. The allocator, scheduler, stack layout and spill code of
mwccarm 2.0/sp1p5 are explained and instrumented (`tools/xray.py`,
`docs/research/mwcc-regalloc.md`). The optimizer passes behind the
`opt_*` pragmas, the frontend's temporaries, the alias rules and most
instruction-selection idioms are not. Every board fix that depends on
them was found by trial. This paper proposes decompiling those parts of
mwccarm (not the whole compiler) to readable C. Each part is checked
against the real binary, and each result becomes a rule, a tool hook or a
model that the matching tools use. The build keeps using the original
compiler: a match must come from the original's output, so a modified
compiler is never a build tool. It is only an instrument.

## Target

| | |
|---|---|
| Binary | `tools/bin/mwccarm/2.0/sp1p5/mwccarm.exe`, 2,208,768 bytes |
| SHA-1 | `6153c610734690650e563e03c5bbf45c9a060ee6` |
| Banner | Metrowerks C/C++ for Embedded ARM, Version 3.0 build 131, runtime built Apr 3 2007 |
| Runtime | ships with `MSL_All-DLL80_x86.dll` (CodeWarrior's x86 MSL), `lmgr8c.dll` (licence manager) |
| Use in ffta2 | builds every function except func_0206e8f8 (sp1p6) and func_0201149c (sp1p2), `tools/compiler_overrides.txt` |
| Flags | `tools/configure.py` (`-O4,p -enum int -char signed -str noreuse -proc arm946e -gccext,on -fp soft -inline noauto -interworking ...`) |

Only `mwccarm.exe` matters. The linker and assembler are out of scope: the
link-time study found nothing (`docs/research/link-time.md`). The other
patch levels can be explained afterwards by diffing their binaries
against sp1p5.

## What is explained and what is not

Explained, with evidence and tools:

- Register coloring: simplify order, the colorer's choice of register,
  the callee-saved order, interference (`xray.py`; the rules are
  validated on 56/56 same-shape drafts).
- Virtual register numbering for params, declared locals and codegen
  temps (rules 1-6 in mwcc-regalloc.md), and stack-slot layout
  (`xray.py slots`).
- The list scheduler's keys and latencies. A Python model reproduces all
  48 dumped block schedules (`xray.py sched`), including the
  after-allocation reschedule.
- Where spill code is inserted, and which vreg each pass spills, with its
  cost and degree (`xray.py passes`).

Not explained, ordered by how many open drafts depend on it:

1. **The `opt_*` optimizer passes**: `opt_propagation`,
   `opt_common_subs`, `opt_loop_invariants`, `opt_strength_reduction`,
   `opt_lifetimes` (all five pragma names are strings in the binary).
   The board fixes of batches 949, 955 and 956 are mostly "pass X off plus
   a source change". search.py tries pragma combinations blind. A model of
   each pass would say, for a draft, what the pass does to it and whether
   turning it off can produce the ROM's code.
2. **Frontend temporaries and live-range splitting.** The order of the
   `@N` temps and when `opt_lifetimes` splits a variable come from
   experiments (`build/research/vregs/t*.c`), not from the code. The
   rules hold on the tested shapes; nothing says where they stop
   holding.
3. **Alias rules.** The alias test (0x559a20) and `make_alias` (0x559450)
   were read from the binary: non-const globals go to the worst-case set,
   and an access past a complete object's declared size does too. The
   half-size effect contradicts this. In banjo's func_020eae64,
   `s16 P[54]` changes the code while every access is in bounds (largest
   index 51), and `P[108]` and `P[]` do not. There is an alias rule we have
   not found.
4. **Instruction selection idioms**, each matched by recipe and
   explained by none:
   - `and #255` kept before a `strb` (func_020e72e0);
   - `subs; bne` against `sub; cmp; bgt`;
   - `movne #255` against `mvnne #0`;
   - the jump-table range of func_0201368c (d..u in 18 slots);
   - a constant from the pool against a `mov`;
   - how address arithmetic is grouped (the `reassoc` gains of
     2026-10-26).
5. **Spill cost and tie-breaks.** Picks are dumped, but the cost formula
   is not derived. The tie-break (among equal costs the first-declared
   local spills) is only observed (batch 953).

All five were worked by 2026-10-27, with x87 precision, literal pools,
inlining, the first schedule, scheduler memory edges, copy coalescing and
strength reduction (the `mwccarm-*.md` notes).

## Next (updated 2026-10-27 evening)

Census 2026-10-27: 207 unmatched; schedule 76, mixed 52, size 38,
registers 37. Worked by rnd after mwccarm-rnd stood down:

1. **If-conversion: done** (`mwccarm-if-conversion.md`): an arm becomes
   conditional instructions when at most 3 instructions (4 before a
   return; 5/20 when optimizing for size), with no call or flag-setting
   op, after head/tail merging. `match.py brief` notes it. It fires on 1
   of 172 analysable drafts.
2. **Loop and branch layout: small.** Branches only one side has occur in
   11 of 172 drafts, 1-3 each. Not worth a reconstruction now.
3. **Scheduler dependency edges: not the lever.** Of the 63 open schedule
   drafts, 41 also have register differences. In the other 22, removing
   one edge of the dumped DAG fixes few blocks: 13 blocks no single edge
   helps, 7 need a true data dependency (RAW) removed, 3 a memory edge, 1
   a register reuse (WAR); 5 come out in ROM order, 2 of them through a
   memory edge source could remove (a stack local ordered against
   another access). The ROM's order mostly needs a different instruction
   list into the scheduler, so the work is upstream (code generation,
   propagation, which temps exist: `mwccarm-first-schedule.md`) and in
   register allocation.
4. **Queued, re-scoped: what code generation emits per statement** (the
   instruction list and temps entering the first schedule), and register
   allocation where search's roles mode and `xray whatif` stop.

Lower: the post-allocation peephole passes, and expression emission order
(right-to-left argument traversal was seen only under one captured state).

## The map: the binary names its own source files

The binary carries source file names in assert strings: a plain scan
finds 147 `*.c` strings (143 unique names). Some assert names sit inside
longer strings the scan misses (`PeepholePatterns.c` at 0x5f2478), and
header and .cpp names exist too; mwccarm-rnd's symbol map has the exact
assert ownership. Function
names are not stored, but a function's asserts give its file, and
mweppc's `tools/evidence.py` names functions this way. The unexplained
items map to these files:

| item | sp1p5 files (from strings) | mweppc counterpart |
|---|---|---|
| propagation | `IroPropagate.c`, `IroRangePropagation.c` | `IroPropagate.c`, `CopyPropagation.c`, `ConstantPropagation.c` |
| common subexpressions | (no `IroCSE.c` string; find through the pragma) | `IroCSE.c`, `ValueNumbering.c` |
| loop invariants | `IroLoopInvariants.c`, `IroLoop.c`, `CodeMotion.c` | `CodeMotion.c`, `LoopOptimization.c` |
| strength reduction | `IroStrengthReduction.c` | `StrengthReduction.c` |
| lifetimes | `IroLifetime.c`, `LiveRegisters.c` | none (ARM-only name) |
| frontend temps | `CExpr.c`, `CExpr2.c`, `CExprGen.c`, `CInline.c`, `CIRTransform.c`, `ExpandIR*.c`, `IroVars.c` | `CExpr.c`, `CInline.c`, `CIRTransform.c`, `IroVars.c` |
| alias | `Alias.c`, `AliasPropagationARM.c`, `IroPointerAnalysis.c`, `IroDependenceAnalysis.c` | `Alias.c`, `IroPointerAnalysis.c` |
| instruction selection | `PCodeExpandARM.c`, `PCodeExpandThumb.c`, `ShifterOperandPropagation.c`, `AddressModePropagation.c`, `NintendoByteAccess.c`, `ConstantPools.c`, `DivideOpt.c`, `CodeGen*.c` | `InstrSelection.c`, `Peephole.c`, `Switch.c` (PPC: little direct help) |
| spilling | `xSpill.c`, `Coloring.c`, `InterferenceGraph.c` | `SpillCode.c`, `Coloring.c`, `InterferenceGraph.c` |
| scheduler (explained) | `Scheduler.c`, `SchedulerARM9.c` | `Scheduler.c` |

`NintendoByteAccess.c` and the `-proc arm946e` byte-access warnings look
specific to the DS target and are worth reading early for item 4.

Anchors already known (sp1p5 virtual addresses; from mwcc-regalloc.md
and `tools/xray.py` PATCHES):

| address | function |
|---|---|
| 0x403730 | getenv (the compiler's own) |
| 0x4f5bd0 / 0x4f5d80 | instruction cycles, ARM / Thumb |
| 0x4f8820, 0x4f8870, 0x4f88f0 | pcode insert / delete (clear the block's scheduled bit) |
| 0x4fc8a0 | stack slot assignment |
| 0x4fea00 / 0x4fea30 | scheduler register-pressure helpers |
| 0x4ff590 / 0x4ff750 / 0x4ff8c0 | selectinstruction / scheduleblock / scheduleinstructions |
| 0x50b5e0 | buildinterferencegraph |
| 0x513590 / 0x513930 / 0x513b00 / 0x513ca0 | simplifygraph / colorgraph / rewritepcode / colorinstructions |
| 0x559450 / 0x559a20 | make_alias / the alias test |
| 0x592a10 / 0x592c50 | spill slot assignment / insertspillcode |
| 0x5e761c | the active machine table (latencies) |
| 0x639858 | callee-saved register order (int[16]) |
| *(0x63ba40) | the IGNode array (0x36 bytes each) |

## Assets

- **Ghidra:** a project of this exact binary,
  `build/research/ghidra/proj/mwcc.gpr`. The full pseudocode export is
  `build/research/ghidra/mwccarm.c` (7.8 MB; the copy beside it is
  byte-identical to the build compiler), made by `DecompileAll.java`.
  Ghidra 12.1.4 is at `~/Applications/ghidra_12.1.4_PUBLIC`.
- **REA:** the `reverse-engineer-anything` skill and the `rea` MCP server
  (rea-agents 6.8.0) are set up for Codex with that Ghidra and with
  Hopper.
- **PPC decomps, read-only in `extern/ref/`:**
  - mweppc (doldecomp, CC0) is a matching decomp of the GameCube
    `mwcceppc`, internal version 2.4.7 builds 92-108. It has
    `src/frontend`, `src/optimizer` (39 files) and `src/backend`, plus
    tooling: `evidence.py` (naming by asserts), `equivalence.py` (two
    compilers, compare objects) and `prove.py`.
  - rayanht-mwcc (GameCube 1.x) is a second reference.
  - mwccarm is front end 3.0 build 131, a later generation, so expect the
    same structure and names with ARM-specific and newer code.
- **xray** (`tools/xray/hook.c`, `tools/xray.py`): the way to observe
  the real compiler mid-compile. Read its constraints before adding a
  hook. Host calls are allowed only in `xray_final`. Hook data goes on its
  own page (Rosetta treats writes next to code as self-modifying code).
  Each hook build lives under `build/xray/2.0/sp1p5/<hash>/`.
- **Test corpus:** 7,246 matched functions under `src/` (2026-10-26), plus their
  ROM bytes. Every one is a known-good input and output pair for the
  real compiler.

## Method

Work pass by pass, in the order of the table above. Stop when a pass has
paid off.

1. **Locate.** Start from the pass's pragma string or its assert file
   name and follow cross-references to the functions. Name them after
   the mweppc counterpart where the structure matches. Keep one symbol
   map (address, name, file, confidence) as the shared index.
2. **Read and write.** Write readable C for the pass's functions, citing
   the mweppc function each follows, and record every difference from
   PPC. Readable means correct, not byte-matching: this is not a matching
   decomp of the compiler (see Non-goals).
3. **Check against the binary.** For each claim, compile a small C case
   where the claim predicts a specific output and check it with the real
   compiler. Where output alone cannot tell, observe the pass with an
   xray hook: dump its input and output (IR or pcode) at the pass
   boundary and compare with what the readable C says. A claim is
   accepted when it predicts outputs, not when the code reads plausibly.
4. **Hand over.** Turn each confirmed result into something the matching
   work uses:
   - a rule or recipe (for `docs/matching-guide.md`, through rnd or the
     integrator);
   - an xray hook or report;
   - a model that `search.py` or `xray.py` can run (as the scheduler's
     list_schedule model was);
   - an explanation of an open case.

Success means explaining an open case (banjo's half-size alias effect;
func_0201368c's jump table) or predicting a pragma fix before anyone
tries it. Coverage and line counts are not the measure.

## Non-goals and constraints

- **Not a build compiler.** ffta2 is built and every match is proven with
  the original sp1p5. Nothing derived from the decomp replaces it in
  `tools/configure.py`, `match.py` or `search.py`'s scoring.
- **Not a full or matching decomp.** A faithful native rebuild would make
  search faster (no wibo, no Rosetta, compiling in-process). It needs
  every function to behave exactly, including bugs and table order, and
  a proof of that like mweppc's. Revisit only after the targeted passes
  have paid off.
- **Where the code lives.** Decompiled compiler source does not go into
  ffta2-decomp: that repo is pushed (`land.sh --push`). Keep it in a
  separate local repo with no remote (for example
  `~/misc-repos/mwccarm-decomp`). Publishing it is the owner's
  decision. ffta2-decomp receives notes, hooks, tools and recipes only.
- Usual ffta2 rules apply to anything landed there:
  - work in your own worktree;
  - tools run on Python 3.9 and pass `sh tools/selftest.sh`;
  - terse conventional commits with no attribution;
  - never edit `config/`, and never touch `src/` drafts (improvements go
    to the integrator).

## Open questions for the first week

- Can every unexplained item be reached from a string (pragma or assert
  file)? CSE has no `IroCSE.c` string.
- How far does front end 3.0 differ from mweppc's 2.4.7 in the optimizer?
  Compare one pass that is easy to locate (`IroStrengthReduction.c`)
  function by function.
- Which pass explains banjo's half-size case: `AliasPropagationARM.c`,
  `IroPointerAnalysis.c` or `IroDependenceAnalysis.c`?
- Is the IR at each pass boundary practical to dump with an xray hook, or
  is it better to compare final pcode only?

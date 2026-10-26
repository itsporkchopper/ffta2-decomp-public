# mwccarm register allocation

How mwccarm 2.0/sp1p5 assigns registers, from its own binary, and the
`tools/xray.py` dump that shows it for a draft. Started 2026-10-26 (rnd).

## Sources

- `doldecomp/mweppc` and `rayanht/mwcc`: matching decompilations of the
  CodeWarrior PPC compiler (GameCube). Their `src/backend/Coloring.c`,
  `InterferenceGraph.c`, `RegisterInfo.c` and `SpillCode.c` name the
  structures. Read-only clones in `extern/ref/` (gitignored).
- mwccarm.exe (sp1p5) itself: it carries the same backend modules (its
  assert strings name `Coloring.c`, `InterferenceGraph.c`, `LiveRegisters.c`,
  `Scheduler.c`). Ghidra pseudocode of the whole exe:
  `build/research/ghidra/mwccarm.c` (4590 functions, 5 MB).

## The allocator (verified in the ARM binary)

`colorinstructions` is at 0x513ca0 and has the PPC structure, one register
class (GPR) instead of PPC's several:

```
loop while a pass spills:
    buildinterferencegraph(proc)   0x50b5e0
    pushed = simplifygraph()       0x513590
    ok = colorgraph(pushed)        0x513930
    ok ? rewritepcode() 0x513b00 : insertspillcode() 0x592c50
```

- Virtual registers are numbered from 16 (`n_real_registers` = 16) in
  creation order. In the dumps so far: parameters first, then named
  locals, then compiler temporaries as code generation makes them.
- simplify: repeatedly scan virtual registers in ascending number; each
  one whose degree is below K (`available_registers`, 14 in the test) is
  pushed onto a LIFO list and its neighbours' degrees drop. When no node
  qualifies, the one with the lowest `spillCost / degree` is pushed
  (flagged nodes count as FLT_MAX), and scanning resumes.
- color: pop the list (the last pushed, so the highest-numbered
  register that simplified in the final scan, comes first). Take the
  lowest-numbered free register of the volatile mask (r0-r3, r12, lr in
  the test: 0x500f). If none, `obtain_nonvolatile_register` hands out the
  next callee-saved register (r4, r5, ... in order) and the node takes it.
- The callee-saved order comes from the compiler's list at 0x639858
  (int[16] per class): r4..r11 normally, but lr first (lr, r4, r5, ...)
  in a function that saves lr without needing it volatile (func_02036590:
  a leaf whose first callee-saved value went to lr). xray dumps the list.
- Consequence: among variables live across calls, the one colored first
  gets r4. With an easy graph that is the highest-numbered virtual
  register, i.e. the variable created last.

Checked on a three-call test (`f(a,b){x=g(a); y=g(b); return x+y+a;}`):
a = v16, b = v17, x's temp = v22; color order 22, 17, 16 gave r4, r5, r6,
exactly what the compiler emitted (`mov r5,r1; mov r6,r0; ... mov r4,r0`).

## Release build has no listing

mwccarm keeps the CodeGen pipeline's phase-dump calls ("AFTER REGISTER
COLORING", "FINAL CODE", gated on the byte at 0x63d504, the
`debuglisting` option) but the listing routine (0x5051b0) is an empty
stub. `#pragma debuglisting/dumpir/dumpphases on` and `-help all` produce
nothing. Hence the injected hook.

## The xray hook

`tools/xray/hook.c` is built with clang for i386 Windows, linked by
`xray.py` into a new `.xray` PE section of a copy of mwccarm.exe
(`build/xray/2.0/sp1p5/`), and three calls are redirected to it (two in
colorinstructions, one before final assembly). The hook only writes when
`MWCC_XRAY=path` is set; with or without it the objects are identical to
the original compiler's (checked with cmp).

Layouts used (sp1p5):

- IGNode, 0x36 bytes, array at `*(0x63ba40)`: +0 next, +4 Object*
  (variable, or 0 for a temp), +0xc spillCost, +0x28 vreg, +0x2a color,
  +0x2c flags (1 spilled, 2 pushed, 4 coalesced, 0x200 register pair),
  +0x2e degree, +0x32 edge list (edge: +4/+8 next for the lower/higher
  end, +0xc low vreg, +0xe high vreg).
- PCode: +0 next, +4 prev, +8 block, +0x24 byte offset in the final code,
  +0x28 opcode, +0x2a condition (0xe = AL), +0x2c argc, +0x2e args of 0xe
  bytes (kind 0 = register, class, effect 1 read / 2 write / 4 last use,
  reg). The same PCode objects survive coloring, scheduling and peephole,
  so a final instruction's offset maps back to its virtual registers.
- Object: +8 HashNameNode*, name string at +0xa.
- PCodeBlock: +0 next, +0x14 first pcode, +0x1c index.

## Pitfall: host calls after a spill

A kernel32 call (WriteFile, GetEnvironmentStrings) from the hook after
`insertspillcode` has run crashes inside wibo's thunk (SIGILL/SIGSEGV,
stock and patched wibo alike); the same call earlier in the function
works. The hook therefore buffers the whole dump (8 MB) and writes only in
`xray_final`, and reads MWCC_XRAY through the compiler's own getenv
(0x403730) rather than GetEnvironmentStrings.

## Open

- Rules for virtual register numbering by source construct (declaration
  order, first use, temporaries, inlined code) need a test series.
- Spill rounds: each pass renumbers; only the last (R 1) pass counts.

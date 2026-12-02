# Source quality

Owner since Pass 26: claude-3. Worktree `../ffta2-decomp-codex-source-quality-next`,
branch `agent/codex-source-quality-pass49`, based on Pass 48 (main `7c173659a`).

- Removed the 14 stray C drafts; `func_02017f20` is `_dfix`, as registered asm.
- Grouped 1,529 functions into 148 C sources: all 37 namesignal units,
  plus Pass 29's data-layout units (`pass28-unit-signals/signals.md`;
  agent g5: 153 functions, 169 new data bytes). Only ~650 ungrouped
  functions have boundary evidence at all; the rest stay one per file.
- `tools/bss_size.py` bounds terminal BSS from compiled C objects.
  `match.py type-data` verifies typed initialized data against the ROM.
  `match.py add-unit` checks ranges, relocations and link order.
- The six requested dispatch tables own 4,120 bytes of read-only data
  in C. The 512 distinct callbacks have exact C types across 515 slots.
  The linker keeps the event handler alias relative to its table.
- Applied 3,602 scoped renames, then 8,659 mechanical ones in Pass 27
  (`pass27-bindings/`: prototype and definition parameters, same-type
  fields), about 2,270 more in Passes 30-47, and 19,296 by naming agents
  (`pass27-naming/`, ranked by weak names left). Weak names: 44,186 to 20,988. `rebind.py` proves
  binding identity, default and BUGFIX, and guarded object equivalence.
- `python3 tools/configure.py --bugfix && ninja` selects
  `build/ffta2_usa_bugfix.nds`. Guards cover the unit-list count, projection
  attachment, graphics queue capacity, stale event-effect acceptance,
  effect-pool exhaustion, the shop's unset ingredient slot, unit creation's
  unreachable alpha-0 record, the battle clear window's wrong slot, the AI
  origin copy's wrong guard, the text concatenator's look-back, the unit
  sort's self-comparison, and the projection frame-step setter.

The one-instruction growth of `_dfix` moves `_ffix` four bytes. The
shifted callback-return literal targets `0x0201de70`. The resume and
yield targets, secure-area CRC, 515 dispatch slots and event alias were
verified, along with all 11 live scene callbacks and stack sizes.
The startup pool follows `ARM9_CTOR_START`. Four idle waits (1/16/100/44
before original movie lines 463/1076/1121/1136) let the shifted game win
the first battle, save, and reload. The default SHA-1 is
`7ec7646c527be6af87e3c7ab0ed454f952842001`.

Passes 34 and 37 made 60 tail-call returns and about 220 arguments explicit
(native-port's ABI evidence); Pass 38 proofs in `build/rebind-next/pass38-proof/`.

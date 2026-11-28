# Source quality

Worktree `../ffta2-decomp-codex-source-quality`, branch
`agent/codex-source-quality`.

- Removed all 14 tracked C drafts excluded by the DSD source list. Ninja
  compile and link commands were identical before and after. The registered
  name at `0x02017f20` is already `_dfix`, with an assembly match.
- `namesignal.py units` identified the projection-matrix and overlay slot
  accessors as two paired units. They now own 68 bytes of BSS and four
  bytes of initialized data, respectively. `match.py add-unit` validates
  the combined object before replacing single-function registrations.
  `namefacts.py`, `names.py` and `rebind.py` handle grouped sources.
- Applied 47 scoped renames with token, AST and matching verification.
  The rest of the weak bindings and evidence-backed span renames remain.
- Event opcodes and the builtin, AI and battle native call sites use
  typed dispatch entries. Initializer definitions in C remain open. The
  next data candidate is `gScriptBuiltinTable` at `0x021199c4–0x02119aa4`
  with 28 relocation-backed entries. Its callbacks need an ABI audit
  before standardizing their C signatures.
- `python3 tools/configure.py --bugfix && ninja` selects
  `build/ffta2_usa_bugfix.nds`. The first annotated fix removes an empty
  unit slot from the returned count. Verified the old and new behavior
  with mixed, all-filtered, unfiltered and empty inputs.

The shift experiment added one ARM NOP to `_dfix`, growing it from
`0x4c` to `0x50` and moving `_ffix` by four bytes. The scheduler initially
restored stale absolute addresses. Symbolic resume/yield targets and the
secure-area CRC update now let that build reach the title menu in melonDS
direct boot. Baseline and shifted screen hashes and game counters agree
through frame 1903. The unshifted build retains SHA-1
`7ec7646c527be6af87e3c7ab0ed454f952842001`. Logs, comparison scripts and
captures are in `build/shift/`. Other shift locations and physical
hardware boot remain to be tested.

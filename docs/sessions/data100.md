# ARM9 data coverage

Branch `agent/data100` at `../ffta2-decomp-data100`. The build directory
is private. The detached msg.py watcher writes `build/data100/msg-watcher.log`.

- Baseline .data 1,539/14,880, .rodata 28,756/32,256, .bss 94,431/122,336.
- Current .data 14,555/14,880, .rodata 32,248/32,256, .bss 117,850/122,336.
  All 7,626 functions are registered. DTCM is fully covered.
- Source/config 1c229db9d and 39feca406 passed all stock module checks and
  SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001. BUGFIX built and the
  default configuration was restored. Selftest and strict citecheck passed.
- 1cff2e526 preserves the 30-byte ov007 linker tail while registering
  the 62-byte menu buffer. The full ov007 module check passed.
- The next stock link exposed codegen differences in two ov004 readers
  after a type shrink. Both match with the original compiler view. A
  zero-offset alias supplies the actual 12-byte C backing separately.
- Recreate the listing with `python3 tools/progress.py --unowned`. The
  snapshot and reason ledger are data100-residuals.tsv. Replays, full
  gate logs and REA evidence are in `build/data100/`.

Source-quality owns ov006 .data [0x02136100,0x02136200) via 4d141ea2c and
main transfer BSS [0x0212e4a4,0x0212e4ac). Its held sub-display and
MenuGraphics sources were left alone. Its four-ID consumer needs an
extern view that matches the newly defined four-word C backing.

Main .data has 65 linker bytes and four scope-excluded UI literal bytes.
The eight .rodata bytes comprise two atan alignment bytes and a
six-byte nonzero MsgGroup tail with no established typed owner.

Of the 4,486 residual BSS bytes, 326 are confirmed linker padding and
eight are coordinated. The ledger accounts for 4,152 with unresolved
bounds. Large examples are NNS [0x02124dc8,0x02124f60) and Efx inputs and
mesh [0x02128854,0x02128954), [0x02128d5c,0x02128e9c). REA found no
exact references at those starts. Ov011's 32-byte suffix is already aligned.
The wireless handshake readers still use matching legacy compiler views.

Investigate the unresolved spans before proposing a 100% data claim.

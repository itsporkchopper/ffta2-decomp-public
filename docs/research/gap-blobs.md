# Gap blobs: code bytes outside every registered source

Status 2026-11-28, config as in this worktree. Script: `tools/gaps.py`
(read-only; `--hex` for words, `--asm` for disassembly, `--all-sections`
for the non-code sections).

## Result

**26 gaps, 2088 bytes, all in `main` `.text`.** This reproduces the 2088 in
our notes exactly. `itcm` and every overlay `.text` (ov000, ov002-ov015)
have zero uncovered bytes; ov001, ov016 and ov017 have no `.text`.

No gap byte lies inside a function symbol: no `kind:function` symbol starts
in or spans into any gap. The only symbol in any gap is `BuildInfo`
(`kind:data(any)`, no size) at 0x02000ba0. So "not covered by a registered
source" and "not covered by a source or a function symbol" give the same
2088.

| class | gaps | bytes | referenced? |
|---|---:|---:|---|
| ARM9 secure area: header (marker + CRC-16) | (part of 1) | 16 | n/a |
| ARM9 secure area: high-entropy filler between the BIOS stubs | 19 | 1912 | no |
| **table data in .text**: SDK module-params block + SDK marker string | 1 | 60 | yes, by unrelocated literals |
| **table data in .text**: SHA-1 constant table | 1 | 20 | yes, pc-relative |
| orphan literal pool of hand-written asm, past its symbol end | 1 | 8 | yes, pc-relative |
| unreferenced ARM code: operand-swap entries into FP routines | 4 | 72 | no |
| alignment padding (zeros or nop fill) | 0 | 0 | - |
| **total** | **26** | **2088** | |

Two gaps (80 bytes) are table data the integrator wants: 0x02000ba0 and
0x0200d438. 0x0201def0 is an orphan literal pool. No gap is padding. The only gaps that hold real
code are the four FP stubs (72 bytes). Nothing in any image refers to them.

## Method

1. For each module (`config/usa/arm9/delinks.txt`, `itcm/`, `dtcm/`,
   `overlays/ovNNN/`): take every header section with `kind:code` and
   subtract the `.text` ranges of every registered source in that file.
   The maximal uncovered runs are the gaps. Their count, sizes and section
   sums equal dsd's `_dsd_gap@main_*` `.text` output (below).
2. For each gap, list the symbols in `symbols.txt` that start in it or span
   into it. List the relocations in all `relocs.txt` files whose `to:` lands
   in it (module field `main`/`itcm`/`overlay(N)`/`overlays(...)` matched)
   or whose `from:` lies in it.
3. Scan for references to each gap, beyond the relocs.
   - **Code:** decode every function body in every ARM9 module (ARM:
     `ldr rd,[pc,#]`, `add/sub rd,pc,#`, `b/bl/blx`; Thumb: `ldr rd,[pc,#]`,
     `adr`, `b`, `bcc`, `bl/blx` pairs) and keep the targets that land in
     a gap.
   - **Raw words:** check every aligned word in every image
     (`extract/usa/arm9/arm9.bin` at 0x02000000, itcm/dtcm/arm7 at their
     `.yaml` `base_address`, overlays at `overlays.yaml` `base_address`)
     whose value, or value & ~1, lands in a gap.
   - **Check every hit by hand** (below).
   - **Positive control:** fake gaps at `_dsub` 0x0201858c, `_fsub`
     0x020198bc and the Thumb stub `WaitByLoop` 0x02000236 get 60, 89 and 7
     branch hits. These include the reloc'd sites 0x02014554 (main) and
     0x01ff871c (itcm), and the 7 `arm_call_thumb` relocs to 0x02000236.
     `REL_RE` parses every relocs.txt line except the one `link_time_const`.
     No relocs.txt has a Thumb-to-anything call kind, so the Thumb branch
     decoder has no reloc to check against.
4. Classify the bytes with `arm-none-eabi-objdump -b binary -m arm
   --adjust-vma`, then check by hand. The script's coarser rule-based classes
   agree (its `pc-loaded-data` is the SHA-1 table plus the pool); the
   sub-classes here are manual readings.

The 2088 note itself is not in `docs/` (grep). So "same method" is
inferred from the equal total plus dsd's output. `tools/census.py` and
`tools/regions.py` have no gap logic: census scores unmatched functions,
regions splits a function into regions.

Cross-check against dsd's own output:
- `build/usa/delinks/` in the main checkout is stale (files dated Oct 25;
  694 `.text` gap objects, 881588 bytes, from before the matching
  finished), and this worktree's `build/` is a symlink to it.
- The current delink outputs in `ffta2-decomp-worktrees.noindex/landing/
  build/usa/delinks/` (Nov 28 03:36) and `.../review-csq/build/usa/delinks/`
  (Nov 28 06:22) both have `.text` in 26 `_dsd_gap@main_*` objects totalling
  2088 bytes. The sorted size list is identical to the script's.
- With `--all-sections`, the uncovered rodata (32256), data (14820) and bss
  (122264) bytes also equal the landing build's gap-object section sums.

## Per-gap table

All gaps are `main .text`. "Refs" means the script's scan plus relocs;
"none" means no reloc `to:`, no branch or pc-relative load, and no raw word
in any ARM9 or ARM7 image.

| # | start | end | size | class | refs |
|---:|---|---|---:|---|---|
| 1 | 0x02000000 | 0x02000088 | 136 | secure area: 16-byte header + filler | coincidental words only (see below) |
| 2 | 0x02000090 | 0x020000f8 | 104 | secure-area filler | none |
| 3 | 0x020000fc | 0x0200015c | 96 | secure-area filler | coincidental words only |
| 4 | 0x02000160 | 0x020001c0 | 96 | secure-area filler | none |
| 5 | 0x020001c8 | 0x02000234 | 108 | secure-area filler | none |
| 6 | 0x0200023c | 0x02000284 | 72 | secure-area filler | none |
| 7 | 0x0200028c | 0x020002e0 | 84 | secure-area filler | none |
| 8 | 0x020002e8 | 0x02000364 | 124 | secure-area filler | coincidental word only |
| 9 | 0x0200036c | 0x020003d0 | 100 | secure-area filler | none |
| 10 | 0x020003d8 | 0x02000428 | 80 | secure-area filler | none |
| 11 | 0x02000430 | 0x02000490 | 96 | secure-area filler | none |
| 12 | 0x02000498 | 0x020004f4 | 92 | secure-area filler | none |
| 13 | 0x020004f8 | 0x0200055c | 100 | secure-area filler | none |
| 14 | 0x02000564 | 0x020005dc | 120 | secure-area filler | none |
| 15 | 0x020005e4 | 0x02000634 | 80 | secure-area filler | none |
| 16 | 0x02000638 | 0x020006a4 | 108 | secure-area filler | none |
| 17 | 0x020006a8 | 0x02000728 | 128 | secure-area filler | none |
| 18 | 0x02000730 | 0x0200079c | 108 | secure-area filler | none |
| 19 | 0x020007a0 | 0x02000800 | 96 | secure-area filler | none |
| 20 | 0x02000ba0 | 0x02000bdc | 60 | **DATA**: module-params block (36) + SDK marker string (24) | `Entry` 0x02000940, `Crt_LoadAutoloadSections` 0x02000aa8, CARD x3 |
| 21 | 0x0200d438 | 0x0200d44c | 20 | **DATA**: SHA-1 constants | `DGTi_hash2_arm4_small` x5 |
| 22 | 0x02018574 | 0x0201858c | 24 | unreferenced ARM: swap two doubles, falls into `_dsub` | none |
| 23 | 0x020190a0 | 0x020190ac | 12 | unreferenced ARM: swap two floats, falls into `_fdiv` | none |
| 24 | 0x020198b0 | 0x020198bc | 12 | unreferenced ARM: swap two floats, falls into `_fsub` | none |
| 25 | 0x0201a12c | 0x0201a144 | 24 | unreferenced ARM: swap two doubles, falls into `_ddiv` | none |
| 26 | 0x0201def0 | 0x0201def8 | 8 | orphan literal pool of `Task_InitializeResumeContext` | `Task_InitializeResumeContext` x5 |

## Notable gaps

### Secure area, 0x02000000-0x02000800 (gaps 1-19, 1928 bytes)

0x02000000-0x02000800 is the first 2 KiB of the ARM9 image, the secure
area. Its only registered sources are the 18 Thumb BIOS-call stubs
(`VBlankIntrWait` 0x02000088 ... `LZ77UnCompReadNormalWrite8bit`
0x0200079c, sizes 4 or 6). The 19 gaps are everything between them.

- **Header, 0x02000000-0x02000010 (16 bytes).** The first three words are
  the same value, which decodes as an ARM undefined instruction. The
  halfword at 0x0200000c repeats that value's low half. The u16 at
  0x0200000e equals CRC-16 (init 0xffff, poly 0xa001) of
  0x02000010..0x020007ff. The script computes both and prints them; they
  agree.
- **Filler (1912 bytes).**
  - The bytes have 7.91 bits/byte of entropy and use all 256 byte values.
  - Only 28 of 478 words have ARM condition AL. ARM code is almost all AL;
    random words would give about 30. So this is not ARM code.
  - Every `svc #n; bx lr` Thumb pattern in the 2 KiB (17 hits) sits in a
    registered stub (0x0200008a is inside `VBlankIntrWait`; the other 16
    are at stub addresses). So no BIOS stub is left unsymbolized.
  - Who generated the filler is unknown. It would be settled by the tool
    that builds the secure area (NitroSDK makerom documentation), or by
    comparing another NitroSDK title's secure area.
- **Not reachable.** No branch, pc-relative load or reloc targets any
  filler byte. The word hits are all constants that happen to fall in the
  range:
  - main 0x02000b70 = 0x0200002d: loaded at 0x02000ad8 in
    `Crt_InitArm9Memory` and written by `mcr p15,0,r0,c6,c1,0`, so it is
    a protection-region descriptor.
  - main 0x02007da4 = 0x0200002b: in `OS_InitArenaEx`'s pool and passed to
    `OS_SetProtectionRegion1` (bl 0x02008304), so also a region descriptor.
  - main 0x02008404 = 0x02000000: loaded by `OSi_ExceptionHandler`
    (0x020083a8) and used as the base of `stmdb ip!`, so the stores go
    below 0x02000000 and never touch the gap.
  - main 0x0203f054 = 0x02000306: an instruction (`andeq`) inside
    `SpriteAnim_Update`.
  - main 0x02119bac and 0x0211d304 = 0x02000100: words in the data tables
    `gBattlePositiveYDirectionalTileOffsets` and
    `gMenuGraphicsUnitAnimationPhaseTransferSelectors`. Neither address
    has a reloc.
  - arm7 0x02399bc4 = 0x02000080: an instruction (`andeq r0,r0,#0x80`)
    between `ldreq` and `streq`.

### 0x02000ba0-0x02000bdc: module-params block + marker string (DATA)

- **Words +0x00 to +0x23: the SDK module-params block.** `arm9.yaml` has
  `build_info: 2976` (= 0xba0), and the `BuildInfo` symbol sits here. The
  nine words are:
  - autoload list start and end, 0x02121660 and 0x02121678. That is
    0x0211e8e0 + itcm 0x2d20 + dtcm 0x60, i.e. just past the ITCM/DTCM
    autoload images in the original binary, and 24 bytes = 2 entries.
  - autoload start 0x0211e8e0.
  - static bss start 0x0211e8e0 and bss end 0x02132fc0. Both equal
    `arm9.yaml` `bss_start`/`bss_end`.
  - 0, matching `compressed: false`.
  - the SDK version. It equals `arm9.yaml` `sdk_version` 67204403
    (0x04017533).
  - two NitroSDK magic words (0xdec00621, 0x2106c0de).
- **Bytes +0x24 to +0x3b (0x02000bc4):** a 22-byte NUL-terminated SDK
  library marker string (the card-backup library tag), then 2 zero bytes.
- **References.**
  - `.word 0x02000ba0` in `src/main/Entry.s` (pool 0x02000940) and in
    `src/main/Crt_LoadAutoloadSections.s` (pool 0x02000aa8).
  - `OSi_ReferSymbol(0x02000bc4)` in `CARD_IdentifyBackup.c`,
    `CARDi_RequestStreamCommand.c` and `CARDi_RequestStreamCommandCore.c`
    (pool words 0x0200fd40, 0x0200fbcc, 0x0200faec).
- **Relocation gaps** that matter if this becomes a source:
  - relocs.txt has `load` relocs only from 0x02000ba0, 0x02000ba4,
    0x02000ba8 and 0x02000bac. Word +0x10 (0x02132fc0) has none.
  - No reloc points *to* 0x02000ba0 or 0x02000bc4. All five references
    are raw integers.

### 0x0200d438-0x0200d44c: SHA-1 constants (DATA)

- **Contents:** five words: the four SHA-1 round constants K0..K3 at
  +4..+0x10, in order, preceded by a mask at +0.
- **The mask** goes into r7 (0x0200d460). `and lr,r4,r7` /
  `and r4,r7,r4,ror #24` / `orr r4,r4,lr,ror #8` at 0x0200d478-0x0200d480
  byte-swap each loaded message word.
- **Readers:** `src/main/DGTi_hash2_arm4_small.s` (0x0200d44c, hand-written
  asm), the function that follows, reads them by negative pc-relative loads:
  - 0x0200d45c reads +4.
  - 0x0200d460 reads +0.
  - 0x0200d534, 0x0200d5a8 and 0x0200d624 read +8, +0xc and +0x10.
- The `.s` hard-codes these as `ldr rN, [pc, #-imm]`, so the table must
  stay exactly 0x14 bytes before the function.

### 0x0201def0-0x0201def8: orphan pool of `Task_InitializeResumeContext`

- `src/main/Task_InitializeResumeContext.s` (0x0201de40-0x0201def0,
  hand-written asm) ends its symbol at its own pool word 0x0201deec. Two
  more pool words follow in the gap.
- **0x0201def0 = 0x0201de6c.** It is loaded by `ldr lr, [pc, #0x88]` at
  0x0201de60 and used as a return address. The value is the instruction
  after `mov pc, r4` at 0x0201de68. relocs.txt has **no** reloc for this
  code pointer.
- **0x0201def4 = 0x02125a34.** It is loaded at 0x0201de6c, 0x0201de78,
  0x0201de84 and 0x0201de9c, and has a `load` reloc to `main` 0x02125a34
  (.bss).

### FP operand-swap entries (gaps 22-25, 72 bytes, unreferenced code)

Each gap is a run of `eor` triples that swaps the argument registers and
then runs straight into the next routine:

```
02018574: eor r1,r1,r3 / eor r3,r1,r3 / eor r1,r1,r3   ; r1<->r3
02018580: eor r0,r0,r2 / eor r2,r0,r2 / eor r0,r0,r2   ; r0<->r2
0201858c: _dsub                                        ; so computes b - a
020190a0: eor r0,r0,r1 / eor r1,r0,r1 / eor r0,r0,r1   ; r0<->r1, then _fdiv
020198b0: (same three eors)                            ; r0<->r1, then _fsub
0201a12c: (same six eors as 02018574)                  ; then _ddiv
```

- **No fall-through entry.** The bytes before each stub are a literal pool
  (`_dsqrt` ends 0x0201856c/0x02018570 with pool words; `_fsqrt` likewise
  at 0x020198a8/ac) or a `bx lr` (`_fneq` 0x0201909c, `_u32_div_f`
  0x0201a128). So a stub can only be entered by jumping to its start.
- **No reference.** No reloc, no direct branch, no pc-relative load and no
  raw word (`addr` or `addr|1`) in any ARM9 or ARM7 image targets
  0x02018574, 0x020190a0, 0x020198b0 or 0x0201a12c.
- **Not reachable** on static evidence. An address computed at run time
  cannot be ruled out statically.
- **Names unknown.** These are entry points dsd never symbolized; each
  returns `op(second, first)`. What would settle the names: a CodeWarrior
  ARM runtime symbol list (or a symbolized sibling NitroSDK project) that
  shows entries directly before `_dsub`, `_fdiv`, `_fsub` and `_ddiv`.
- They could be registered as `.s` functions (asmsrc-style) once named.
  That would cut the code gaps to the secure area plus the three data
  gaps.

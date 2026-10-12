# Matching guide

How to turn one original function into C that compiles to identical bytes.

## Loop

```
python3 tools/match.py info FUNC      # module, address, size, ARM/Thumb, source path
python3 tools/match.py asm FUNC       # original disassembly
# write src/<module>/<FUNC>.c (Thumb functions: src/<module>/<FUNC>.thumb.c)
python3 tools/match.py check FUNC     # compile with mwccarm and diff against the ROM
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
-fp soft -inline noauto -interworking`. Override per run with
`MWCC=2.0/sp2p4 python3 tools/match.py check FUNC` only when you suspect a
version difference; report it if a different version matches.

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

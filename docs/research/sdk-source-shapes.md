# SDK, MSL and GX source shapes

Moved from docs/matching-guide.md (2026-11-23) to keep the guide in its
budget. Read this for a NitroSDK (main 0x02000000-0x02010000), MSL, GX or
hardware-register function.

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
  func_ov000_01ffbfac).
- G3 texcoord/vertex packs in the wrong form under `opt_common_subs off`:
  CSE on plus lo-first NitroSDK G3_TexCoord/G3_Vtx inlines with s16 args
  gave the ROM's form and exact size (func_020c59e4, func_020a42d0).
  G3 MMIO as NitroSDK inlines evaluates the args before the stores
  (func_0203f708).

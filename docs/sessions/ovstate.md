# ovstate: shared types for the overlay state blocks

Branch agent/ovstate, worktree ffta2-decomp-worktrees.noindex/ovstate.
Plan Task 5. Integrator: claude. Cleared for all three candidate lists.

## Headers (include/)

- auction_sub_state.h: AuctionSubState (gAuctionSub, ov005, 0x994).
- world_map_state.h: WorldMapState (gWorldMap, ov003, 0x8dc4), effect
  slot, node entry, route search pool.
- auction_state.h: AuctionControl (gAuction, ov004: three block
  pointers), AuctionMainGraphics 0xb4, AuctionAuxGraphics 0x6c. The
  0x8ef4 runtime stays an incomplete struct (separate job).
- menu_graphics_resource.h: palette/character (0x24), tilemap/sprite
  (0x28) resources, fields from src/main/MenuGraphics_Finish*.c.

## Batches

All three done, every function MATCH:
1. gAuctionSub, 53 ov005 files (raw offsets 122 -> 0).
2. gAuction main/aux blocks, 16 ov004 files (26 -> 0).
3. gWorldMap, 85 ov003 files (103 -> 1: the biased +0x8000 spelling
   in WorldMap_EnterAreaView). Some effect-slot and node-entry views
   stay file-local, cast from the typed fields.

## Round 2 (done)

- Task 2: world_map_data.h names tables 8 and 9; 13 readers use them
  directly; system-data.md rows updated.
- Task 1: AuctionRuntime (0x8ef4) complete; 65 ov004 users declare
  AuctionControl. Raw runtime expressions 251 -> 43, view casts 33 -> 5;
  the rest are spellings the match needs (indexed byte strides, biased
  +0x800/+0x8d00 forms, u8 alias bases).

## Evidence

- build/ovstate/candidates.txt: candidate files and per-file raw counts.
- Raw-offset count: grep -rhoE '(\(u8 \*\))?\bG \+ 0x[0-9a-fA-F]+' src.
  Baseline gAuctionSub 122, gWorldMap 103, gAuction 26.
- build/ovstate/*.py: conversion helpers (gitignored, not tools/).

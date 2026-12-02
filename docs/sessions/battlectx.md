# battlectx: shared battle context type

Owner: battlectx (agent of `claude`), branch agent/battlectx.

## State

- include/battle_context.h: BattleContext 0xc950 (regions tile the block;
  each boundary is a fill or clear size), BattleControl 0x14 (gBattleControl),
  BattleCalcRuntime, BattleScriptRuntime, BattleActionCommand,
  BattleArrowCards, BattleRandomState, BattleTask. include/sprite_resource.h:
  SpriteResourceCache 0x3dec, SpriteAnimManager 0x5fcc. Field offsets are
  clang-checked against their comments (build/battlectx/layoutcheck.py).
- Batches 1-5 (190 + 27 + 67 + 10 + 26 sources, incl. BattleContextRuntime,
  BattleTileSearch, BattleEffectActorPaletteRuntime, ScriptBuiltin_RunUnitCommandLoop)
  plus 35 sprite_resource.h users converted, every function MATCHes;
  BattleContext.actorManager embeds include/unit_actor.h's UnitActorManager.
  Left untyped: BattleScriptNative_SetUnitActionOrTransitionFlag (bitfield
  write at actorManager+0x26a0, a u8 field in unit_actor.h).
- Section B (sprite_resource.h users, 35 files) cleared, not started: their
  views type the allocators as function pointers and the lists as node
  pointers, so the header needs function-pointer fields first.

## Evidence

- build/battlectx/scan.py ROOT > scan.tsv: every context access (file, line,
  function, offset, width, form); candidates.txt: per-file classes.
- build/battlectx/conv.py: the batch converter; check2.log: match results.
- Brief grep `grep -rhoE "Battle_GetContext\(\) \+ 0x[0-9a-fA-F]+" src | wc -l`:
  500 before, 301 / 229 / 118 / 86 after batches 1-4, 10 after round 2.

## Next

- Left: claude-2's conflicting files, Battle_RunAbilityTargetTileSelection
  (ctx+0xc000 CSE), UiWindowResourceLoadRuntime (SystemData_GetTable clash),
  sprite views kept in SpriteAnim_CompactResourceBuffers, SpriteAnim_ReleaseLayer
  (cache view), SpriteResource_UpdateLoads, MenuSpritesRuntime.

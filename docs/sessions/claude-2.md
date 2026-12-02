# claude-2

Research and tooling session (branch agent/claude-2). Lands its own
`tools/` and `docs/` changes with `land.sh` (no push). Updated 2026-11-29.

## Done (on main)

- Player: `play.py watch|hits|unwatch|units`; `read`/`write` reach the DTCM.
- Movies: `quest.jsonl` continues `smoke` to a forced law violation.
- Laws: law.md Q1/Q4 settled; `tools/laws.py` (quest -> formation -> law).
- EFX 0x600 fill (efx.md), both RNG streams checked live (rng.md), unit
  flag bits per unit, ability 799 = Attack (spcalc.md).
- Types: unit_actor.h (UnitActor 0xf8 x 18, manager 0x26b4 at battle ctx
  +0x9db8; ~186 users), sprite_instance.h (0x54 at UnitActor +0x1c; 30 users).
- `.ebn`/`.obn` resources (ebn-obn.md; tools/ffta2obn.py check/png: 76 files).
- SpriteAnimation (0x154) + layer (0x44) in sprite_resource.h, ~130 users;
  UnitActorAnimationCacheEntry, UnitActorCommand (0x20; 38 files) in unit_actor.h.
- include/save_data.h: SaveMainBlock (0x3400) and SaveSecondaryBlock (0x1600)
  with ~20 sub-records; ~250 users typed in 13 batches (list
  build/savedata_candidates.txt); roster macros SAVE_MAIN_BLOCK_FROM_ROSTER.
- `smoke.py trace MOVIE OUT.tsv`; small types (map_texture_animation.h, ...).
- Effects: efx_element.h (EfxElement + 11 kinds, 63 files), efx_node.h (EfxNode,
  EfxNodeResource + 7 emitter kinds, 80 files), efx_curve.h, efx_element_resource.h
  (0x50 shared part + 12 kinds, 56 files); element/node pointers all typed;
  EfxNodeContext (gEfxCurrentNodeContext).
- battle_action.h UnitAiRuntime (0x1100c; ~213 files). auction_state.h
  AuctionSpriteSystem (0xa4e4, not a BattleContext) + sprite records; 22 files.
- party_menu.h: PartyMenuContext (0x624, gPartyMenu), PartyMenuListWindow
  (0x220), 4 small UiObj windows; batches 1-3 of 7 landed (65 files).

## Evidence (local, build/ is not in git)

`build/c2_*.state` savestates (`play.py load`); the quest movie rebuilds them.

## Next

- Party menu batches 4-7 (small windows, list kinds, banked item list):
  rows in build/pmctx_candidates.txt; prompt pattern from batches 1-3.
- Leftovers: no type for the scene-load +4 window.
- Open law items (later play): byte var 0x192's reader, the flags 0x654+ menu.

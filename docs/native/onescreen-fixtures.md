# One-screen UI fixtures

The fixtures behind `tools/native/onescreen_goldens.sh` hold game state,
so they live under the gitignored `build/native/onescreen/fixtures/`.
What is committed: the rows (`tools/native/onescreen/fixtures.tsv`), their
SHA-256 hashes (`tools/native/onescreen/fixtures.sha256`; the goldens
script refuses to run when a fixture is missing or changed) and the
pointer replays (`tools/native/onescreen/*-pointer.lines`).

## Where they come from

- `redesign/`: copied on 2026-12-01 from the paused widescreen-redesign
  worktree's `build/native/redesign/` (that worktree is not touched; a
  read-only patch and tar of its source are in the main checkout's
  `build/onescreen-salvage/`). Every `.sav` used is the same 64 KiB save
  (hash `56a6b4df...`); where it was first written is not recorded.
- `redesign/quest/movie.script`: the quest movie (`tools/movies/quest.jsonl`)
  as a counter script, the same as `build/native/quest.counter.script` in
  the main checkout minus its screenshot lines. Its single `write` is the
  movie's own documented memory write. The battle row replays it with the
  main checkout's `build/native/quest.cardgates`.
- `pub/`, `clan/`: see the comments above the `pub`, `clan-subs`,
  `clan-territory`, `camoa`, `dispatch` and `clan-report` rows in
  `fixtures.tsv`.
- `party/`: written by `sh port/tests/party_test.sh` (it derives the
  abilities fixture from `redesign/stock-party`).
- `auction/rounds.script`: `redesign/release-auction/replay.script` with
  the Bonuses poke added at 2290 and A pressed every 120 frames from 10620
  to 18780 except 17580 (so the records screen's award stays up), written
  2026-12-01; its save is `redesign/release-auction/fixture.sav`.
- `auction/items.script`: `redesign/release-auction/replay.script` with
  four more pokes at 2290 (below), A every 120 frames from 10620 to 18900
  except 17580 (the award stays up) and B at 17880 (closes the prizes
  list), cut at 19000; written 2026-12-02. Same save.
- `auction/exits.script`: `redesign/release-auction/replay.script`, A at
  10620 and 10740, round 2's lot skipped (Down 10800, A 10860, Up 10930,
  A 10980), A every 120 frames from 11400 to 13000, Start at 13130, Up at
  13200 and A at 13250 (Retire); written 2026-12-02. Same save. Skip is
  disabled in round 1 (saved flag byte +0xa1 bit 4 clear until a round's
  result, Auction_ShowChoiceMessageWithDescription.c:78-80;
  Auction_PresentAndStoreBidderResult.c:98), and a Start pressed while a
  tick's effects play is not seen (13060 was not), hence these frames.
- `shell/empty.sav`: 64 KiB of zero bytes; `shell/credits.script`:
  see the comment above the `shell-credits` row in `fixtures.tsv`.
- The `between` row and `between-pointer.lines` reuse
  `redesign/quest/movie.script` (no new fixture file);
  `port/tests/shell_reader_test.sh` makes its own RAM dumps of the quest
  movie and of `scion/belias.script` under
  `build/native/onescreen/reader-dumps/`.

Touch releases in the scripts are written `F touch -`, the replay format's
release (port/runtime/main.c); `F touch up` and `F touch off` lines in
redesign/stock-map-quests/{clan-menu,map-popover}.script and
clan/{subs,territory}.script were rewritten to it on 2026-12-01, when
main's stricter replay parser stopped reading other words as a release.

## Synthetic states

A script line `F write ADDR HEX` pokes RAM. The user accepted RAM-poked
states for goldens and pointer tests (2026-12-01); they never count toward
the invariant check, which stays on the smoke and quest movies
(`tools/native/onescreen_check.sh`).

| fixture script | writes | addresses written (`F write`) |
|---|---|---|
| redesign/shop/details.script | 22 | 0x0212b0e0 0x0212d398 0x0212d3d8 0x0212d418 0x0212d458 0x0212d498 0x0212d4d8 0x0212d518 0x0212d558 0x0212d598 0x0212d5d8 0x0212d618 0x0212d658 0x0212d698 0x0212d700 0x0212d714 0x0212d73a 0x0212d73c 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 |
| redesign/shop/error.script | 22 | 0x0212b0e0 0x0212d398 0x0212d3d8 0x0212d418 0x0212d458 0x0212d498 0x0212d4d8 0x0212d518 0x0212d558 0x0212d598 0x0212d5d8 0x0212d618 0x0212d658 0x0212d698 0x0212d700 0x0212d714 0x0212d73a 0x0212d73c 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 |
| redesign/shop/sell-loot.script | 22 | 0x0212b0e0 0x0212d398 0x0212d3d8 0x0212d418 0x0212d458 0x0212d498 0x0212d4d8 0x0212d518 0x0212d558 0x0212d598 0x0212d5d8 0x0212d618 0x0212d658 0x0212d698 0x0212d700 0x0212d714 0x0212d73a 0x0212d73c 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 |
| redesign/stock-map-quests/clan-menu.script | 4 | 0x0212d714 0x0212d73e 0x0212d7d0 0x0212d848 |
| redesign/stock-map-quests/map-popover.script | 3 | 0x0212d73e 0x0212d7d0 0x0212d848 |
| redesign/stock-party/equipment.script | 1 | 0x0212d714 |
| redesign/stock-party/jobs.script | 1 | 0x0212d714 |
| redesign/stock-party/permissions.script | 1 | 0x0212d714 |
| party/abilities.script | 1 | 0x0212d714 |
| shell/credits.script | 2 | 0x0212615e 0x02132fa4 |
| redesign/quest/movie.script | 1 | 0x212d9a6 |
| scion/belias.script | 1 | see the comment above the `scion` row in `fixtures.tsv` |
| redesign/bazaar/receipt.script | 10 | 0x0212b0e0 0x0212d398 0x0212d700 0x0212d714 0x0212d73a 0x0212d73c 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 |
| redesign/release-auction/replay.script | 7 | 0x0212b0e0 0x0212d700 0x0212d714 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 |
| auction/rounds.script | 8 | the release-auction replay's 7, plus 0x0212da8e (`gMainSaveBlock`+0x29ee: the saved auction Bonuses counter, `SaveAuctionState.progressCounters[1]`, include/save_data.h:136, set to 19 so this auction's bonus reaches its milestone of 20) |
| auction/items.script | 11 | the release-auction replay's 7, plus 0x0212daf9 (AS+0x6d, `groupFlags[1]` = 1: the hall's house, group 1, holds an item auction, the state `WorldMap_ResetAuctionPhaseFlags` leaves a house in after it was won, src/ov003/WorldMap_ResetAuctionPhaseFlags.c:20-22), 0x0212daea (AS+0x5c+2, `groupRewardItemIds[1]` = 286) and 0x0212daba (AS+0x2c+2, `areaLotItemIds[1..3]` = 331, 387, 332): these two are overwritten before the hall by the game's own roll (`WorldMap_RollAuctionRewards`, called per house from WorldMap_ResetAuctions.c:68; which call runs here is not established), so the run's lots are 294, 236, 332 and its grand prize 321 (the ds dump at 6140; entries of table 33 rows 1-3 and table 34 row 1); and 0x0212da90 (AS+4, the saved 1st counter `progressCounters[2]` = 4: this auction's one win reaches its milestone 5, table 29 row 2 = {5, 3}, a prize unlock) |
| auction/exits.script | 7 | the release-auction replay's 7 |
| clan/subs.script | 4 | 0x0212d714 0x0212d73e 0x0212d7d0 0x0212d848 |
| clan/territory.script | 4 | 0x0212d714 0x0212d73e 0x0212d7d0 0x0212d848 |
| pub/pages.script | 0 | none |
| clan/camoa.script | 10 | 0x0212b0e0 0x0212d398 0x0212d700 0x0212d714 0x0212d73a 0x0212d73c 0x0212d73e 0x0212d7d0 0x0212d848 0x0212d8f7 (the receipt replay's, at 2290) |
| clan/dispatch.script | 11 | the camoa script's 10, plus 0x0212d704 (`gMainSaveBlock`+0x2664, the clan's four talents, include/save_data.h:196) set to 99 each at 2290 (the write round 3 used to reach the dispatch party, docs/native/views/clan-travel.md "Run-time checks, round 3") |
| clan/report.script | 4 | 0x0212d714 0x0212d73e 0x0212d7d0 0x0212d848 (the clan-menu script's) |

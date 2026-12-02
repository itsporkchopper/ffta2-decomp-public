# codex-gameplay-qol

Worktree `../ffta2-decomp-codex-gameplay-qol`, branch `agent/codex-gameplay-qol`.
The local executable is `build/native/ffta2-native`. Gameplay flags and
controls are documented in `docs/native/README.md`.

Verification fixtures under `build/native`:
- `initiative-replay` checks ready ties, order preview, and the sale gate.
- `ap-replay` checks AP doubling, privilege bonuses, and off-job mastery.
- `dispatch-verification` checks both stock dismissal modes.
- `training-dismissal-verification` checks ordinary Dismiss and recruitment controls.
- `quest-deadline-verification` checks quest 298 from acceptance to expiry.
- `gameplay-action-verification` checks Optimize and replays the idle banner.
- `auction-dispatch-verification` checks auction RNG and calendar flags.
- `friendly-attack-verification` checks stock Attack targeting and Select.
- `quest-offer-verification` checks posting expiry, cooldown, and acceptance.
- `quest-retry-verification` checks expiry, failure, success, and calendar waits.
- `target-cursor-verification` checks stock cancel, cursor, and hover.
- `rare-consumable-verification` checks all three inventory-backed groups.
- `bazaar-loot-verification` checks the stock sell gate and Select override.
- `battle-cursor-snap-verification` checks stock tile input and cursor position.
- `optimize-training-verification` checks stock gear ranking and application.
- `job-ability-swap-verification` checks the outgoing set and the saved unit.
- `rare-consumable-sales-verification` checks all six protected sale items.
- `shop-top-up-verification` checks affordability and replays Buy, cancel, and payment.
- `dispatch-lead-verification` checks stock scoring and selection without changing drafts.
- `face-nearest-verification` checks Wait input against the native battle roster.
- `dispatch-scoring-verification` checks the stock evaluation and saved result on quest 59.
- `presentation-qol-verification` checks real glyph delays and action sprite stepping.
- `cutscene-skip-verification` replays held Start through story dialogue to a choice.
- `remember-cursor-verification` checks canceling and reopening the battle Move cursor.
- `unlisted-sales-verification` checks the equipment sale gate and Select override.
- `enemy-target-cycle-verification` checks legal Attack targets, tap release, and cancel.
- `party-unit-memory-verification` checks Party reorder, load reset, and reopen.
- `deployment-cycle-verification` checks selection, placement marks, and working slots.
- `training-gear-verification` checks legal gear previews and normal confirmation.

Stock smoke, stock quest, and Attack-guard smoke passed 32, 37, and 32
checks. The worktree has a private `build/sweep` directory for self-tests.
The `codex-gameplay-qol` message watcher logs to `build/native/coordination`.

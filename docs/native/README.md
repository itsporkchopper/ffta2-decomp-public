# Native port

A native macOS arm64 build of FFTA2 from this repository's C, on one 16:9
screen. It follows the design of khdays-port (the Kingdom Hearts 358/2 Days
port, MIT, https://github.com/yokimitsuro/khdays-port; a reference clone is
`extern/khdays-port`, gitignored).

- `design.md`: what is built and how; what is taken from khdays-port and
  what has to differ for FFTA2 and for macOS arm64.
- `roadmap.md`: phases in order, each with its exit test.
- `phase2-ram.md`: how RAM compares with melonDS at the smoke checkpoints,
  how the runs are lined up, and why what differs differs.
- `handoff.md`: the working state, how to build and replay, what is open
  and the debugging recipes that worked.
- Session state: `docs/sessions/native-port.md`.

## Optional gameplay rules

Press **F1** or **Command+,** in the game window to open Gameplay options.
The overlay pauses the game. Choose a category, change any checkbox, and use
**Done** or **Escape** to resume. Each change saves a boolean in the
`Gameplay` dictionary in `Settings.plist` and applies the next time you
open the app. Missing settings use the executable's build defaults.

A command-line switch takes precedence for that launch. For example,
`--double-ap` enables the rule and `--no-double-ap` disables it for the
session. The overlay shows command-line overrides beside the affected
preferences. Scripted replays use build defaults and any explicit switches.

Pass `--faster-battle-animations` to accelerate eligible battle action
sprites between their animation cues. Pass `--fast-text` to reveal glyphs
immediately even when the save uses Slow text. Authored text pauses and
page confirmation still run normally.

Pass `--skip-cutscenes` to hold Start and fast-forward supported story
scenes. It advances ordinary dialogue and speeds through timed and camera
waits. Audio playback pauses during fast-forward. Choices still require input.

Pass `--remember-cursor` to restore the last legal Move tile when you
cancel and reopen Move in the same turn. It also keeps Act highlighted
when you return from its submenu and Act is available.

All four options can also be enabled as build defaults by passing
them to `sh tools/native/build_runtime.sh`. The standard build defaults to off.

Pass `--player-initiative-ties` to give an eligible manually controlled
unit priority when two units are ready at exactly the same readiness.
The battle resolves current and forced turns before applying the tie-break.
The turn-order preview uses each unit's current eligibility.

Pass `--protect-limited-stock` to block shop sales of equipment marked
as limited stock. It protects every copy of that equipment while the
flag is active.

Pass `--protect-ready-bazaar-loot` to reserve loot for available unlisted
recipes when you own every ingredient. The rule protects all copies.
Hold Select while pressing A on the sell list to open the stock warning
and quantity selector for a deliberate sale.

Pass `--protect-rare-consumable-sales` to protect every owned copy of
consumables excluded from stock shops. Hold Select while pressing A on
the sell list to open the quantity selector for a deliberate sale.

Pass `--protect-unlisted-equipment-sales` to protect ordinary equipment
currently unavailable from the Shop's buy list. Hold Select while pressing
A on the sell list to open the quantity selector for a deliberate sale.

Pass `--shop-consumable-top-up` to set the Shop buy quantity with Select
while buying a listed consumable. It selects enough to bring the owned
total up to 10, within your current gil. A still confirms the purchase.

Pass `--double-ap` to double base quest AP for equipment abilities.
The game adds earned clan privilege bonuses after doubling the base award.

Pass `--continue-ap-training` to keep earning AP toward a partially
learned ability after changing jobs. The teaching gear must be equipped
and compatible. Start learning in a job that normally teaches the ability.

Pass `--protect-dispatched-units` to prevent dismissal or roster replacement
of a unit with an active quest assignment. End the assignment before
dismissing the unit.

Pass `--protect-training-units` to disable Dismiss in the ordinary Party
menu when a unit has AP toward an unmastered ability. Recruitment uses
its separate roster replacement prompt.

Pass `--remember-party-unit` to reopen Party from the World Map on the
roster member you last selected. The cursor follows that member through
sorting. The memory resets when you load a save or return to the title.

Pass `--longer-quest-deadlines` to add five days to timed regular quests
when you accept them. The offer shows the longer deadline. Active quests
continue using the countdown saved when you accepted them.

Pass `--longer-quest-offers` to keep newly posted timed regular quests
available for five extra days before acceptance. The added days also
extend the new offer's priority window. Existing postings keep their
saved time and priority.

Pass `--shorter-quest-retries` to reduce the fixed wait to repost a timed
regular quest after it expires, is abandoned, or ends unsuccessfully.
The wait is halved, rounded up, with a maximum reduction of ten days.

Pass `--preserve-optimize-abilities` to keep selected reaction and
support abilities when the optimized gear still grants them. A support
ability also has to be compatible with the new loadout.

Pass `--optimize-for-ability-training` to favor gear that teaches an
ability the unit has started learning in their current job. Each stock
ranking pass tries eligible training gear first and uses the usual
ranking if none qualifies. Keep Select held until the confirmation
closes to use the normal ranking for that Optimize.

Pass `--find-training-gear` to tap Select in the Party equipment list.
It moves the preview to the next equippable item in the current tab that
advances an ability you have started learning in your current job. A still
equips the highlighted item using the usual checks.

Pass `--swap-job-ability-sets` to keep your outgoing job's ability set as
secondary when you change to the job already in your secondary slot.
The outgoing set must be selectable for the new job under the usual
race and learning rules.

Pass `--auto-advance-battle-banner` to dismiss the generic battle-start
banner after 45 frames waiting for input. A, B, and touch can still
dismiss the banner as soon as its opening finishes.

Pass `--prioritize-unowned-auction-prizes` to favor unowned equipment
when the auction rolls its lot and sweep prizes. It uses the same prize
pool and leaves a rolled consumable in place.

Pass `--shorter-dispatches` to halve the number of days for a new
manual dispatch, rounding up. Dispatches that are already underway keep
their remaining days.

Pass `--suggest-dispatch-lead` to press Select on a Clan Pub dispatch
with an empty lead slot. The unit strip highlights an available unit
by the game's lead grade, then lead score. You still place the unit
and confirm the dispatch.

Pass `--accurate-dispatch-scoring` to use the original lead and member
scores in the native game's dispatch evaluations. The scores feed
the existing grade, success checks, and saved dispatch result.

Pass `--guard-friendly-basic-attacks` to block manually targeting a unit
on the attacker's side with a single-tile basic Attack. To do so
deliberately, hold Select while pressing A.

Pass `--protect-last-rare-consumable` to guard the last copy of a
consumable excluded from stock shops during normal battle target
confirmation, including Item and Mirror Items. You can still preview
the action. Hold Select while pressing A to spend the last copy.

Pass `--restore-target-cursor` to return the cursor to the tile you aimed
at when you cancel a manual free-tile target preview. This also works
after you cycle through the affected units.

Pass `--face-nearest-enemy` to press Y while choosing a facing after
Wait. The unit turns toward the nearest visible enemy still in play.
Use A to confirm or the D-pad to choose a different direction.

Pass `--snap-battle-cursor-to-unit` to return the tile cursor to the active
unit by pressing Y during manual Move or ability tile selection.

Pass `--cycle-attack-targets` to tap Select while aiming a basic
single-target Attack and move the cursor between visible enemies in range.
A still opens the normal Attack preview. Hold Select while pressing A to
use the deliberate override for friendly Attack or rare Items.

Pass `--cycle-unplaced-deployment-units` to press Select in the main
deployment view and highlight the next roster member you can still place.
A and touch still use the usual placement controls.

These rules work with standard save files.

    build/native/ffta2-native --app --double-ap --continue-ap-training

## Save data

The cartridge save remains a raw 64 KiB file. Native mechanics can keep
extra data in the adjacent `<cartridge save>.state` file. For example,
`--save campaign.sav` uses `campaign.sav.state`. Keep both files together
when moving a save. A cartridge save on its own loads with default extra
state.

The save directory must exist and be writable. Each native session holds a
lock for its cartridge path until it exits. Use distinct `--save` paths for
parallel runs or pass `--save ""` to run without a persistent save. The
directory's `.ffta2-locks` entries are used for locking.

Each normal slot and the suspend slot has its own records. The native port
checks that the records belong to the cartridge payload being loaded. It
writes the sidecar after a cartridge save succeeds. A metadata-only update
can retry a failed sidecar write within the same session. If the sidecar is
unreadable or has an unsupported version, the game can still load the
cartridge save and the native port preserves the sidecar file.

Native mechanics use `save_state_get` and `save_state_set` from
`port/runtime/save_state.h`. Use a versioned key and encode fields explicitly.
Changes are held in memory until the game saves. A new game starts with no
records. The sidecar uses a versioned binary property list.

## Script mods

Mirror the script's ROM path under `mods/`. For example, the law program
goes at `mods/battle/low/low000.sbn` and the special battle formula program
at `mods/battle/calc/sp_calc.sbn`. Use
[`scriptvm.py dis` and `asm`](../formats/scriptvm.md) to edit and rebuild
the script. The replacement can have a different file size.

The command-line build looks for `mods/` in its working directory. The Mac
app looks under `~/Library/Application Support/FFTA2/Native/mods/` (or
`$FFTA2_PREFS_DIR/mods/` when set). Pass `--mods DIR` to use another folder.

```sh
build/native/ffta2-native --rom baserom.nds --mods build/my-mods
```

For a script listed as `btscr:N`, use
`event/rom/btscr_all.pak/NNN.sbn` under the mods folder, with the decimal
entry number padded to three digits. Missing files and files with invalid
SBN headers fall back to the ROM. Restart the game after changing a mod.

## Build rules

- The matching build is untouched. `src/<module>/` is never edited for the
  port; native files never go into `delinks.txt`; `configure.py && ninja`
  still produces SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- The port's own code lives in `port/` (runtime, renderer, sound,
  host) and `tools/native/` (the build-time rewriter and its tests).
  Generated C lives in `build/native/`, never in git.
- No game data in git. The port reads the user's ROM (SHA-1 checked, as
  `tools/extract_assets.py` does).
- Code copied from khdays-port keeps its MIT notice
  (`port/THIRD_PARTY.md` lists every copied file and its origin
  commit).
- Docs here cite symbols and khdays-port paths, not `src/...:line`
  (`tools/citecheck.py` does not check `docs/native/`, and `src/` keeps
  moving under source-quality passes).

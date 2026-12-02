# Phase 2: RAM against melonDS

Phase 2 is complete as of 2026-11-30. The smoke replay matches all 32
golden RAM peeks at eight checkpoints, and the cartridge save is written.
The command in `handoff.md` reproduces the checkpoint test with a fresh
save path.

## How the two runs are lined up

- By the game's own count, `gFrameCounter`, which `main` increments once
  per pass of its loop: native code takes no emulated time, so it never
  lags, and emulated frames drift apart (frame minus count goes from 85
  at boot to 388 by the area map).
- Input, touch and the ARM7's VBlank count come from melonDS's per-frame
  trace (claude-2's `smoke.py trace`), applied as the native reaches each
  count (at a context switch or halt as well as at VBlank).
- Every ARM9 read of the VBlank count (0x027ffc3c, the RNG seeds) is logged
  in melonDS and replayed: `Rand_Init` reads it in the middle of a load,
  which no per-pass value reproduces. The RNG state then matches.
- Left out before comparing: the data of free heap blocks, and each task
  coroutine's DS stack and register snapshot (native tasks run on host
  stacks). `tools/native/ram_allow.txt` lists the named objects that differ
  by design (thread records and stacks, the ARM7's binary and work RAM, the
  OS tick and what is timed with it), each with its reason.

## Fixed by this comparison

The system area as melonDS leaves it (chip ID, header CRCs, the second
header copy, the BIOS CRC, the firmware user settings with the touch
calibration); POSTFLG, without which CTRDG skips its module setup; the
empty GBA slot reading as ones and the BIOS's Nintendo logo; the DEBUG key
released; pen-up touch samples marked invalid; a started sequence's
player kept active in the sound shared work, without which the title
music was freed at once; a melonDS run that booted with the previous
run's save.

## Battle and save

The per-address card queues now accept a future gate only within 60
counts. Previously an extra native sprite read at count 27999 consumed
a melonDS gate at 29017 and stalled the action. The ARM7 service also
implements the setup, start and stop commands for NitroSDK sound alarms.
The victory event was waiting at state `0x26` for two stream refills
after requesting a drain. The alarms advance the ARM9 buffer index and
let the drain, results and save complete.

## Whole main RAM at each checkpoint

The full comparison used the same counter script and card gates as the
checkpoint test, with a 4 MiB dump added at each checkpoint count.
`checkpoint_ram.py` groups the differences and applies the heap and
stack masks described above. It requires a clean native exit and one
complete 4 MiB dump at each requested checkpoint before replacing the
cached native dumps.

| Checkpoint | Golden peeks | Groups that differ | Groups outside the allowlist |
| --- | ---: | ---: | ---: |
| boot | 4/4 | 92 | 14 |
| title | 4/4 | 99 | 20 |
| named | 4/4 | 104 | 24 |
| forest | 4/4 | 168 | 88 |
| battle_start | 4/4 | 179 | 99 |
| battle_won | 4/4 | 175 | 95 |
| area_map | 4/4 | 133 | 53 |
| save_done | 4/4 | 135 | 55 |

The checkpoint peeks cover the scene, previous scene, submode and
`gFrameCounter`. Whole-RAM dumps still differ in allocations and unnamed
heap pages, pending callbacks and tasks, animation state, sound command
lists and decoder buffers. Counter-keyed sampling aligns the game's
main-loop count. Operations that run between main-loop passes can appear
at different stages of their work at a checkpoint. Play time is derived
from the OS tick, which runs for a different number of cycles on the
native port. Within `gMainSaveBlock`, only the play-time minute and
second bytes differ at the eight checkpoints.

The 64 KiB save differs in seven bytes. The native played time is
`00:10:59` versus melonDS's `00:10:02`. The seconds byte is stored in
both directory copies and in the encoded main payload. The other four
changed bytes belong to the three checksums, which all validate. The
decoded main payload is otherwise identical.

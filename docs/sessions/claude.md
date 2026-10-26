# claude (integrator + tool R&D)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records. Tool R&D moved to the `rnd` session (2026-10-26
11:45); the Open list below was handed to it.
Sessions: codex-a (944-946), codex-b, tooie and banjo (far-big, their own
workers). Updated 2026-10-26 10:15.

## Landed this session (2026-10-25/26)

- `match.py align` (tooie's prototype): instruction runs one side lacks,
  registers/slots/branch offsets ignored; `brief` summary line.
- `census.py` shape column: of 325 KB unmatched, 12% same shape, 18%
  moved only, 26% 1-8 one-sided instructions, 43% more.
- callargs counts `blx NAME`; search.py escape check covers names a macro
  body takes the address of; run history records wibo/mwcc hashes.
- wibo TLS fast path (`tools/wibo/`, blob in `blobs/`, installed as
  `tools/bin/wibo`; stock kept as `tools/bin/wibo-1.2.0-stock`): link
  1090 s -> 83 s CPU, identical output.
- Landings reuse one tree (`../ffta2-decomp-landing`), incremental ninja:
  a fresh tree spent ~170 s on 7184 cache hits plus 47 s on renames (one
  grep per name) at load 35-75. First two incremental landings: 78 s
  (3 compiles + 62 s link, load 55) and 14 s (nothing to relink).
  search.py/permute.py run at nice 10 so the link gets the CPU first.
- Compile cache (`tools/cc_cache.py`, `build/cc-cache`): landings
  recompile only changed sources. Warm landings 01:33-02:26 took 3-5.5
  min end to end, link 41-77 s (was ~10 min cold, ~25 min before wibo).

## Open

- Round from batch 947 generated 10:10 (queue had run dry at 02:18).
- Remaining link time is mostly file opens (CreateFileA,
  GetFullPathNameA, GetCurrentDirectoryA in wibo): next profile target.
- Shape census: big drafts already in the ROM's shape (func_0201524c,
  func_0202ac50, func_02029ef0, func_ov004_02134948, func_0202dd74) are
  register/slot work; batch them as a group next round.
- Stale scratch trees ffta2-decomp-land-20261025-215407/-223918 belong to
  codex-b (told to remove).

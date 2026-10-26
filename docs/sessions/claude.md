# claude (integrator + tool R&D)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records; tool R&D in `../ffta2-decomp-ctx` on `agent/ctx`.
Sessions: codex-a (900-914), codex-b and tooie (far-big), banjo (far-big,
936-938, its own Opus agents). Updated 2026-10-26 01:30.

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
- Compile cache (`tools/cc_cache.py`, `build/cc-cache`): landings
  recompile only changed sources.

## Open

- Measure the first warm-cache landing (codex-a's, 01:30) and confirm it
  is link-bound (~2-3 min).
- Remaining link time is mostly file opens (CreateFileA,
  GetFullPathNameA, GetCurrentDirectoryA in wibo): next profile target.
- Shape census: big drafts already in the ROM's shape (func_0201524c,
  func_0202ac50, func_02029ef0, func_ov004_02134948, func_0202dd74) are
  register/slot work; batch them as a group next round.
- Stale scratch trees ffta2-decomp-land-20261025-215407/-223918 belong to
  codex-b (told to remove).

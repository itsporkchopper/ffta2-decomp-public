# efxvm3: EFX sequence descriptors and the bound 0x610 slot

Branch agent/efxvm3 (worktree ffta2-decomp-worktrees.noindex/efxvm3). Docs
and tools only; no src/ or config/ edits.

State (2026-11-28):
- docs/formats/efx.md specifies the 0x600 sequence descriptor (body + 4):
  command indices (initial, timed, completion, attachment, selectors), their
  ticks, the completion gate, flags, each with its reader.
- The bound-path 0x610 slot is settled statically: 0x24 + 4 * entry limit
  bytes (Efx_ParseResource.c:173-176), so BindCommandDescriptor's zeroing of
  the entry table stays inside the slot; every ROM 0x610 chunk (0x20 bytes)
  fits its slot. No player run was needed.
- tools/ffta2efx.py decodes descriptors (`records ID`), and `check` fails on
  bad command indices, descriptor/header index mismatch, more than 16
  transform ids or a 0x610 chunk longer than its bound slot; 0 failures.

Evidence: `python3 tools/ffta2efx.py check`; scratch build/efxvm3_*.

Open:
- Descriptor +0x28 (non-zero in 5) and +0x16 bits 2-3: no reader found.

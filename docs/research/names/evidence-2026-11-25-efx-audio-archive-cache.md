# EFX audio archive cache boundary

`gEfxAudioArchiveCache` identifies four 72-byte cache records at `0x02128a3c`. The anonymous BSS boundary at `0x02128b5c` leaves the following four bytes unclassified. All five current reference functions match after the naming change.

The former research hold remains in [the earlier EFX report](evidence-2026-11-24-efx-item-info.md). The installed dsd now exports sizes of 288 and four bytes in the same BSS reservation. The independent object check also preserved every initialized section byte and all 710 normalized relocations.

## Independent review

# GO: exact guarded EFX cache split and rename

Approve the exact table `data_02128a3c -> gEfxAudioArchiveCache`, paired with the single anonymous BSS boundary at `0x02128b5c`, using only the explicit-root writer pinned below. This is authorization for Root application and its remaining integration checks; no final link or original-ROM pass is claimed here.

The earlier destination blocker is closed: the new CLI requires `--root`, resolves it strictly, and refuses every root except the actual NAMING worktree before calling projection or application. The original shared-build-derived writer must not be used. Independent AST comparison confirms digest/preflight/project/apply functions are identical; the new root selection/guard is the bounded change. Root's negative main `--apply` exited1 before mutation and its NAMING dry run reproduced the exact before/after hashes. Their additive precision receipt preserves the actual chronology.

Independent stdlib parsing of both real dsd ELF files confirms the entire NOBITS tuple `[8,3,0,71828,1]` is unchanged; the cache changes only size292→288; the new anonymous symbol has size4 at the correct offset. All1,657 other named symbols in that object, all710 normalized relocation records, every PROGBITS byte and nonmetadata section property are identical. This is stronger than merely re-reading the root summary's368 unchanged BSS symbols. The actual installed dsd binary hash/version is pinned by the real fixture; no dsd/compiler/native replay was performed by this review.

The original ownership proof remains four0x48 records, five exact-base loads and no tail target. The checked boundary separates the four unclassified bytes without declaring their gameplay role, padding status or independent logical object. Existing successor address and the complete BSS reservation remain intact. The retained asmsrc lookup checks now attribute all four tail addresses to the anonymous BSS start. A label-only marker would not provide that guarantee. Automatic match.Sym.size remains0; generalized bounds support is not implied.

Root scratch guards refuse stale table bytes, duplicate/repeated insertion, a new tail relocation and changed physical file cuts. The synthetic recorded tail load emits `.word data_02128b5c + 0x1`, while an unrelocated word stays raw. Its initial synthetic class-lookup error is preserved and was corrected without replaying the successful writer/DSD/native fixtures.

Apply only while the exact pinned production inputs remain frozen. Then verify the full production projection, actual renamed-source/native checks, append-only registry/canonical acceptance, final linked addresses/exports and original-ROM SHA-1 gate. Preserve the old research drop/lead/table and the four unknown bytes. There is no existing canonical cache drop, so no canonical exception is introduced. Other candidate inventory entries are follow-up leads only, including the X scalar's separate real canonical-drop obligation.

## Accepted name

```tsv
data	data_02128a3c	gEfxAudioArchiveCache	fix	Four complete 0x48-byte records occupy 0x120 bytes at 0x02128a3c. Clear, init, reset, retain, release and release-all use that cache. The checked boundary at 0x02128b5c excludes the following four unclassified bytes without changing allocation or references.
```

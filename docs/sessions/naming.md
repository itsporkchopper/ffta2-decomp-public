# Naming campaign

Goal: meaningful names for all functions/globals/parameters/locals/fields.
No push authorized or performed. Branch: agent/naming.
Main 3ad971ca contains five successful naming landings.
ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001 remains invariant.

Landed: 720 symbol renames and 570 scoped bindings; all selftests,
independent reviews and full ROM gates pass. Cleared stale asm_ref each time.

Landing 6 is committed and ready for its gate:
- 180 symbols: render60, VM/event02 60, SDK03 60.
- 230 scoped bindings across25 render files; all25 functions MATCH.
- Both Python3.9 selftests PASS; independent review6 PASS.
- Sidecar SpriteAnim_ReleaseLayer.c.key received exact namespace updates.
- Evidence corrected: callers fill4 equal colors; sink emits1 COLOR perquad.
- Commits4b337232 tools and56fdee16 source/config.
- Current tree:900 symbol renames,800 scoped;1207 non-placeholder symbols.
- Anonymous remaining:6609 functions,1423 data,702 BSS,4 labels.
- Persistent verified TSV has958 decisions,900 accepted;58 unsupported
  decisions retain concrete leads. Original458 proposals all reviewed.

Ready but NOT APPLIED:
- sound_extra_01:60 names (44 functions,16 globals), RIFF/IMA/resource proof.
- sdk_state_01:56 BSS names, exact grouped extent and interior-alias proof.
  Important: thread-info/idle/launcher/stack group and arena boundary aliases;
  FS archive state includes currentDir, not merely list head.

Artifacts: build/research/names/naming-pass1/ contains all inputs,outputs,
patches,hashes,audits,reviews,evidence and unresolved leads.
Tracked evidence: docs/research/names/verified-2026-11-23.tsv and companions.
Next: gate landing6; prepare sound scoped patch before sound globals;
review/apply SDK state names plus sound, and continue beyond these batches.
Keep types/layout/order/controlflow unchanged. Other sessions remain paused.

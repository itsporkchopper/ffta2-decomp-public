# Naming campaign

Symbol naming is complete: 10328/10328 named (2026-11-28, landing 198).
Integrator worktree is agent/naming. Scratch tables live under
build/research/names/final/ (gitignored); durable verdicts are under
docs/research/names/.

Final batch (217 symbols, docs/research/names/final_*_2026-11-28.tsv):
- 36 referenced symbols: four read-only proposers plus one verifier
  (33 keep, 3 fix). The user approved behaviour names where game
  meaning is unproven.
- 181 spans that no relocation targets: classified by
  final_spans_2026-11-28.tsv. An alias.scan_base pass over every ARM
  function (walk limit 2) found no fixed-offset access, apart from 5
  real accesses that were named semantically and 1 false positive.
  Naming: <Owner>UnreferencedStorage / UnreferencedData, because
  register-indexed reads, walked pointers and bulk copies through an
  earlier base are not excluded (25 .rodata gaps first named Padding
  sit beside indexed tables and were renamed; only data_0211aa05 kept
  Padding: no nearby base is indexed, walked or passed to a call) (the verifier found one such case,
  data_02132c9a, inside the SubResPos copy to gItemInfoViewLayoutPrefix).

Next: scoped bindings with rebind.py (names.py status --bindings). Replace
an Unreferenced name when later work finds the code that reaches the
span. Procedure for maps: rebind.py check, then apply in this worktree,
selftest (check its exit status), land.sh gate without pushing.

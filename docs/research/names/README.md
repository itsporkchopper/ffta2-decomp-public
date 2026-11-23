# Proposed names (2026-11-23)

Proposals only: nothing here has been applied to `config/` or `src/`.
Four agents read matched sources, ROM disassembly and reference counts
for about fifteen minutes each and wrote one row per symbol:

    kind  symbol  proposed_name  confidence (high|medium|low)  evidence

- `A_sdk.tsv`: main 0x02000000-0x0201d9d0 (NitroSDK, MSL, runtime).
- `B_main_low.tsv`: main game code 0x0201d9d0-0x02090000.
- `C_main_high.tsv`: main game code from 0x02090000, and itcm.
- `D_overlays.tsv`: what each overlay is, then names inside them.

Coverage is the most-referenced symbols of each slice, not the whole
slice. Low rows are mechanical names where the game meaning is not
established. SDK names in A and the WM/WH names in D's ov013 rows come
from the agents' recall of the NitroSDK API checked against the code,
not from a reference in the repo. Before applying a name, reread its
evidence; apply through `tools/renames.txt` and the gated build.

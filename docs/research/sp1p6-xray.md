# Guarded sp1p6 allocation diagnostics

For a stuck function, compare actual stock compiler versions before adding
an override. Existing examples include func_0206e8f8 (sp1p6), func_01ff8300
(sp1p5 or older), and SDK func_0201149c (sp1p2). Overrides belong in
tools/compiler_overrides.txt only after strict MATCH under that version
and failure under the default; registration still uses match.py add.

The sp1p6 xray profile is a temporary sp1p5 observer with a validated
read/write liveness guard. Every observation must reproduce actual stock
sp1p6 native payloads and relocation targets before exposing a trace.
It supplies bounded diagnostics, not a claim about original sp1p6 internals.
Unsupported inputs fail rather than falling back to an unverified graph.

```
MWCC=2.0/sp1p6 python3 tools/xray.py FUNC
MWCC=2.0/sp1p6 python3 tools/search.py FUNC --modes xray --time 120 -j 2 --no-history
MWCC=2.0/sp1p6 python3 tools/match.py check FUNC CANDIDATE.c
MWCC=2.0/sp1p5 python3 tools/match.py check FUNC CANDIDATE.c
```

For func_0202d250, unchanged source scored 7 under sp1p5 and 15 under
sp1p6; its sp1p6 pragma sweep found no gain. Guarded xray then found two
uninitialized s32 declaration moves in 18 candidates: w4 before w0,
w2 before w3. Actual sp1p6 strictly matched all 0x324 bytes and relocations;
sp1p5 still differed by seven. The full ROM SHA-1 gate passed after landing.

The causal guard can restore node flag 0x80 and change spill costs for a
value held across a call. Prioritize measured cost/protection changes that
alter forced picks or colors. LastUse marker changes alone are weak evidence:
many neutral controls changed markers while retaining costs and allocation.
Compare aligned function/class/spill-round graphs and require the allocator
simulation to reproduce observed push order and colors before using a hint.

The reviewed 59-source census and source evidence are in
build/reports/sp6_guard_census_reviewed_20261117 and build/reports/guard_1096.
The observer is never used as matching or registration authority.

# Guarded sp1p6 allocation diagnostics

The remaining C drafts need allocation evidence for mwccarm 2.0/sp1p6.
The existing observer instruments sp1p5. A validated 11-byte write-kill
predicate backport makes that observer reproduce two known sp1p6 matches
and twelve neutral fixtures. This does not establish universal compiler
or internal-graph equivalence.

Accept only the existing sp1p5 profile and a new `p5-rwguard-for-sp6`
profile. Keep sp1p5 behavior and its cache unchanged. Build the guarded
observer afresh in a temporary directory for each run: no persistent new
binary, trace, or proof cache. Pin both stock executable hashes; verify the
guard window, hook targets/counts, and non-overlap. Copy DLLs into the private
directory. Never alter a stock compiler or use an observer for registration.

For each sp1p6 request, run the actual guarded observer and actual stock
sp1p6 on the same source using matching flags. Before exposing a trace or
`run.obj`, require equality of allocated ELF payloads and native relocations
(including target and addend), and an unambiguous requested function/mode.
Ignore debug sections. Reject unsupported native sections/relocations,
malformed ELF, missing output, incomplete trace, or input changes. A debug
observation must itself pass against stock matching flags.

Bind proof to source/path, recursively resolved literal includes, include
order, flags, stock executables/DLLs, wibo, hook/parser source, and effective
environment. Reject computed or unresolved includes. Snapshot before and
after compilation; retain only hashes of environment values. Proof is
in-memory, reset before every run, and published only after every gate.
Report the bounded provenance explicitly. On failure expose no stale object,
proof, or fallback graph. Stock sp1p6 remains the sole matching authority.

Enable the existing search xray mode for this explicitly supported profile.
Keep stock evaluation and acceptance unchanged. Add deterministic unit tests
for guard safety, native relocation/payload parity, identity changes,
failure cleanup, and profile selection; add opt-in native tests for both
registered positives, neutral/debug observations, and real search plumbing.
Run Python 3.9 selftests, then obtain an independent whole-branch review.

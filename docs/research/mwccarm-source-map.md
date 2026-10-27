# Compiler filename references and the private symbol map

The canonical local-only `../mwccarm-decomp/symbols.tsv` now has1,175 function
rows. It preserves all five prior fields for the original127 rows and adds
filename-reference, diagnostic-reference and confidence columns. A filename
reference does not establish the containing function's compilation unit;
headers and shared/inlined code make that distinction necessary.

## Correcting the historical147 inventory

The old147 count describes NUL-terminated `.c` string occurrences, representing
143 unique names. Duplicate names include `IroPointerAnalysisADTs.c`,
`CPrepLexer.c` and `IroUtil.c`. All147 occurrences are explicitly accounted for.

The stronger inventory contains163 occurrences/157 candidate names, including
`.cpp`, `.cp`, headers and the actual `PeepholePatterns.c` pointer. That pointer
is one byte inside `?PeepholePatterns.c`; the cached call uses the container+1.

| Classification | Unique names |
| --- | ---: |
| Filename arguments to recognized diagnostic routines | 151 |
| Weaker filename argument (`Arguments.c`) | 1 |
| TEXT-fourcc/extension-table byte artifacts (`TXET.*`) | 4 |
| Header with data-only references (`fenv.h`) | 1 |

The four TXET names join adjacent fields of a13-record extension table; they
are not source filenames. `fenv.h` has11 data pointers and no established
code/cached filename-call reference. Its ownership and full data-table use
remain unresolved; the audit does not call it unused.

## What the map establishes

Primary and independent audit agree on all1,833 cached filename-reference
identities and all1,880 relocation-backed decoded filename PUSH sites. The
cached calls identify1,064 functions:16 previously indexed and1,048 additions.
Their evidence retains function identity, line, callee, argument position and
pointer expression. Recognized diagnostic argument positions are checked;
other filename arguments retain weaker confidence.

There are47 more raw PUSH sites than cached filename-call occurrences across
14 names. This aggregate difference is not a count of missing functions. Raw
sites receive no nearest-function assignment. A concrete trap is callback
0x588930: it contains a Peephole filename assertion at0x588a8c, but its body is
missing from the cache. Assigning the previous cached header0x587ee0 would be
wrong. Registration and assembly evidence establish this counterexample.

The current cache has6,462 export entries and6,461 successful bodies; one failed
entry contributes no filename proposal. Its input hash is recorded with the
map. Missing callback bodies and reference evidence remain explicit limitations.

## Reproduction and validation

The primary helper never writes the canonical TSV. Root applied its reviewed
proposal, retaining prior names, runtime confidence and source references.
Independent parent regeneration before merging was byte-identical to the
frozen proposal. Generation after merging proposes zero new rows. Six primary
and eight independent audit tests pass under Python3.9.

Private artifacts:

- `tools/source_map.py`, `notes/assert-source-map.md` and its candidate JSON/TSV.
- `tests/assert-file-audit/`, `notes/assert-file-audit.md` and inventory JSON.
- `evidence/source-map-parent-verification.json`, including before/after hashes.

```sh
rg -F 'Coloring.c' ../mwccarm-decomp/symbols.tsv
```

The private notes supply deterministic regeneration commands and the frozen
pre-merge canonical revision. This covers the stated lowercase extensions,
non-executable PE data, explicit cached bodies and pinned disassembly/
relocations; it does not reconstruct source ownership for the whole binary.

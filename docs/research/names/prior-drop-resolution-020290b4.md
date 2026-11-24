# Historical lookup naming resolution

The original dropped proposal for `func_020290b4` is preserved at canonical ledger row 433. Its exact missing proof was:

> Compound-key lookup is clear but graphical-runtime node domain is unproven; trace node constructors and binary resource at node+0xe0.

New primary evidence closes that gap. The separately held `EfxTransform_Find` proposal has explicit independent approval. Application must retain the old drop byte-for-byte and append one acceptance, keeping accepted-old identifiers unique. The companion JSON pins both rows, the original ledger and independent evidence hashes.

# Separately held historical lookup resolution

Proposal: `func_020290b4` -> `EfxTransform_Find`. This is outside the ordinary 39-row Sound04 input and requires independent semantic approval. No ledger or production mutation has been made.

The preserved old canonical decision is exactly:

```
func	func_020290b4		drop	Compound-key lookup is clear but graphical-runtime node domain is unproven; trace node constructors and binary resource at node+0xe0.
```

Original row line: 433. Exact line SHA-256: `4baed780a4a020d87ff8dafdab5c3f8b88832c8d3525f6b357cd00f911cf9ca6`. Complete old ledger snapshot SHA-256: `0c2499c7384952a376e3e654cce86e5ae1d49a9e82b6f3aced383c422ca45172`. Initial baseline ledger SHA-256: `0c2499c7384952a376e3e654cce86e5ae1d49a9e82b6f3aced383c422ca45172`. The original bytes are in `_historical_drop_row.tsv` and `_historical_ledger_snapshot.tsv`. The old row remains a drop; a later acceptance must append a new decision and preserve this one.

The original gap was the domain of the looked-up graphical runtime record and the resource at its +0xe0 field. The lookup comparisons alone were insufficient. The new producer/consumer chain is:

1. `Efx_CreateResourceGroup` binds resource state to group +0x220. `func_02028db8` allocates 32 pointer slots. `Efx_ParseResource` and its real command parser process EFX resource 0x700 through `func_02028f60` copy and `func_02028fe8` bind. Both populate this table and relocate its curves. `func_02028eac` stores resource index +0x9c and kind +0x9e.
2. `func_02029174` reads that resource table, allocates a kind-specific runtime record, installs the resource at +0xe0, and binds key +0xf4, context +0xf6 and prev/next +0xe4/+0xe8. Its instance list is the +0x38 head/tail pair established by `Efx_CreateInstance`.
3. `func_020286b0` evaluates the actual position/rotation/scale curves. `func_02028874` builds matrix0 and matrix1, scales one and writes their translations. This establishes the returned record's transform role through actual field operations, independently of neighboring symbols or guessed categories.
4. `func_0203a254` looks up command key/resource ID and creates that same transform when absent. `func_02030e0c` and `func_0202c0e8` pass the returned pointer directly to `Mtx_SetCurrent` and `Mtx_TransformPoint`. These current registered overlay000 matrix implementations are frozen too.
5. The lookup's exact ROM body reads +0xf4, follows +0xe8, loads the descriptor +0xe0, reads its resource index +0x9c, compares both input values and returns the matching record. It does not allocate, own the descriptor, select an audio player, or return a standalone child node.

All these sources are preserved in the same immutable 131-source set. Lookup source SHA-256: `c7670486eec15ee1260145f1b3d206ac015c82cdd8aa1e8f2d29aa0314ce4745`. Registered ROM interval is `0x020290b4..0x020290fc`; body SHA-256 `d21062df69c1e438918c800979c314c4a3af84b4005e49029b088f112db647e1`. The separate validation records seven exact lookup instruction words and six actual caller branch targets; the complete lookup, command-startup, constructor, parser and matrix-consumer disassemblies are in `_abi_disasm.txt` and `_disasm.txt`. These prove the original missing relationship at +0xe0 instead of assuming it from a key-comparison pattern.

The new name says only that it finds the current runtime transform by the original key/resource comparisons. Exact comparison widths, pointer truncation at some callers, missing context filtering, partial views, all signatures and hidden physical arguments remain unchanged. No additional field rename or layout claim is part of this proposal.

No accepted registry/canonical/queued row currently owns this old ID or final name. The final name is included in the full projected casefold namespace audit so an approved separate acceptance can compose safely with the ordinary39 proposals and Game06. Independent review should explicitly confirm this chain closes the old domain gap before any new acceptance is appended.

Checkpoint 21 compatibility: the actual current 2475-row ledger equals the preserved 2425-row ledger plus the exact 50 Game06 rows. The historical drop line and old snapshot bytes remain unchanged, and this resolution remains outside the ordinary 39-row input. All 131 supporting source/header snapshots still equal actual current bytes.

## Independent approval

# Held historical resolution: independent PASS

Explicitly approve the separately held proposal `func_020290b4 -> EfxTransform_Find`, resolution TSV SHA256 `dd0f8619c440571bbab64e65f9f2e07d2947c1cead9865d7ac42f03ba178eebc`. This is a strengthened-evidence resolution of a previous drop, not an ordinary fresh proposal or an overwritten historical decision. It remains separate from Sound04's39-row TSV.

The original line433 is preserved exactly, including trailing newline:

```
func	func_020290b4		drop	Compound-key lookup is clear but graphical-runtime node domain is unproven; trace node constructors and binary resource at node+0xe0.
```

Its raw file SHA256 is `4baed780a4a020d87ff8dafdab5c3f8b88832c8d3525f6b357cd00f911cf9ca6`. Complete original ledger snapshot SHA256 is `0c2499c7384952a376e3e654cce86e5ae1d49a9e82b6f3aced383c422ca45172`. These bytes remain unchanged. Current ledger equals that2425-row snapshot plus the exact50 Game06 rows,2475 total. There is currently zero accepted decision for this old ID; the proposed final identifier is unowned. Historical acceptance must append exactly one new accepted decision while retaining the old drop and its reason. This review does not edit the ledger or apply the rename.

The prior domain gap is now closed by independent producer and consumer proof:

1. `Efx_CreateResourceGroup` binds the actual group+0x220 resource table; `02028db8` creates32 pointer slots. `Efx_ParseResource`'s EFX0x700 copy and packed-block bind routes reach `02028f60/02028fe8`. The same allocator/table record uses index+0x9c and raw kind+0x9e.
2. `02029174` reads that table and kind and constructs the linked runtime record. Fresh ARM asserts its table load and selector, key store at `02029258` (`STRH` to+0xf4), context store at `0202925c` (`STRB` to+0xf6), descriptor store at `02029264` to+0xe0, and prev/next fields. No role is assigned merely from neighboring addresses.
3. `020286b0` evaluates the actual position/rotation/scale curves and `02028874` builds the two transform matrices. The instance's+0x38 list head/tail is established by its constructor and runtime lifecycle, independently of the lookup comparison pattern.
4. `0203a254` looks up key/resource pairs and invokes this exact constructor when absent. Direct consumers in `02030e0c` and `0202c0e8` pass the returned record to the registered overlay000 `Mtx_SetCurrent` and then transform points; the actual setter copies0x40 matrix bytes. Original caller BL targets and the actual overlay000 image/registration are verified. The independent audit decodes all15 configured incoming lookup calls, beyond the author's selected call examples.
5. Full original lookup interval `[0x020290b4,0x020290fc)` hashes to `d21062df69c1e438918c800979c314c4a3af84b4005e49029b088f112db647e1`. It obtains the list through the literal0x02128b60, loads the runtime16-bit key+0xf4, saves next+0xe8, conditionally loads descriptor+0xe0 and its16-bit resource index+0x9c, compares to the full incomingr0/r1 values and returns the matching runtime pointer or zero. No context comparison, allocation, audio-player identity or standalone child ownership is implied.

Some callers deliberately truncate pointer-derived keys; others use compound serial keys. All widths, C declaration mismatches, omitted/extra physical operands and missing context filtering are retained. `EfxTransform_Find` describes the established runtime record and lookup operation without inventing additional search guarantees.

All supporting sources occur in the unchanged131-source set. The exact raw old row is the only canonical-history overlap permitted by the independent namespace audit; there are zero accepted-old, registry, queued-name or portable source/object collisions. The full ordinary+held projection is unique. Both fresh Python3.14.4/3.9.6 audits pass identically except dynamic runtime provenance. Root reports current main/naming `ec33fe60` and gate21 original-ROM SHA PASS; no next-checkpoint source edit is assumed. No reviewer production, Git or build action occurred.

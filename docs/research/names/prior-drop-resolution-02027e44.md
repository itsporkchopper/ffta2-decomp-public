# Script10 prior-drop resolution: EFX release dispatcher

This is a separately reviewed proposed supersession. The old canonical decision is preserved as history, and this record does not edit the canonical ledger.

Exact prior row from `docs/research/names/verified-2026-11-23.tsv:249`:

```tsv
func	func_02027e44		drop	Dispatch releases one of three handle classes but entity remains unproven; trace02024344/020276fc and loader resource paths.
```

Proposed replacement decision: `func_02027e44 -> Efx_RequestHandleRelease`, `fix`.

The old evidence established only dispatch/release mechanics. Stronger primary evidence now establishes the entity: the actual file-path switch resolves effect/common, event, magic, map_common and titleloop `.efx` files; parser020304dc recognizes original ROM strings EFX0010, EFX0009 and EFX0008; all three tagged classes connect those bytes to resource groups, runtime instances and corresponding teardown paths.

## tag1 chain

- 02025448:actual EFX file size/path +async request
- 020254d4:create type1 group and parse loaded buffer with020304dc
- 020250f4:validate16-slot handle and start bound EFX instance sequence
- 02024344->02025764:state-dependent teardown; recycle only if release protocol returns1

## tag2 chain

- 02021af4:read effect/common/c_all.efx
- 020278d8:type2 resource group
- 020304dc:parse actual EFX header/chunks
- 02021668:create typed instance bound to type2 resource group
- 020219fc->020276fc->02027768:release instance and compact32-entry handle table

## tag3 chain

- 020238c0:load kind2 effect/map_common/a%03u.efx
- 02023938:create type3 group and parse loaded EFX buffer
- 02023424:create type3 instance bound to parsed group
- 0202336c->020239fc:state-dependent teardown and deferred8-entry table compaction

The actual dispatcher decodes the high nibble but preserves the original handle in r0 into2532c/219fc/237f0. The type1/type3 forwarding entries preserve that incoming handle into their real release implementations, even where the matched C draft omits a parameter. Original ARM is saved in `script_extra_10_disasm.txt`.

The proposed name says **RequestHandleRelease**: type1/type3 release logic depends on current asynchronous load/runtime state and does not always unlink/recycle immediately. Source25764 changes pending state2 to4 if completion is not yet available, and2336c compacts only when239fc permits. No unconditional destruction, wait, cancellation timing, gameplay category or selector meaning is implied.

Only this old dropped identifier is proposed for resolution in Script10. The parent should append a reviewed resolution/supersession record and retain the original drop history. Other canonical drops remain excluded.

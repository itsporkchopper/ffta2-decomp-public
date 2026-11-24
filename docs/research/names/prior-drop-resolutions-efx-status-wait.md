# Script11 separately reviewed prior-drop resolutions

Both exact older decisions are preserved below. No canonical ledger is edited by this investigation; parent records reviewed supersession separately.

## func_02027de8 -> Efx_GetHandleStatus

From `docs/research/names/verified-2026-11-23.tsv:248`:

```tsv
func	func_02027de8		drop	Dispatch result is lifecycle state but handle entity remains unproven; trace resource constructors0202443c/02023424 and their file loaders.
```

- Script10 actual EFX headers0010/0009/0008 and all three loader/group/instance ownership chains establish handle entity.
- Original handle status dispatch preserves full incoming handle and has explicit0xffffffff DualScreen3D adapter.
- Pool/map status2 corresponds imported resource ready for instance construction; actual callers request resource,wait,then invoke instance factory.
- Completion is separate:original instance update marks terminal state3 or class entry7,reported as5; absence/invalid status0 also completes predicates.
- DualScreen adapter:magic resource bridge sets status2 before start; task launch sets3; actual task finishes display/resource restoration before storing5.

## func_020496cc -> Efx_WaitForHandleReadyOrAbsent

From `docs/research/names/verified-2026-11-23.tsv:378`:

```tsv
func	func_020496cc		drop	Waits for handle state0/2 but the handle entity remains unproven; classify02027de8 constructors before naming this wait.
```

- Script10 actual EFX headers0010/0009/0008 and all three loader/group/instance ownership chains establish handle entity.
- Original handle status dispatch preserves full incoming handle and has explicit0xffffffff DualScreen3D adapter.
- Pool/map status2 corresponds imported resource ready for instance construction; actual callers request resource,wait,then invoke instance factory.
- Completion is separate:original instance update marks terminal state3 or class entry7,reported as5; absence/invalid status0 also completes predicates.
- DualScreen adapter:magic resource bridge sets status2 before start; task launch sets3; actual task finishes display/resource restoration before storing5.

## Readiness, completion and the alternate backend are distinct

The ready predicate accepts handle0 immediately or raw status0/2. The separate finished predicate accepts handle0 or status0/5. Both wait wrappers perform an unconditional first yield before testing; neither returns a success/error code. Readiness does not mean effect completion, and completion does not promise every resource has been freed.

The original status dispatcher special-cases0xffffffff before high-nibble class dispatch. That sentinel is produced by the magic-resource wrapper for its exact13-ID range and routes through the real dual-screen backend status. Its2->3->5 updates are independently visible in resource selection,task launch and the end of the actual restoration coroutine. Numeric status/selector values outside these proved protocols remain unlabelled.

Original ARM proves hidden handle forwarding in the predicate despite its no-argument draft call, full handle forwarding in the dispatcher, and each wait callback's exact argument/first-yield behavior. Disassembly is saved in script_extra_11_disasm.txt. The earlier Script10 release-dispatch resolution is a separate already accepted history record; it is not overwritten here.

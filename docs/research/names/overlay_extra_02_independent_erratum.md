# OverlayExtra02: authoritative independent evidence erratum

**Use `overlay_extra_02_reviewed.tsv` and this erratum for acceptance.** The original author package remains historical and byte-exact. This erratum supersedes every affected numeric or default/initial-selection interpretation in the original TSV, evidence, candidate English, ABI contracts, reasoning/generator text and preserved pre-global-addition copies. It changes no name, kind, original `fix` action, row order, source, type, argument, policy or original behavior.

Original TSV SHA256: `bb30d31ac5ecaf7eeed4062230df31433039e4c6c1c5a16b48f7769924739322`.
Reviewed TSV SHA256: `89fd90acf52fb2a23fdb7542fbbe8cfb5ff3d5335939a69c4f00ee3f13b777c8`.
Exactly9 reason columns change; all33 first-four-column tuples and order are identical. `overlay_extra_02_independent_reason_diff.patch` and `_reason_corrections.json` prove that limited change. The original evidence SHA256 remains `5c65175853a4ff78bcd1f091e726c1a170986d925a1af223ba3a7fe87308a7b8`; original final metadata remains `a6aa5090f36e1637dd6a48809274f414051308b81d1caaceea66bd393a8b546f`.

## Exact numeric values

| Historical shorthand | Proven original value and interpretation |
|---|---|
| `200-byte` icon staging allocation/copy | `0x200` bytes =512 bytes, in both allocator and final memcpy operands |
| `80-byte` icon conversion/stride | `0x80` bytes =128 bytes |
| Character-buffer offset `+6000` | `+0x6000` bytes; no new owner/extent claim |
| Glyph tiles beginning `300` | `0x300 + tile*4`, followed by+1/+2/+3; row stride32 remains decimal32 |
| Special bidder `ID20` | Raw ID `0x20` =decimal32; its gameplay subtype remains unknown |
| Quad depth `300` | Decimal300 =`0x12c`, unlike the glyph's `0x300`; raw coordinate/depth units remain unclassified |
| Requested animation `19` in the original prose | `0x19` =decimal25; the updater's other literals remain0 and4 |
| Special input `100`, alongside masks `400/800` | Masks `0x100/0x400/0x800`; the actual bit1/bit2 branches remain1/2 |
| Primary tilemap descriptor offsets `48/70` and transfer kinds `18/1a` | Offsets `0x48/0x70`; transfer kinds `0x18/0x1a` through the actual queue helper |
| Bidder record stride `118` | `0x118` =280 bytes |
| Description IDs `ac44/ac45` | Raw u16 values `0xac44/0xac45`; exactly4 bytes total |

The stored palette-index increment13 is decimal13 (`0x0d`), not `0x13`. Sixteen-by-sixteen dimensions, six bidders/rectangles, four slots, 16 entry markers, eight-byte order records, 12-byte sprite records and the decimal byte counts96/116/20 remain as proven. No blanket numeric reinterpretation is authorized.

The staging quirk is specifically **five*128 =640 possible conversion bytes versus512 allocated/copied bytes**. `0213dc64` requests heap6 size`0x200`, then advances destinations by`0x80` while source loop permits up to five nonzero entries. The actual `02085c0c` conversion with a=0,b=3,w=h=16 makes2x2 tiles and eight4-byte row copies per tile through `02085b60`, covering exactly128 bytes. Final memcpy still copies only`0x200` bytes to buffer+`0x6000`. No allocation enlargement, zero-fill, valid-input-count guarantee, new bounds guard, reachability claim or diagnosis is part of this review.

## Stored comparison-choice index: no inferred default policy

Both `Auction_ShowChoiceMessageWithDescription` and `Auction_ShowChoiceMessage` compare the live `Obj_GetChoiceIndexById` result with `func_02053d0c`'s result. For the actual created message-window kinds0/1, that helper reads the byte at object+`0x31b`; kind2/null paths return0. The matched text setup `020502c0` passes object+`0x274` to `0204d770`. In its text control8 case, argument1 stores the current choice-entry index at embedded+`0xa7`, i.e. object+`0x31b`. Fresh original ARM at`0204d90c` is `STRB r0,[r9,#0xa7]`; getter instructions`02053d3c/44` read`[r0,#0x31b]`.

That is sufficient for **stored marked comparison-choice index**. This review does not establish that it is the initial/default selection, a confirm/cancel answer, a yes/no meaning or any gameplay policy. The two revised TSV reasons use `stored comparison choice index`. All original prose describing `default`, `current/default`, `default-choice restrictions`, or an initial-selection interpretation of that same field is superseded, including replicated per-owner ABI/candidate/script strings. The actual comparison, opposite-index restriction, state codes, description updates, retry loop and return Boolean remain unchanged. Python runtime provenance strings containing the unrelated word `default` are not semantic claims and remain untouched.

The exact affected historical occurrences are indexed in `overlay_extra_02_independent_erratum.json`; none is rewritten. The two additional parser/reset source models are preserved separately under `_independent_support/`, with registration/ROM/source hashes in the proofs. No new function or field name is proposed for them.

## Landed identifier impact: positive audit, no code correction

A separate lexical search covered all7,640 current production source/header files and all140 durable or recursively preserved scoped maps. It found151 actual identifier occurrences containing default/initial,18 distinct identifiers. All five unique matching mapped bindings are unrelated: ItemSelect_CreateWindow.initialState (field and parameter), SDK ROM defaultDmaNo (field and parameter), and the sound defaultSequencePlayer local. ItemSelect's initialState is the actual opaque incoming0x88-byte initialization block copied into parent+0x86 (or cleared), not the message-window comparison byte or a default-selection promise. The other two belong to independent FS/sound objects. Initializer flags, runtime startup APIs and initial-loop labels likewise do not name this comparison marker.

All seven direct func_02053d0c call sites in five files were inspected. None of those files contains a default/initial-named identifier; the producer/getter/reset/setup definitions retain opaque fields. Prior Auction28 scoped maps have **zero** default/initial target bindings. The raw text searches and identifier-column/lexical inventory are preserved in `_independent_production_*` artifacts, with dynamically repeated Python3.14.4/3.9.6 proofs. There is no confirmed already-landed identifier/field affected by this narrowed meaning, no source patch is required, and no deferred corrective code work is being silently left behind. The correction applies to the nine new reason rows and the historical research prose/contracts enumerated above.

## Subsequent exact Curve27 composition

After the baseline review, the coordinator applied only the separately reviewed Curve27/92-binding patch, leaving HEAD923799fd, all global namespaces, registry/history and these33 proposals unchanged. The independent compatibility replay proves exactly27 expected base-to-proposed source hash changes across the7,640-file inventory, zero intersection with the316 OverlayExtra02 models, all67 namespace inputs unchanged and all140 scoped-map hashes unchanged. A fresh complete lexical replay has exactly the same151 default/initial identifier occurrences and the same positive no-production-correction result. Baseline author and independent proof files remain intact; the additive `_independent_curve_compatibility*.json` artifacts record this stage on both runtimes. This is not a source edit by the reviewer.

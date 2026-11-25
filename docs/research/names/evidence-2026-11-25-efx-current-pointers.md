# EFX sequence, command and resource pointers

Six names distinguish the current sequence resource table, runtime sequence and command contexts, and the addresses of three resource group slots. Each pointer occupies four bytes.

The six anonymous boundaries preserve the four bytes following each pointer. The installed dsd preview confirmed that all six allocations stay in the same BSS reservation.

## Independent review

# Six EFX pointer globals: independent conditional GO

Approve the exact six name pairs with mandatory distinct-address anonymous BSS boundaries, using the reviewed TSV and pinned explicit-NAMING-root writer. The only correction is row1's reason: the inline sequence-resource table holds a count and128 descriptor pointers. Frozen originals are preserved; no name, kind, action, order or boundary changes.

The first pointer selects the inline group+0x1c sequence-resource table. The second selects an allocated runtime sequence context with24 command pointers and its resource descriptor. The third selects an allocated0x10-byte runtime command context. Complete initialization, bind/get-or-create/release and restart/start/update consumers support these distinct roles. Taking the address of the sequence-selection global in0203a254 loads its first pointer word and then indexes the pointed sequence array; it does not index the BSS word or its unknown tail. Existing stale-after-free selection behavior is retained.

The other three names explicitly say TableSlot: they store addresses of group+0x220/+0x228/+0x224 pointer fields,whose pointees are the32/128/128-entry transform/element/node resource tables. They are not direct allocated table bases or independent owners. Numeric kinds, packed release branches, slot0 differences and unchecked indexing remain original; no further particle,color,pool or gameplay subtype is claimed.

All48 current complete source copies and brief/log hashes are exact after the disjoint Unit+Clan stage. Independent lexical substitution/inversion verifies every ordinary identifier-only source edit and zero file moves. All77 configured module-qualified loads match original words; the complete21-image aligned scan yields exactly those77 pointer values and no tail reference. Original and current research holds are preserved; none of the six IDs has a canonical drop decision requiring an exception.

All six proposed four-byte boundaries are within the established uncut main BSS segment. The computed inserted-symbol bytes exactly equal the already executed installed dsd preview. Independent parsing of its two raw ELF objects verifies the unchanged NOBITS tuple[8,3,0,71828,1], every PROGBITS byte and all nonmetadata section properties. Each selected symbol changes size8→4 and a new anonymous symbol covers the excluded4 bytes. All other object symbols and normalized relocations remain identical. No runtime BSS values were observed, and no semantic name is assigned to the unknown24 bytes.

The writer requires the explicit isolated NAMING root,checks all current symbol/source/history pins,the physical cut,77 relocation records,exact ordered original/successor rows,absence/uniqueness of six boundaries and the precise dsd-proved output hash;it rereads before atomic replacement. This is a frozen six-row operation,not general bounded-object tooling. Use it before the reviewed six-name rename; preserve every other byte and address. Root owns actual application,postrename native checks,selftests,linked exports/addresses and the original-ROM gate. The current running gate and shared build ownership remain Root's coordination responsibility.

Actual independent retained-artifact process56938 exited0. No new Clang,native,dsd,Git,cache or production commands/writes were performed by this review. The existing dsd session63596/exit0 is reused for identical projected bytes. A single fifth-column wording correction requires no compiler or dsd replay.

## Accepted symbols

```tsv
data	data_02128f34	gEfxCurrentSequenceResourceTable	fix	Current pointer to the inline count plus128 sequence-resource descriptor pointers at resource-group+0x1c;distinct from runtime sequence contexts. CompleteBSSword4 only after mandatory anonymous data_02128f38 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
data	data_02128f3c	gEfxCurrentSequenceContext	fix	Current runtime sequence context selected by restart/start/update,with24 command pointers and resource descriptor;not the serialized sequence-resource table. CompleteBSSword4 only after mandatory anonymous data_02128f40 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
data	data_02128f44	gEfxCurrentCommandContext	fix	Current allocated0x10-byte runtime command selected by command initialization/update and consumed for context/tag fields;not a command-resource descriptor. CompleteBSSword4 only after mandatory anonymous data_02128f48 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
data	data_02128b64	gEfxCurrentTransformResourceTableSlot	fix	Current address of resource-group+0x220 pointer slot;its pointee is the allocated32-entry transform-resource table. The global stores the slot address,not the direct table allocation. CompleteBSSword4 only after mandatory anonymous data_02128b68 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
data	data_02128b74	gEfxCurrentElementResourceTableSlot	fix	Current address of resource-group+0x228 pointer slot;its pointee is the allocated128-entry element-resource table. Unknown numeric element kinds remain unclassified. CompleteBSSword4 only after mandatory anonymous data_02128b78 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
data	data_02128b84	gEfxCurrentNodeResourceTableSlot	fix	Current address of resource-group+0x224 pointer slot;its pointee is the allocated128-entry node-resource table used by node activation. No further subtype/particle classification. CompleteBSSword4 only after mandatory anonymous data_02128b88 split;following4 bytes stay unclassified,not padding. Existing stale-selection/ABI behavior is unchanged.
```

# UnitLocals04 declaration naming

This research-only packet proposes **161 genuinely new declaration names across32 productive Unit owners**:68 parameters (including17 separate inline-helper parameters),64 locals,15 private typedefs and14 fields. Two approved whole-function owners are unchanged:020b57b0 retains useful id, and020b58bc has no generic declarations. Useful id/cnt/loop indices/components remain. No public/global symbol names are added by this patch.

The initial raw snapshot is actual gated `d87beda7fce4d9de5e3d5e21b64a70e25232eaa0`, before checkpoint27 edits. Its7,986 input paths and their hashes are frozen in initial_partition.json/original. Later exact EFX125 application is a separate stage: all7,711 production paths are compared, exactly10 known source deltas match the approved component, and none intersect the32 selected owners or original141 models. Initial copies are never relabeled or overwritten. Any later coordinator stage requires another measured composition receipt.

The whole-name authority is the independently reviewed34-row UnitExtra03 table `b5a78d367bbd9b5f3cd886de3a41ac5aa49283bbe5214cbe2bb13086bcd9d519` and mandatory reason erratum. A queued name is a reservation, not proof. Each binding below is supported by the complete actual body, original module ROM, actual callers and real producer/getter models; semantics.json carries each declaration identity/line/type and every relevant incoming expression.

## Mechanical and ABI proof

Fresh declaration-specific resolution produces32 strict base/proposed files and681 identifier-token edits. It restores each proposed AST declaration and every reference/member target by its own identity, including the unrelated local and member named n in the cost helper. Canonical ARM ASTs preserve all types/qualifiers, declaration order, expressions, literals, control flow, call order/arity and bindings. Layout and expanded-token equality, exact reverse-token reconstruction and every untouched byte are checked.

The full approved141-model cohort plus actual Unit_BindBattleSlot,existing Unit_CompareBattleSlotIndices and downstream ItemAbility_EvaluateProgressIncrement support models is144 complete registered bodies:142 C ARM AST/layout/token pairs and2 unchanged SDK assembly models. Complete constructor macro definitions, all492 macro-reference edges/free captures and macro arguments remain byte-exact; no macro argument is renamed. Full model contexts record all actual incoming call expressions. Original21 module images and all9,945 all-kind symbol rows/bounds are retained;264 qualified original relocations,259 BL equations,three literal-BX adapters and14 exact field layouts are independently rechecked. The private views preserve every existing byte/bit offset and their original partial backing extents.

No omitted formal, surplus argument, return type, pointer/integer declaration, signed arithmetic, numeric sentinel or underdeclared forwarding is repaired. Template-name lookup still forwards hiddenr0; equipment clearing still forwards hiddenr1; primary-learning literal tails retain incomingr0/r1 and declared-result mismatch; the progress wrapper still passes9 operands to its8-formal resolver; group lookup still declares its numeric group input as void*. All zero/0xff, index0, first-mismatch, store-before-capacity and u8/u16 truncation quirks remain. Allocator literal2 remains the unused third operand; fourth0 retains the original signed-direction behavior.

## Per-owner binding contracts

### `func_020b546c` / reserved `BattleSlot_FindBySelectionPolicy`

All candidate array entries are bound units; p is the traversed slot, while r remains a unit before/after sorting and preferences. The full sort helper proves scratch use and the existing comparator proves pointer-entry order. Numeric policies0xf8..0xfe and booleans a/b stay opaque.

Actual support: `BattleSlot_GetProperty`, `Unit_GetProperty`, `func_0208a780`, `Unit_CompareBattleSlotIndices`. Exact declaration rows: 6. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `local:func_020b546c` | `list` | `candidateUnits` | Array of unit references gathered from18 slots and passed by element address to the actual slot-index comparator; no faction/preference policy is named. |
| `local:func_020b546c` | `buf` | `sortScratch` | Original100-byte workspace passed to func_0208a780; that complete helper stores its sort stack/ranges in this buffer. No size or algorithm repair. |
| `local:func_020b546c` | `p` | `battleSlot` | Actual slot record from BattleSlot_GetArray/property1, or the stored unit link produced by Unit_BindBattleSlot; slot stride0x48 and all conditional paths remain. |
| `local:func_020b546c` | `r` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:isz` | `r` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:has` | `r` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b7c40` / reserved `Unit_SummarizeAbilityGroupLearning`

Complete row producer and progress resolver establish unit/group/query/row/index/byte roles. Optional output is a u16 progress/limit pair used by ItemInfo_DrawUnitStats as a ratio. Special0x2c branch adds limit to both sums; current reported sum is not asserted to read every progress byte.

Actual support: `func_020b6b4c`, `Unit_GetAbilityProgressPointer`, `func_020bbb00`, `ItemInfo_DrawUnitStats`, `Unit_GetProperty`. Exact declaration rows: 17. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b7c40` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b7c40` | `b` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `local:func_020b7c40` | `buf` | `abilityRows` | Original temporary256-byte/32-row list storage filled by func_020b6b4c; each row stays8 bytes and the original free/unchecked-allocation behavior remains. |
| `local:func_020b7c40` | `s1` | `limitSum` | Original u16 aggregate of resolver thresholds; per-iteration truncation and all conditional accumulation remain. |
| `local:func_020b7c40` | `s2` | `progressSum` | Reported u16 progress sum from the original aggregation. Its0x2c/raw-predicate branch adds the limit to BOTH sums; arithmetic/truncation and this override remain. |
| `local:func_020b7c40` | `w` | `query` | Original32-bit list query whose low8 field selects the ability group. Every other unknown option/bitfield remains named as before. |
| `local:func_020b7c40` | `t` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `local:func_020b7c40` | `p` | `progressByte` | Existing encoded learning byte returned by the actual resolver, including its original static sentinel path; no allocation, ownership or mutability guarantee is added. |
| `local:func_020b7c40` | `m` | `currentProgress` | Original encoded byte temporary, then lower7 bits clamped to the resolver limit. The completion-bit test and stage-dependent contents remain. |
| `typedef:W` | `W` | `AbilityListQueryView` | Private32-bit view of the actual list query, with low8 group field and all other opaque options preserved bit-for-bit. |
| `typedef:Ent` | `Ent` | `AbilityListRowView` | Private8-byte producer row view:ability id at0,absolute entry index at2 and opaque word y at4. No tail bits or units are inferred. |
| `typedef:Out` | `Out` | `AbilityLearningTotals` | Private4-byte pair of u16 reported progress/limit sums consumed by the actual ItemInfo progress ratio; special override and wrap remain. |
| `field:W` | `a` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `field:Ent` | `x` | `entryIndex` | Absolute table3 entry index produced by bounded group search or row producer; return0/-1/-2 and the nonpositive-collapse differences remain. |
| `field:Out` | `a` | `progressSum` | Reported u16 progress sum from the original aggregation. Its0x2c/raw-predicate branch adds the limit to BOTH sums; arithmetic/truncation and this override remain. |
| `field:Out` | `b` | `limitSum` | Original u16 aggregate of resolver thresholds; per-iteration truncation and all conditional accumulation remain. |
| `parameter:z6` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b7e14` / reserved `UnitType_TestJobLabelCompatibility`

Caller resolver forwards actual unit-data-group/template/type and table36 label inputs. Table19 byte3 is candidate type; bytes4/5 are compared but remain opaque. Optional marker stays out; differing0xff template policies remain.

Actual support: `func_020bbb00`, `func_020cb888`, `func_020cb494`, `UnitData_GetProperty`, `Unit_InitRecord`. Exact declaration rows: 9. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b7e14` | `a` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `parameter:func_020b7e14` | `b` | `templateId` | Unit property4/record byte5 produced from the template configuration and used by template constraints; zero/0xff and helper-specific policy remain. |
| `parameter:func_020b7e14` | `c` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `parameter:func_020b7e14` | `d` | `jobLabelId` | Index of the actual four-type table36 record reached through the item-learning/job-label producer and original visible job-label resource; no job/class enum expansion. |
| `local:func_020b7e14` | `p` | `labelUnitTypes` | The four original table36 type bytes, or their exact volatile local copy. No per-position category is inferred. |
| `local:func_020b7e14` | `e` | `requirement` | Table19 candidate requirement record from func_020cb494; the declared six-byte view and unknown bytes4/5 stay exact while physical table stride remains12. |
| `local:func_020b7e14` | `v` | `candidateUnitType` | Type code at requirement-record byte3, used for the complete type-group/template tests and compared with the current type. |
| `typedef:E` | `E` | `UnitTypeRequirementView` | Private six-byte prefix view of the actual12-byte table19 requirement record. Only byte3 type is named; pad/bytes4/5 and undeclared backing tail stay opaque. |
| `field:E` | `a` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020b7f70` / reserved `JobLabel_FindUnitTypeForAbility`

Four volatile table36 type bytes are queried for default group then searched for the incoming ability. r retains its dual group/result role; entry0 remains rejected.

Actual support: `func_020cb888`, `UnitData_GetProperty`, `func_020bc620`. Exact declaration rows: 5. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b7f70` | `a` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `parameter:func_020b7f70` | `b` | `jobLabelId` | Index of the actual four-type table36 record reached through the item-learning/job-label producer and original visible job-label resource; no job/class enum expansion. |
| `local:func_020b7f70` | `buf` | `labelUnitTypes` | The four original table36 type bytes, or their exact volatile local copy. No per-position category is inferred. |
| `local:func_020b7f70` | `p` | `labelTypeData` | Actual table36 pointer copied into the volatile four-type buffer; qualifiers and all four accesses stay exact. |
| `local:func_020b7f70` | `v` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020b7ffc` / reserved `AbilityGroup_CopyUnitMask`

Only the private mask type is named. Both original word components and src/dst remain useful and unchanged; zero-before-copy alias behavior is preserved.

Actual support: `func_020b80c8`, `BitArray_Test`, `func_020cb02c`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `typedef:P2` | `P2` | `UnitDataGroupMaskView` | Private8-byte table2 eligibility-mask view; its existing a/b word components remain unchanged. |

### `func_020b801c` / reserved `UnitType_TestAbilityGroupCompatibility`

Actual group/template constraints scan66 table19 candidates and compare each type default group with the incoming group. Only candidate type field gains a name; unknown requirement bytes and raw policies remain.

Actual support: `func_020cb494`, `UnitData_GetProperty`, `func_020b80c8`. Exact declaration rows: 8. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b801c` | `a` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `parameter:func_020b801c` | `b` | `templateId` | Unit property4/record byte5 produced from the template configuration and used by template constraints; zero/0xff and helper-specific policy remain. |
| `parameter:func_020b801c` | `c` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `local:func_020b801c` | `e` | `requirement` | Table19 candidate requirement record from func_020cb494; the declared six-byte view and unknown bytes4/5 stay exact while physical table stride remains12. |
| `local:func_020b801c` | `v` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `local:func_020b801c` | `w` | `defaultAbilityGroupId` | Type metadata property0x7a (also initially stored by Unit_InitRecord); it is the default group, not an inferred selection policy. Initial0x60 sentinel remains where present. |
| `typedef:E` | `E` | `UnitTypeRequirementView` | Private six-byte prefix view of the actual12-byte table19 requirement record. Only byte3 type is named; pad/bytes4/5 and undeclared backing tail stay opaque. |
| `field:E` | `a` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020b80c8` / reserved `AbilityEntry_TestUnitCompatibility`

Actual resolver inputs and table2/table3 records establish group mask, inclusive entry range and unit/type/template roles. Unit_GetDataProperty7a reads the type default group; optional output is set only on an entry match in that group and is not initialized here. Sentinel0x60 and raw0x5e branches remain.

Actual support: `func_020bbb00`, `Unit_GetDataProperty`, `UnitData_GetProperty`, `Unit_InitRecord`, `func_020cb02c`, `BitArray_Test`. Exact declaration rows: 13. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b80c8` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b80c8` | `b` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `parameter:func_020b80c8` | `c` | `templateId` | Unit property4/record byte5 produced from the template configuration and used by template constraints; zero/0xff and helper-specific policy remain. |
| `parameter:func_020b80c8` | `d` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `parameter:func_020b80c8` | `e` | `entryIndex` | Absolute table3 entry index produced by bounded group search or row producer; return0/-1/-2 and the nonpositive-collapse differences remain. |
| `parameter:func_020b80c8` | `f` | `outInDefaultGroup` | Optional output set to1 only when a permitted group containing the target entry matches the unit-type default group. It is not initialized here; all untouched-output paths remain. |
| `local:func_020b80c8` | `tmp` | `unitGroupMask` | The exact two-word table2 unit-data-group eligibility mask copied at record+4 and consumed by BitArray_Test with the group index. |
| `local:func_020b80c8` | `k` | `targetEntryIndex` | Original alias of the incoming global table3 entry index, compared with inclusive candidate-group ranges. |
| `local:func_020b80c8` | `q` | `groupRecord` | Actual12-byte table2 record:inclusive entry bounds at0/2 plus the two-word mask at4; unknown group policy remains numeric. |
| `local:func_020b80c8` | `sel` | `defaultAbilityGroupId` | Type metadata property0x7a (also initially stored by Unit_InitRecord); it is the default group, not an inferred selection policy. Initial0x60 sentinel remains where present. |
| `typedef:P2` | `P2` | `UnitDataGroupMaskView` | Private8-byte table2 eligibility-mask view; its existing a/b word components remain unchanged. |
| `typedef:Q` | `Q` | `AbilityGroupRecordView` | Private12-byte table2 record view with existing lo/hi bounds and proved mask at+4. No policy names are assigned to numeric groups. |
| `field:Q` | `pt` | `unitDataGroupMask` | Table2 record+4 two-word eligibility mask; full actual copy and bit-test consumers establish its role. Word components a/b stay unchanged. |

### `func_020b81f0` / reserved `UnitType_FindForAbility`

Scans candidate type requirements and their default group for an ability. No wildcard behavior is transferred from sibling helpers;0xff failure remains.

Actual support: `func_020cb494`, `UnitData_GetProperty`, `func_020bc620`. Exact declaration rows: 7. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b81f0` | `a` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `parameter:func_020b81f0` | `b` | `templateId` | Unit property4/record byte5 produced from the template configuration and used by template constraints; zero/0xff and helper-specific policy remain. |
| `parameter:func_020b81f0` | `c` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `local:func_020b81f0` | `e` | `requirement` | Table19 candidate requirement record from func_020cb494; the declared six-byte view and unknown bytes4/5 stay exact while physical table stride remains12. |
| `local:func_020b81f0` | `v` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `typedef:E` | `E` | `UnitTypeRequirementView` | Private six-byte prefix view of the actual12-byte table19 requirement record. Only byte3 type is named; pad/bytes4/5 and undeclared backing tail stay opaque. |
| `field:E` | `a` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020b82a0` / reserved `AbilityGroup_FindEntryIndexOrZero`

Reverses incoming ability/group order for the actual group search and collapses all nonpositive results to0. No index0 repair.

Actual support: `func_020bc620`. Exact declaration rows: 3. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b82a0` | `a` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `parameter:func_020b82a0` | `b` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `local:func_020b82a0` | `r` | `entryIndex` | Absolute table3 entry index produced by bounded group search or row producer; return0/-1/-2 and the nonpositive-collapse differences remain. |

### `func_020b82c8` / reserved `UnitType_FindAbilityEntryIndex`

Unit type yields default group property7a before the exact ability lookup; repeated zero checks and u8 truncation remain.

Actual support: `UnitData_GetProperty`, `func_020b82a0`. Exact declaration rows: 3. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b82c8` | `a` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `parameter:func_020b82c8` | `b` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |
| `local:func_020b82c8` | `v` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |

### `func_020b82fc` / reserved `Unit_SetAbilityLearned`

The complete resolver writes the threshold output and yields an existing encoded learning byte. Any nonzero final input writes threshold|0x80, zero clears it. Encoded b and numeric kind remain unnamed; all surplus/prototype quirks persist.

Actual support: `Unit_GetAbilityProgressPointer`, `func_020bbb00`, `func_020b82a0`, `func_020b82c8`. Exact declaration rows: 5. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b82fc` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b82fc` | `e` | `learned` | Any nonzero original input writes threshold&#124;0x80 through the actual setter; zero clears the byte. This renames no enum and changes no type or branch. |
| `local:func_020b82fc` | `w` | `learningLimit` | Threshold output written by the complete resolver from range metadata byte0 or table3 entry+9; original pointer type and surplus arguments unchanged. |
| `local:func_020b82fc` | `res` | `progressByte` | Existing encoded learning byte returned by the actual resolver, including its original static sentinel path; no allocation, ownership or mutability guarantee is added. |
| `local:func_020b82fc` | `x` | `entryIndex` | Absolute table3 entry index produced by bounded group search or row producer; return0/-1/-2 and the nonpositive-collapse differences remain. |

### `func_020b84ac` / reserved `Unit_LearnAbility`

Only clear unit/ability input roles are named in this constant-final-operand wrapper. Encoded selector b and numeric kind d stay opaque.

Actual support: `func_020b82fc`. Exact declaration rows: 2. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b84ac` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b84ac` | `c` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |

### `func_020b84c0` / reserved `Unit_LearnAbilityByTypeSearch`

Properties5/4 feed the actual data-group/template type search, whose result including0xff is ORed with0xf000 and forwarded for the ability. No success guarantee.

Actual support: `Unit_GetProperty`, `func_020b81f0`, `func_020b84ac`. Exact declaration rows: 5. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b84c0` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b84c0` | `b` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `local:func_020b84c0` | `x` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `local:func_020b84c0` | `y` | `templateId` | Unit property4/record byte5 produced from the template configuration and used by template constraints; zero/0xff and helper-specific policy remain. |
| `local:func_020b84c0` | `r` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020b851c` / reserved `Unit_SetPrimaryAbilityLearning`

The original32-bit query selects Unit property0xa; row producer establishes both row fields even where this function reads only id. Raw metadata flag/b filter remain unnamed. Final c controls learned state through the exact setter; all256 bytes are freed.

Actual support: `Unit_GetProperty`, `func_020b6b4c`, `AbilityData_GetRecord`, `func_020b82fc`, `Mem_AllocFromHeap`. Exact declaration rows: 11. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b851c` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b851c` | `c` | `learned` | Any nonzero original input writes threshold&#124;0x80 through the actual setter; zero clears the byte. This renames no enum and changes no type or branch. |
| `local:func_020b851c` | `buf` | `abilityRows` | Original temporary256-byte/32-row list storage filled by func_020b6b4c; each row stays8 bytes and the original free/unchecked-allocation behavior remains. |
| `local:func_020b851c` | `w` | `query` | Original32-bit list query whose low8 field selects the ability group. Every other unknown option/bitfield remains named as before. |
| `local:func_020b851c` | `r` | `abilityRecord` | Actual AbilityData_GetRecord result. Only the existing declared view/fields are used; no unmodeled backing tail or metadata subtype is invented. |
| `typedef:W` | `W` | `AbilityListQueryView` | Private32-bit view of the actual list query, with low8 group field and all other opaque options preserved bit-for-bit. |
| `typedef:Ent` | `Ent` | `AbilityListRowView` | Private8-byte producer row view:ability id at0,absolute entry index at2 and opaque word y at4. No tail bits or units are inferred. |
| `typedef:Rec` | `Rec` | `AbilityRecordView` | Existing private prefix view of an AbilityData record used for one raw metadata flag. Original pad/flag spelling and unknown backing tail remain. |
| `field:W` | `a` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `field:Ent` | `x` | `entryIndex` | Absolute table3 entry index produced by bounded group search or row producer; return0/-1/-2 and the nonpositive-collapse differences remain. |
| `parameter:z6` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b8644` / reserved `Unit_LearnPrimaryAbilities`

Only the unit formal is clarified. Actual literal LDR ip/MOVr2=1/BX ip tail preserves incomingr0/r1 and the original s32 declaration despite void receiving definition.

Actual support: `func_020b851c`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b8644` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b8654` / reserved `Unit_ClearPrimaryAbilityLearning`

Only the unit formal is clarified. Actual literal tail setsr2=0 and preserves the same incoming operands/mismatched result convention.

Actual support: `func_020b851c`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b8654` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b8664` / reserved `Unit_CalculateAbilityCost`

Ability-record byte3 is the base cost; property0x29 is equipped ability and r is modified cost. Full actual consumers debit/check a resource or pass this amount to BattleCalc function0x4002. No damage/script/resource-unit classification enters any new name; unknown modifier booleans remain unchanged.

Actual support: `AbilityData_GetRecord`, `Unit_GetProperty`, `func_020770c4`, `func_020c39e8`, `func_020636dc`. Exact declaration rows: 12. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b8664` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b8664` | `b` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `local:func_020b8664` | `rec` | `abilityRecord` | Actual AbilityData_GetRecord result. Only the existing declared view/fields are used; no unmodeled backing tail or metadata subtype is invented. |
| `local:func_020b8664` | `v` | `equippedAbilityId` | Unit property0x29, the halfword at+0x50 temporarily substituted by equipment preview and cleared/set by actual equipment-ability consumers. |
| `local:func_020b8664` | `r` | `cost` | Actual modified return amount from the ability byte3 and raw modifiers; consumers debit a resource or forward it to BattleCalc0x4002. Unknown units/categories remain unnamed. |
| `local:func_020b8664` | `n` | `baseCost` | Original ability-record byte3, before the complete equipped-ability/raw-policy modifiers. Cost is established by actual debits/checks; no resource unit or0x4002 operation category is named. |
| `typedef:Rec` | `Rec` | `AbilityCostView` | Existing private4-byte ability-record prefix containing three padding bytes and proved base-cost byte3; the rest of the actual record stays outside the view. |
| `field:Rec` | `n` | `baseCost` | Original ability-record byte3, before the complete equipped-ability/raw-policy modifiers. Cost is established by actual debits/checks; no resource unit or0x4002 operation category is named. |
| `parameter:t1` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:t4` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:t8` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:t20` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020b87b0` / reserved `Unit_PreviewEquipmentAbilityChange`

The proposed+0x50 ability value is installed only temporarily. Actual five-item copies and single-slot scratch checks establish buffer roles; original halfword is restored and high marker/slot mask returned.

Actual support: `Unit_GetProperty`, `Unit_CheckEquipment`, `MI_CpuCopy8`, `MI_CpuFill8`. Exact declaration rows: 6. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b87b0` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:func_020b87b0` | `b` | `proposedAbilityId` | Incoming value temporarily written to+0x50 during equipment checking, then restored; hiddenr1 from the underdeclared clearing caller remains. |
| `local:func_020b87b0` | `buf` | `equipmentItems` | Original five-item equipment copy from Unit property0x25/unit+0x44, passed to Unit_CheckEquipment; exact local array and restart behavior remain. |
| `local:func_020b87b0` | `buf2` | `singleSlotItems` | Original zeroed five-entry scratch array holding one tested slot item for the second equipment check; no pool/ownership label. |
| `local:func_020b87b0` | `cur` | `previousAbilityId` | Saved original+0x50 halfword restored after the full preview; no permanent equipment change is promised. |
| `local:func_020b87b0` | `r` | `equipmentResult` | Raw return bits from the actual equipment checker, used by the existing1/2/4 tests; those bit policies are not renamed. |

### `func_020b8920` / reserved `Unit_ClearEquipmentAbility`

The lone formal is the unit and the result is a high-marker/slot mask. Hidden incomingr1 still reaches the two-formal preview. Original slot clearing and final+0x50 zeroing remain.

Actual support: `func_020b87b0`, `Unit_ClearEquipmentSlot`. Exact declaration rows: 2. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b8920` | `p` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `local:func_020b8920` | `m` | `equipmentChangeMask` | Original high-marker plus five low slot bits returned by preview and consumed by slot clearing. The high marker is not recast as another slot. |

### `func_020b8978` / reserved `AbilityProgress_GetDisplayValue`

All actual callers consume learning progress displays; only input/output value roles are named. The signed multiply-by10 and0..999 clamp retain their original numerical quirks.

Actual support: `ItemInfo_DrawSprites`, `ItemInfo_DrawItemStats`, `ItemAbility_BuildLearningRows`. Exact declaration rows: 2. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020b8978` | `a` | `progressValue` | Original progress display input multiplied by10; signed arithmetic/clamp0..999 and caller type differences remain, with no percentage/AP unit. |
| `local:func_020b8978` | `v` | `displayValue` | Original scaled/clamped signed return temporary; no overflow or clamp repair. |

### `func_020ba740` / reserved `Unit_AssignNumber`

Unit byte9/property7 is the assigned number; otherUnit is the scanned record. Dual-role D, useful id/indices, raw flag branches and repeated12 fallback remain unchanged. The10-byte private view claims no full unit layout.

Actual support: `Unit_GetProperty`, `BattleSlot_GetProperty`, `UnitRoster_GetArray`, `func_020bb4e0`. Exact declaration rows: 6. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020ba740` | `x` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `local:func_020ba740` | `u` | `otherUnit` | Unit record inspected while scanning actual battle bindings or the fixed roster, distinct from the record receiving an assigned number. |
| `typedef:X` | `X` | `UnitNumberView` | Existing private10-byte unit-prefix view ending at assigned-number byte9; no whole-unit ownership or lifetime claim. |
| `field:X` | `f9` | `assignedNumber` | Unit byte9/property7 assigned by the exact original battle/roster scans. Zero cases, nonuniform policy and repeated12 fallback remain; uniqueness is not promised. |
| `parameter:z6` | `u` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:tm` | `u` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020baa44` / reserved `Unit_RemoveFromBattle`

Actual Unit_BindBattleSlot producer and Unit_GetProperty1/2 prove+0 pointer and+4 index+1 byte. Special mode only removes the battle pointer and returns; normal clear/save/restore is conditional. All other fields, flag policies and the60-byte view/backing tail stay opaque.

Actual support: `Unit_BindBattleSlot`, `Unit_GetProperty`, `BattleSlot_ClearRecord`, `Battle_RemoveUnitPointer`, `Unit_ClearRecord`. Exact declaration rows: 6. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020baa44` | `a` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `local:func_020baa44` | `t` | `battleSlot` | Actual slot record from BattleSlot_GetArray/property1, or the stored unit link produced by Unit_BindBattleSlot; slot stride0x48 and all conditional paths remain. |
| `local:func_020baa44` | `sv` | `savedBattleSlotIndexPlusOne` | Original byte4 saved and conditionally restored by teardown. Special mode returns before touching this field; raw flag paths remain. |
| `typedef:A` | `A` | `UnitBattleRemovalView` | Existing private60-byte unit prefix used during battle removal. Only the producer/getter-proved slot pointer and index+1 byte are named; all other fields/tails remain opaque. |
| `field:A` | `f0` | `battleSlot` | Actual slot record from BattleSlot_GetArray/property1, or the stored unit link produced by Unit_BindBattleSlot; slot stride0x48 and all conditional paths remain. |
| `field:A` | `f4` | `battleSlotIndexPlusOne` | Exact stored byte4 value produced by Unit_BindBattleSlot(slotIndex+1), exposed as Unit property2 and conditionally saved/cleared/restored during teardown. |

### `func_020bacb8` / reserved `UnitRoster_CountUnits`

Scans24 existing roster records at stride0x11c; the receiver of property6 is the current unit. Counts remain n/i; no availability/faction policy is named.

Actual support: `UnitRoster_GetArray`, `Unit_GetProperty`. Exact declaration rows: 2. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `local:func_020bacb8` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:z` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020badac` / reserved `UnitTemplate_GetNameString`

The complete no-formal body forwards physicalr0 to the template getter, then reads the name halfword at+0x10. Only the local result pointer gains a name.

Actual support: `UnitTemplate_GetData`, `Msg_GetString`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `local:func_020badac` | `p` | `templateData` | Actual UnitTemplate_GetData result; the complete body reads its name message halfword at+0x10. Incomingr0 remains hidden by the no-formal declaration. |

### `func_020badd4` / reserved `UnitType_GetNameString`

Input is passed as UnitData type argument with property0x4d, truncated to u16 and used for message lookup.

Actual support: `UnitData_GetProperty`, `Msg_GetString`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020badd4` | `x` | `unitType` | Actual type code used by UnitData_GetProperty/UnitType data or read from requirement byte3; invalid/sentinel values and casts remain. |

### `func_020bae78` / reserved `Unit_HasLearnedAbility`

Only known unit/ordinary ability record/progress-index/data-group roles are named. The two other category pointers a/b stay opaque. Learned-bit helper keeps0..0xc7 clamping and early mismatch returns.

Actual support: `Unit_GetProperty`, `AbilityData_GetRecord`, `func_020cb0ac`, `func_020cb0fc`. Exact declaration rows: 6. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020bae78` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `local:func_020bae78` | `c` | `abilityRecord` | Actual AbilityData_GetRecord result. Only the existing declared view/fields are used; no unmodeled backing tail or metadata subtype is invented. |
| `local:func_020bae78` | `v` | `progressIndex` | Existing index passed to the complete learned-bit helper, which retains clamp0..0xc7 and first-mismatched-group early return behavior. |
| `local:func_020bae78` | `t` | `unitDataGroupId` | Unit property5/record byte7 or type data property0x5a, used as the table2 mask bit index and eligibility-group value; no race/faction label. |
| `parameter:z` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:fl` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020bb110` / reserved `UnitRoster_HasLearnedAbility`

The unit pointer traverses24 roster records and tests learned state with the existing useful id. External02113afc sets surplusr1 and literal-BX tail-calls this function; no callback parameter is invented.

Actual support: `UnitRoster_GetArray`, `func_020bae78`, `func_02113afc`. Exact declaration rows: 1. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `local:func_020bb110` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020bb3e4` / reserved `Battle_CollectUnitsByPredicate`

Slot and bound-unit references are distinguished through BattleSlot_GetProperty4a. Original18-slot traversal, predicate calls, raw filters and store-before-n>max remain.

Actual support: `BattleSlot_GetArray`, `BattleSlot_GetProperty`, `Unit_GetProperty`. Exact declaration rows: 4. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `local:func_020bb3e4` | `p` | `battleSlot` | Actual slot record from BattleSlot_GetArray/property1, or the stored unit link produced by Unit_BindBattleSlot; slot stride0x48 and all conditional paths remain. |
| `local:func_020bb3e4` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:z` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:has` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020bb4e0` / reserved `Unit_CompareAssignedNumbers`

Actual roster pointer-array sort passes entry addresses. *b is saved before property7 of*a is read; subtraction and signed/unsigned quirks stay exact.

Actual support: `func_020bb50c`, `func_0208a780`, `Unit_GetProperty`. Exact declaration rows: 4. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020bb4e0` | `a` | `leftEntry` | Address of the left unit-pointer entry supplied by the actual roster-derived sort callback contract; not a direct unit pointer. |
| `parameter:func_020bb4e0` | `b` | `rightEntry` | Address of the right unit-pointer entry supplied by the actual sort callback contract; argument order remains exact. |
| `local:func_020bb4e0` | `y` | `rightUnit` | Original right pointer loaded before the left number getter call; the saved evaluation order and u32 representation remain. |
| `local:func_020bb4e0` | `x` | `leftNumber` | Actual left assigned-number property7 used in the original unsigned subtraction returned as s32; no comparator arithmetic repair. |

### `func_020bc078` / reserved `UnitRoster_EvaluateEquipmentLearningProgress`

Increment/test-only meanings come from the complete evaluator and its actual progress writer. The wrapper still visits all24 units and aggregates nonzero results without a new short-circuit.

Actual support: `Unit_EvaluateEquipmentLearningProgress`, `ItemAbility_EvaluateProgressIncrement`, `UnitRoster_GetArray`. Exact declaration rows: 3. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020bc078` | `a` | `progressIncrement` | Actual increment forwarded to Unit_EvaluateEquipmentLearningProgress and its item-progress evaluator; no AP or other unit is assigned. |
| `parameter:func_020bc078` | `b` | `testOnly` | Existing nonzero test mode forwarded to the complete equipment-learning evaluator; test-only short-circuit/writeback behavior remains in that callee. |
| `local:func_020bc078` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020bc154` / reserved `Unit_HasEquippedItem`

Five equipment halfwords at+0x44 are compared with id after the original null/type/raw-flag checks. Unknown flag meanings and useful indices/id stay unchanged.

Actual support: `Unit_GetProperty`, `Unit_CheckEquipment`. Exact declaration rows: 4. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020bc154` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `local:func_020bc154` | `h` | `equippedItemId` | Current nonzero item halfword from one of five unit equipment slots at+0x44, compared with the supplied id; no slot category is inferred. |
| `parameter:z` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |
| `parameter:has` | `o` | `unit` | Unit record reference used by the actual Unit property/learning/equipment APIs or by the slot-to-unit producer; the original scalar/pointer type and null behavior remain. |

### `func_020bc620` / reserved `AbilityGroup_FindEntryIndex`

Actual table2 inclusive range and table3 ability-id halfword establish the group bounds and entry roles. First input remains void* and no dereference/type repair is added.

Actual support: `func_020cb02c`, `func_020cb190`. Exact declaration rows: 4. Full source/original-envelope hashes and incoming expressions are in semantics.json.

| Scope | Old | Proposed | Proven role |
|---|---|---|---|
| `parameter:func_020bc620` | `a` | `abilityGroupId` | Group index used to fetch the table2 group/range, or its low8 query field. Pointer-typed formals, signed bitfield crossings and all clamping remain. |
| `parameter:func_020bc620` | `b` | `abilityId` | Ability identifier passed to the actual table3/AbilityData/progress resolver; three numeric kinds and sentinel/range behavior are not reclassified. |
| `local:func_020bc620` | `t` | `groupBounds` | Table2 first two halfwords, read as inclusive table3 bounds. The group input remains pointer-typed despite its numeric role. |
| `local:func_020bc620` | `v` | `entryAbilityId` | Actual table3 entry first halfword used in the full ability-id comparison; table stride12 and bounds unchanged. |

## Mandatory precision and held roles

The b8664 cost role is proved by actual checks/debits and by amount forwarding to BattleCalc function0x4002. Neither the new names nor this evidence classify that script operation as damage/callback registration or assign resource units. The frozen original author reason, reviewed reason and mandatory erratum remain separate and unchanged.

The earlier noncanonical bb110 prose was corrected before its whole-name freeze. We retain the exact provisional file/row hashes and final row alongside original words in semantics.json.02113afc loads the predicate address into ip, writes surplusr1=1, and BX-tails; it is not callback registration. No second C formal is introduced.

The b80c8 query group is narrowed to **defaultAbilityGroupId**, with **outInDefaultGroup**, because actual Unit_GetDataProperty7a falls through to type metadata and Unit_InitRecord initially stores that group. The draft broader selected-group spelling is superseded before this packet freeze. Initial0x60,raw0x5e and store-only-on-match output behavior remain. This does not change the whole-function name/reason.

Unknown fields/options/tails and number/flag/template policies remain in unresolved.tsv. In particular row y,query b/c/d/e/rest,requirement b/c,mask a/b,teardown fields beyond its two proved link members and dual-role D are untouched. The0x2c aggregation branch deliberately adds the threshold to both reported sums; no unconditional read-current-progress promise is made. The three numeric ability kinds remain numeric.

## Review and application

Apply only the exact scoped patch against the32 base hashes, before simultaneous55 reserved whole-function aliases. Author proofs are not independent approval or a native MATCH/full-ROM claim. The coordinator owns compiler-backed checks and subsequent SHA-1-gated application. All30 durable scoped maps and pending EFX125 are declaration observations, screened by actual normalized owner/declaration identity; all canonical/global rows and current candidate55 aliases are a separate namespace. No production/source/docs/config/tool/Git/build mutations occurred. Final metadata and full inventory pin the reviewable package with dynamically observed Python3.9 provenance.

## Final measured stage and namespace receipt

The final current source is **d87 + exact EFX125 + exact Runtime1**, with55 whole-function aliases and this Unit04 scope still unapplied. `stage_02_runtime1.json` independently composes all7,711 production paths:the11 changed files match the two exact approved patches, with zero intersection against all144 complete Unit models or32 selected owners. Initiald87 and the first EFX-only receipt remain unchanged.

The final full model count is **144 = original141 + three distinct unchanged C supports**:Unit_BindBattleSlot,Unit_CompareBattleSlotIndices,and ItemAbility_EvaluateProgressIncrement. All three source files were already byte-exact paths in the initial7,986-file capture; they add no raw input files or renamed declarations. `supplementary_models_chronology.json` pins their module/start/path/hash identities and the earlier142/143 observation stages. Final totals are142 C pairs+2 assembly models,10,035 references,1,903 calls,492 macro-reference edges,and50 renamed typedef declaration/use tokens. All28 critical original field/ABI words pass.

The historical/current namespace audit preserves3,104 TSV observations in296 unique byte snapshots, plus the exact2,852-pair registry,2,661-row canonical ledger,30 durable scoped maps,and explicit pending EFX125/Runtime1 maps. Two Runtime1 input directories retain exact copies of this investigator's own UNAPPLIED draft Unit04 map; each has the same161 declaration identities and exactly two pre-freeze selected→default naming variants. Their exact raw rows/hashes are retained and classified as own research observations, not prior accepted declarations. No exception accepts an unrelated row. Sound01's first independently sealed32-pair draft already used the revised default-group bytes; no separate old-name independent AST run is asserted.

Strict patch reconstruction reproduces all32 proposed byte streams exactly. No prior accepted declaration is refined or recounted. All55 names remain reservations in this scope packet; the full142-pair hypothetical alias replay preserves the scoped declaration graph, types/layout/order/control/calls,macro captures and expanded tokens. Root owns later native MATCH and full-ROM validation.

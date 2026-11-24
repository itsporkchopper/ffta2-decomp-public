# UnitExtra03 independent reason erratum

Use the reviewed TSV. All34 kind/old/name/action tuples and their order equal the frozen author output. Exactly one fifth-column reason is narrowed; no function name, declaration, source, type, ABI or behavior changes. Original author/provisional/root44 bytes remain unchanged.

`Unit_CalculateAbilityCost` is established by actual resource checks/debits and modifiers. In `func_020770c4`, one branch instead forwards the amount to `BattleCalc_CallFunction(...,0x4002,...)`. The wrapper binds a script program, pushes arguments and calls `ScriptVm_CallFunction`; this frozen packet does not independently decode the0x4002 script operation as damage or as callback registration. The reviewed reason therefore says **passes the amount to BattleCalc function0x4002**, preserving unknown resource units and operation category. Cost itself remains fully supported.

Old reason:

> Starts from ability byte3 and applies equipped-ability/raw-flag/save-variable modifiers; actual action execution subtracts result from resource or passes damage callback; no resource units named.

Reviewed reason:

> Starts from ability byte3 and applies equipped-ability/raw-flag/save-variable modifiers; actual execution subtracts the result from a resource or passes the amount to BattleCalc function0x4002; resource units and that script function's operation category remain unnamed.

The author's prior bb110 correction remains authoritative and unchanged:02113afc sets surplus r1=1 and literal-BX tail-calls the roster predicate; it is not predicate-callback registration. The early root44 table is an unapproved observation and retains its old reason/hash. Apply the final reviewed34 table with this additive precision erratum, never the early observation.

Original TSV SHA256: `ddaf6adaf38392f78e1ac056ecfa824147b89a2fa72f0137009edfeac3a94ecd`.
Reviewed TSV SHA256: `b5a78d367bbd9b5f3cd886de3a41ac5aa49283bbe5214cbe2bb13086bcd9d519`.

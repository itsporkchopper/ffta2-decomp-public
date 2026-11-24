# UnitExtra01 independent reason erratum

The frozen author package remains unchanged. Apply only `unit_extra_01_reviewed.tsv`; all25 kind/old/name/action tuples and their order equal the original. Exactly two reasons change; no names, declarations, expressions or behavior change.

`Unit_InitRecord` initializes common template/type/name/header fields before testing compact flag0x40. Compact records return at that point, before `func_020b92c4` equipment setup and later derived fields. The preserved0x8000 configuration flag controls clearing, not this early-return distinction. The caller-owned configuration view and original hidden-r0 template lookup stay exact.

`Unit_PlaceInBattle` writes slot+8/+9/+0xa and calls the first-free18-pointer inserter. `Unit_GetTilePosition` and `Unit_GetDirection` round-trip those bytes on their no-actor fallback; an existing actor can supply different actor state until later caller-owned synchronization. Actual callers02069cbc,0206b928 and02097a24 subsequently create/synchronize actors. No immediate actor synchronization, successful insertion into a full table, uniqueness or slot-failure handling is implied.

The JSON companion pins both TSV hashes, exact old/new reasons, original source and ROM envelopes, getter models and incoming caller expressions. The unified diff contains only these two fifth-column replacements. Original author report/evidence and all16484 inventory entries remain byte-exact.

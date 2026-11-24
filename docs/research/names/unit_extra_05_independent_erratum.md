# Mandatory UnitExtra05 independent erratum

Use `unit_extra_05_independent_reviewed.tsv` for acceptance/application. The author original25 table and every original author artifact remain unchanged.

Two names are explicitly corrected: `UnitActor_UpdateInstanceTileGrayscale` → `UnitActor_UpdateInstanceTileVertexColorMode` (02059798),and `UnitActor_SetTileGrayscaleUpdatesEnabled` → `UnitActor_SetTileVertexColorUpdatesEnabled` (02059a48). Actual callback flag propagation into SpriteAnim_Draw/SpriteAnimLayer_Draw establishes equal RGB **vertex-color** packing. It does not prove that colored texture pixels become grayscale. Every broader grayscale-rendering claim in the historical author prose is superseded by this distinction. The mode/flag/source behavior is unchanged.

Four reason rows are corrected:5902c binding-mode loader can succeed on sentinel hide/clear/no-current paths;622f8 override requires both raw0x20-clear and nonzero caller input and zero override falls back;59798 describes the vertex-color operation;59a48 writes callbackData only on enable and preserves its existing word on disable,including first-time disable. No source,ABI,type,flag,field or control repair is proposed.

All25 kind/old/action/order values remain unchanged;exactly two name columns and four reason columns differ. Full original/reviewed rows and both hashes are in the additive JSON companion. The original20 b7f5 and original25 66f9 snapshots,their narrowing/error-classification chronology,and all eight held rows must remain preserved. No canonical historical drop is reopened.

Original TSV SHA256: `c2c4e3169049b1b36fe9ed518bad5113b3089da68556e9f6110aa67455efbeaa`. Reviewed TSV SHA256: `cebcc14cf782b16295e14f1f886298b81a970e7a9f77e6c02e47e91029ca24e8`.

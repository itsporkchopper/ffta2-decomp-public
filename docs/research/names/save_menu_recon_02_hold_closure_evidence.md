# Additive closure of the Save Menu status-wrapper hold

A conservative whole-operation name is supported: `func_ov009_02134c7c` → `SaveMenu_ShowMessageAndSetStatus`. Status is deliberately the opaque signed control byte, not a decoded error/success/abort category. This is a separate one-row proposal for independent review. The original2+hold table e6d01b48 and all23 original artifacts stay unchanged.

All qualified references to getter0210cea4 were screened across21 module tables. Only two exist, both in current SaveMenu_Shutdown. Original physical BL words target that getter and each is followed by CMP r0,#2. Neither tests1. No other C reference to the getter escapes that owner.

The shared record's automatic interval is021325e4..021325f0. All14 qualified direct references use its base; no interior target exists. Every reference's complete matched current body is now certified and read. Only the signed getter0210cea4 and truncating setter0210ceb4 touch byte+2. Other accessors use bytes0,1,3,4, or the buffer pointer+8; none alias that control byte. The bytes between declared views remain unclassified, and this packet proposes no data owner name or boundary.

The setter has8 qualified call sites. The already certified Save Menu flows initialize0, write0, load2, cancel3; this wrapper writes1 after its message helper returns. Two additional writer owners(main020898e8 and overlay14 SaveWrite_WriteSlot) remain unexamined and receive no semantic claims. They are not required to describe the wrapper's actual status assignment and do not establish what1 means.

The earlier hold required a meaning for1 and an external completion consumer. The complete reference closure shows that demanding a decoded enum would be stronger than the proposed name: the wrapper's whole action is a proved blocking message followed by assignment of the control code used by menu cleanup. The field role is now isolated; the enum1 meaning remains explicitly unresolved. No claim that the original enum gap itself closed is made.

Exact original hold row/row hash, frozen table/metadata hashes and the new12 current brief inputs are retained in proofs.json. The new candidate changes only2 C files/3 identifier tokens and one owner path, with exact inverse and no other byte changes. Its original incomplete C context declaration, u32 message argument, callback timing and underlying message opener r0 ABI remain. No compiler/native/cache/Git/production/source-variant action occurred.

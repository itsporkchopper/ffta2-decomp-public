# GameUnresolved01 independent reason erratum

The frozen original package remains unchanged. The reviewed TSV preserves all13 old/new symbols, actions and order; only reasons on rows1 and13 differ.

1. Inventory_AdjustQuantity calls the existing compactor when owned byte3 is nonpositive. The compactor returns immediately when the group contains zero positive byte3 counts (original ARM020f12e4/e8), so an unconditional claim that it removes empty entries overstates its behavior. The reviewed reason records that early return.
2. ItemSelect_SetItemSelectable passes c==0 to the mask1 setter. Every nonzero input clears the mask, including negative inputs; the reviewed reason says “Nonzero” in place of “Positive.” The global bypass and independent mask2 remain explicit.

Original TSV SHA256: `c08e8d75bf7a6eaf64845990f202df52168a005069e4441e46dfb8ceb4cc5e87`.
Reviewed TSV SHA256: `92886580c1cc817f40dbad946b673f065ae5f55dc5df05ccad5474f7b704dc2a`.

Apply the reviewed input only. Preserve the original author report and link this additive erratum.

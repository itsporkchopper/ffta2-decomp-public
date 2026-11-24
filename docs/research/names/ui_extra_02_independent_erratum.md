# UIExtra02 required reason correction

The 25 proposed names, kinds, actions and order are unchanged. Only `func_020b1a94`’s fifth-column reason is corrected. The frozen original TSV and evidence remain historical records.

The original reason says the parentless prefix is sorted before parented entries are appended. Actual source and original ARM first collect the parentless prefix, save its count at `0x020b1b04`, then append parented entries at `0x020b1b1c..0x020b1b50`. The sort call occurs afterward at `0x020b1b70`, using only the saved prefix count. The final ordered array still contains the sorted parentless prefix followed by parented entries.

The additive insertion finalizer at `0x0208a6ec` copies an entry into temporary storage, shifts preceding entries while the actual comparator is negative, then inserts it. Its three `MI_CpuCopy8` calls use physical r0=source, r1=destination, r2=byte count. The original quicksort and finalizer remain unchanged.

Original TSV SHA-256: `dcaeb2b8f97b019010545f63411abfa29054336b475fa81cccbb43712f903569`. Reviewed TSV SHA-256: `4e44fd467dc6eaa2d762c5ae461d1fedfe335d25edcb5a3c68061e4c03209a90`. Only the reviewed TSV is approved for later application after the independent final verdict. The original evidence operation paragraph must be read with this correction. No code, ABI or ownership change is proposed.

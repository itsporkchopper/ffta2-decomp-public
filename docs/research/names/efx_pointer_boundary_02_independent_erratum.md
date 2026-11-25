# Additive sequence-table reason precision

The frozen six-row proposal and boundary contract remain unchanged. Only row1's reason is clarified in the independently reviewed table: the resource-group member contains a count and128 **descriptor pointers**, not128 inline descriptor objects. Its inline span is4+128*4=0x204 bytes at group+0x1c,ending at+0x220. GetOrCreate separately allocates0x6c-byte descriptors; BindDescriptor installs archive-backed descriptor pointers.

The four-byte global name `gEfxCurrentSequenceResourceTable` is supported. All six kind/old/new/action tuples, row order, boundary bytes and writer bytes are unchanged. The existing installed dsd preview therefore remains applicable without replay. The exact original/reviewed rows and original contract role are pinned in the companion JSON. No source, type, prototype, logic, ABI, allocation or runtime bound changes.

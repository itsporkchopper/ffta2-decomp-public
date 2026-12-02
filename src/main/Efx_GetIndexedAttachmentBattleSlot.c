#include "efx_attachment_slots.h"
typedef struct { u8 pad0[0x10]; u8 initialInputBytes[0x1df]; u8 attachmentScanCount; u8 pad[2]; u16 b : 9; u16 useSharedAttachmentSlots : 1; } EfxIndexedAttachmentInstanceView;
extern EfxIndexedAttachmentInstanceView *gEfxCurrentInstance;
extern struct { u8 pad[0x1e8]; s32 sharedAttachmentSlotCount; } gEfxContextInstanceByte3Copy;
extern s32 gEfxFirstExternalInputValue[];
extern s32 Util_ZeroToOne(s32 a);
s32 Efx_GetIndexedAttachmentBattleSlot(s32 attachmentIndex)
{
    s32 battleSlot;
    if (gEfxCurrentInstance->useSharedAttachmentSlots == 0) {
        if (attachmentIndex == -1) {
            battleSlot = Util_ZeroToOne(gEfxCurrentInstance->initialInputBytes[0]);
            if (battleSlot == -1) return -1;
            return battleSlot;
        }
        battleSlot = Util_ZeroToOne(gEfxCurrentInstance->initialInputBytes[attachmentIndex]);
        if (battleSlot == -1) return -1;
        return battleSlot;
    }
    if (attachmentIndex == -1) attachmentIndex = 0;
    if (attachmentIndex >= gEfxContextInstanceByte3Copy.sharedAttachmentSlotCount) return -1;
    battleSlot = Util_ZeroToOne(gEfxFirstExternalInputValue[attachmentIndex]);
    if (battleSlot == -1) return -1;
    return battleSlot;
}

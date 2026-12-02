#include "efx_attachment_slots.h"
typedef struct { u8 pad0[8]; u8 primaryAttachmentSlotCode; u8 pad[0x1e9]; u16 b : 9; u16 useSharedAttachmentSlots : 1; } EfxAttachmentInstanceView;
extern EfxAttachmentInstanceView *gEfxCurrentInstance;
extern s32 gEfxContextInstanceByte3Copy[];
extern s32 Util_ZeroToOne(s32 a);
s32 Efx_GetAttachmentBattleSlot(s32 unusedAttachmentIndex)
{
    s32 battleSlot;
    if (gEfxCurrentInstance->useSharedAttachmentSlots == 0) {
        battleSlot = Util_ZeroToOne(gEfxCurrentInstance->primaryAttachmentSlotCode);
        if (battleSlot == -1) return -1;
        return battleSlot;
    }
    battleSlot = Util_ZeroToOne(gEfxContextInstanceByte3Copy[0xe4 / 4]);
    if (battleSlot == -1) return -1;
    return battleSlot;
}

#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Q;

typedef struct {
    Q *q;
    u8 pad4[0x66 - 4];
    u16 h66;
} P;

extern void ItemMenu_ReleaseEquipmentItemState(u32);
extern s32 ItemMenu_GetBuyPrice(u32);
extern void ItemMenu_ApplyEquipmentCostAdjustment(s32);

void PartyMenu_ReleaseChangedEquipmentItem(P *p, s32 idx, s32 flag) {
    Q *q = p->q;
    u32 h;
    if (q == 0) {
        return;
    }
    if (!(p->h66 & (u16)(1 << idx))) {
        return;
    }
    h = q->h44[idx];
    if (h >= 1 && h <= 0x19b) {
        ItemMenu_ReleaseEquipmentItemState(h);
        if (flag != 0) {
            ItemMenu_ApplyEquipmentCostAdjustment(-ItemMenu_GetBuyPrice(h));
        }
    }
}

#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    s8 pad0[2];
    s8 b2;
} I;

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Q;

typedef struct {
    Q *q;
    u8 pad4[0x5c - 4];
    u16 h5c[5];
    u16 h66;
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x608 - 0xc];
    s8 cnt;
} Self;

extern I *Inventory_FindEntry(u32);
extern void Inventory_AdjustQuantity(u32, s32);

void PartyMenu_ReconcileEquipmentCounts(Self *self) {
    P *p;
    Q *q;
    s32 i;
    s32 j;
    u16 g;
    u16 h;
    I *it;
    i = 0;
    goto c1;
b1:
    p = self->arr[i];
    q = p->q;
    if (q != 0) {
        j = 0;
        goto c2;
    b2:
        if (p->h66 & (u16)(1 << j)) {
            h = p->h5c[j];
            if (h >= 1 && h <= 0x19b) {
                it = Inventory_FindEntry(h);
                if (it->b2 > 0) {
                    it->b2 = it->b2 - 1;
                }
            }
            g = q->h44[j];
            if (g >= 1 && g <= 0x19b) {
                Inventory_AdjustQuantity(g, 1);
                it = Inventory_FindEntry(g);
                if (it->b2 < 0x63) {
                    it->b2 = it->b2 + 1;
                }
            }
        }
        j++;
    c2:
        if (j < 5) goto b2;
        p->h66 = 0;
    }
    i++;
c1:
    if (i < self->cnt) goto b1;
}

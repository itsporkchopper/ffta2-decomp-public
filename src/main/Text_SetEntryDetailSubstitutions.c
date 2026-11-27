#include "types.h"
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad9;
    u16 fa;
    u8 fc;
    u8 padd;
    u16 fe;
    u8 f10;
    u8 pad11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
    u8 f1a;
} P;
extern s32 gTextEntryDetailSubstitutionValue;
extern u16 data_02131bb2;
extern s32 data_02131bac;
extern u16 data_02131bb0;
extern s32 data_02131ba8;
extern u16 data_02131ba6;
extern s32 data_02131b9c;
extern u16 data_02131ba4;
extern s32 data_02131b98;
extern u16 data_02131ba2;
extern s32 data_02131b94;
extern u16 data_02131ba0;
extern s32 data_02131b90;
extern s32 Inventory_GetOwnedMinusEquippedCount(u32);
void Text_SetEntryDetailSubstitutions(P *p)
{
    s32 a;
    s32 b;
    if (p->f4 != -1) gTextEntryDetailSubstitutionValue = p->f4;
    if (p->f8 >= 1) {
        data_02131bb2 = p->fa + 0x2af8;
        a = p->fc;
        b = a - Inventory_GetOwnedMinusEquippedCount(p->fa);
        if (b <= 0) b = a;
        data_02131bac = b;
    }
    if (p->f8 >= 2) {
        data_02131bb0 = p->fe + 0x2af8;
        a = p->f10;
        b = a - Inventory_GetOwnedMinusEquippedCount(p->fe);
        if (b <= 0) b = a;
        data_02131ba8 = b;
    }
    if (p->f12 >= 1) {
        data_02131ba6 = p->f13 + 0x429b;
        data_02131b9c = p->f14;
    }
    if (p->f12 >= 2) {
        data_02131ba4 = p->f15 + 0x429b;
        data_02131b98 = p->f16;
    }
    if (p->f12 >= 3) {
        data_02131ba2 = p->f17 + 0x429b;
        data_02131b94 = p->f18;
    }
    if (p->f12 >= 4) {
        data_02131ba0 = p->f19 + 0x429b;
        data_02131b90 = p->f1a;
    }
}

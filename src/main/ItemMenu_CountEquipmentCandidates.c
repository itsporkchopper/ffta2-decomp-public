#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
} G;

typedef struct {
    u16 h;
    u8 b2;
    u8 b3;
} T;

extern G gItemMenuControlStateStorage;
extern s32 ItemMenu_BuildItemList(u16 *buf, u32 i);
extern void Unit_CheckEquipmentCandidate(u32 a, T *t, u32 b, u32 *res);

u32 ItemMenu_CountEquipmentCandidates(u32 a, u8 b)
{
    s32 i;
    s32 j;
    u32 cnt;
    s32 n;
    u32 res;
    T t;
    u16 buf[0x100];
    cnt = 0;
    gItemMenuControlStateStorage.fc = a;
    i = 0;
    gItemMenuControlStateStorage.f10 = b;
    goto cond1;
body1:
    n = ItemMenu_BuildItemList(buf, i & 0xff);
    j = 0;
    goto cond2;
body2:
    t.h = buf[j];
    t.b2 = 0;
    t.b3 = 1;
    Unit_CheckEquipmentCandidate(a, &t, b, &res);
    j++;
    if (res != 0) cnt = (u16)(cnt + 1);
cond2:
    if (j < n) goto body2;
    i++;
cond1:
    if (i < 7) goto body1;
    return cnt;
}

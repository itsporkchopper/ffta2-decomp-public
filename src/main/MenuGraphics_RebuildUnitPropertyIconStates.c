#include "types.h"
typedef struct { u8 p[0x6b8]; u32 f6b8; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
typedef struct { u8 f0, f1, f2, f3, f4; u8 p[0xd]; u8 f12; } O;
extern void *Unit_GetProperty(u32 a, u32 b);
extern void MI_CpuCopy8(void *s, void *d, u32 n);
extern void MI_CpuFill8(void *d, u32 v, u32 n);
extern O *ItemData_GetRecord(u32 id);
extern s32 ItemData_IsWeapon(u32 id);
extern void MenuGraphics_ApplyItemPropertyIconState(O *o);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_RebuildUnitPropertyIconStates(u32 a, s32 b)
{
    s32 i;
    u16 *q;
    u8 buf[9];
    if (a == 0) return;
    if (b == 0 && a == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6b8) return;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6b8 = a;
    MI_CpuCopy8(Unit_GetProperty(a, 0x13), gMenuGraphicsUnitPropertyIconStates, 9);
    q = Unit_GetProperty(a, 0x25);
    i = 0;
    goto c1;
b1:
    {
        O *o = ItemData_GetRecord(q[i]);
        if (q[i] != 0 && o != 0) {
            u32 f = o->f12;
            if (f >= 1 && f <= 0x27) MenuGraphics_ApplyItemPropertyIconState(o);
        }
    }
    i++;
c1:
    if (i < 5) goto b1;
    MI_CpuFill8(buf, 0, 9);
    i = 0;
    goto c2;
b2:
    {
        O *o = ItemData_GetRecord(q[i]);
        if (q[i] != 0 && o != 0 && ItemData_IsWeapon(q[i]) == 0) {
            if (o->f4 != 0) buf[o->f4] = 1;
        }
    }
    i++;
c2:
    if (i < 5) goto b2;
    i = 0;
    goto c3;
b3:
    if (buf[i] == 1) {
        if (gMenuGraphicsUnitPropertyIconStates[i] <= 1) gMenuGraphicsUnitPropertyIconStates[i] = 2;
    }
    i++;
c3:
    if (i < 9) goto b3;
}

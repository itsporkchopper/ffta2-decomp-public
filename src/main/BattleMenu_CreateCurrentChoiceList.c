#include "types.h"
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 UiTextPanel_GetStateById(s32 a);
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern u32 Obj_CreateListWindow(void *p, u8 *q);
extern void Obj_DisableChoiceById(u32 a, s32 b);
extern void Obj_SetCancelKeyMaskById(u32 a, s32 b);
extern void Obj_SetCurrentById(u32 a);
extern s32 BitArray_Test(u8 *p, s32 i);
extern s32 (*const gBattleMenuChoiceBuilders[])(void *self, void *w, u8 *b);
extern struct { u16 h; u16 p; } gBattleMenuFirstRememberedChoiceValue[];
extern struct { u8 b; u8 p[3]; } gBattleMenuFirstRememberedChoiceDisplayRow[];
typedef struct {
    u8 pad0[0x5ac];
    u32 f5ac;
    u8 pad1[0x7de - 0x5b0];
    u16 h7de;
} Dummy;
typedef struct {
    u8 pad0[0x84];
    u32 f84;
    u8 pad1[0x5ac - 0x88];
    u32 f5ac;
    u8 pad2[0x7de - 0x5b0];
    u16 h7de;
    u16 pad7e0;
} S;
typedef struct {
    u8 pad0[0x7e0];
    u32 lo : 8;
    u32 id : 7;
} IdBits;
typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    s16 h16;
    u8 pad18[3];
    u8 b1b;
    u8 b1c;
    u8 pad1d[3];
    u32 w20;
    u32 w24;
    u8 pad28[0x38 - 0x28];
    u8 b38;
    u8 pad39[0x48 - 0x39];
    union {
        u32 w;
        struct { u32 f0 : 1; } b;
    } w48;
} L;
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 BattleMenu_CreateCurrentChoiceList(u8 *self0, s32 flag)
{
    s32 sel;
    s32 idx;
    u8 *buf;
    u8 *p;
    s32 r6;
    L l;
    s32 r7;
    s32 i;
    s32 r2;
    s32 cnt;
    s32 r;
    r6 = 0xb0;
    p = self0;
    buf = p + 0x88;
    MI_CpuFill8(&l, 0, 0x4c);
    l.w20 = 0;
    l.w24 = 0;
    MI_CpuFill8(buf, 0, 0x510);
    buf[0x50c] |= 2;
    *(u32 *)(buf + 0x508) = 5;
    l.w4 = 1;
    l.w8 = 1;
    l.wc = 3;
    r = UiTextPanel_GetStateById(0x10);
    if (r == 0 || r >= 5) {
        UiTextPanel_Show(0, 0x10, 0x233b, 0);
    }
    if (((IdBits *)p)->id == 0) {
        r2 = UiTextPanel_GetStateById(0x20);
        if (r2 == 0 || r2 >= 5) {
            UiTextPanel_Show(0, 0x20, 0x23a4, 1);
            UiTextPanel_SetNormalBrightnessById(0x20, (*(u32 *)(p + 0x5ac) & 1) != 0);
            r6 = 0xa0;
        }
    }
    l.h14 = 0;
    l.h16 = r6 - 0xc4;
    cnt = gBattleMenuChoiceBuilders[((IdBits *)p)->id](p, &l, buf);
    if (flag == 0) l.w48.b.f0 = 1;
    l.w48.w |= 0xe;
    *(u16 *)(p + 0x7de) = cnt;
    sel = 0;
    r7 = 0;
    buf[0] = cnt;
    i = 0;
    goto c1;
b1:
    {
        r6 = ((IdBits *)p)->id;
        if (*(u16 *)(buf + i * 2 + 0x408) == gBattleMenuFirstRememberedChoiceValue[r6].h) {
            sel = i & 0xff;
            r7 = gBattleMenuFirstRememberedChoiceDisplayRow[r6].b;
            goto d1;
        }
        i++;
    }
c1:
    if (i < cnt) goto b1;
d1:
    l.b1b = sel;
    i = 0x48;
    l.b1c = r7;
    l.b38 = i;
    *(u32 *)(p + 0x84) = Obj_CreateListWindow(&l, buf);
    i = 0;
    goto c2;
b2:
    if (BitArray_Test(p + 0x3c4 + 0x400, i) != 0) Obj_DisableChoiceById(*(u32 *)(p + 0x84), i & 0xff);
    i++;
c2:
    if (i < cnt) goto b2;
    idx = ((IdBits *)p)->id;
    if (idx != 0xc && idx != 0xb && idx != 6) goto other;
    Obj_SetCancelKeyMaskById(*(u32 *)(p + 0x84), 2);
    goto fin;
other:
    Obj_SetCancelKeyMaskById(*(u32 *)(p + 0x84), 0x102);
fin:
    Obj_SetCurrentById(*(u32 *)(p + 0x84));
    return 1;
}

#include "types.h"
typedef struct S S;
struct S { u8 pad0[0x7c]; u8 b7c; u8 pad7d[3]; u16 h80; u16 h82; u8 b84; u8 b85; u16 h86[3]; u8 pad8c[4]; S *f90; S *f94[3]; u32 fa0; u32 fa4; };
extern u32 ResourceLoad_GetSoundPlayerByKey(u32 a, s32 b);
extern u32 ResourceLoad_GetItemIconTexture(u32 a);
extern void SndPlayer_Start(u32 a, s32 b);
extern void SndPlayer_FadeVolume(u32 a, s32 b, s32 c);
extern S *UiWindow_CreateItemRewardIndicator(u32 a);
extern s32 UiWindow_IsItemRewardRowLoadComplete(S *a);
extern S *UiWindow_CreateItemRewardRow(u8 a, u16 b, u32 c, u32 d);
extern void UiWindow_RequestItemRewardRowHide(S *a, u32 b);
extern S *UiObj_DestroyIfClosed(S *a);
extern void UiObj_HideTree(S *a);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);

static inline s32 done(S *p)
{
    if (p != 0) return p->b7c == 4;
    return 1;
}

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void UiWindow_UpdateItemRewardList(S *o)
{
    s32 i;
    s32 nn;
    u32 r6;
    u32 r4;
    u8 sa;
    u8 sb;
    if (o->b7c >= 6) return;
    if (o->h80 < 0xffff) o->h80 = o->h80 + 1;
    if (o->h82 != 0) o->h82 = o->h82 - 1;
    if (o->h82 != 0) return;
    switch (o->b7c) {
    case 3:
        if (o->f90 == 0) {
            SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(o->fa4, 0x2f), 0);
            o->h80 = 0;
            o->f90 = UiWindow_CreateItemRewardIndicator(o->fa0);
            o->h82 = 0x10;
            return;
        }
        if (o->b84 != 0) {
            if (UiWindow_IsItemRewardRowLoadComplete(o->f94[o->b84 - 1]) == 0) return;
        }
        r4 = ResourceLoad_GetItemIconTexture(o->fa4);
        o->f94[o->b84] = UiWindow_CreateItemRewardRow(o->b84, o->h86[o->b84], r4, o->fa0);
        o->b84++;
        if (o->b84 != o->b85) {
            o->h82 = 8;
            return;
        }
        o->h82 = 0x3c;
        o->h82 = o->h82 - 0x10;
        o->h82 = o->h82 - ((o->b85 - 1) << 3);
        o->b7c = 4;
        break;
    case 4:
        if (done(o->f90) == 0) return;
        i = 0;
        goto c1;
    b1:
        if (done(o->f94[i]) == 0) goto e1;
        i++;
    c1:
        nn = o->b85;
        if (i < nn) goto b1;
    e1:
        if (i < nn) return;
        r6 = Pad_GetPressed();
        r4 = Touch_GetFlags();
        if (Touch_GetPos(&sa, &sb) != 0) {
            if (r4 & 2) r6 = 3;
        }
        if ((r6 & 3) == 0) return;
        if (o->f90 != 0) UiObj_HideTree(o->f90);
        i = 0;
        r6 = 0;
        goto c2;
    b2:
        UiWindow_RequestItemRewardRowHide(o->f94[i], r6);
        i++;
    c2:
        if (i < o->b85) goto b2;
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(o->fa4, 0x2f), 0x1e, 0);
        o->h82 = 0x1e;
        o->b7c = 5;
        break;
    case 5:
        if (o->f90 != 0) {
            o->f90 = UiObj_DestroyIfClosed(o->f90);
            if (o->f90 != 0) return;
        }
        i = 0;
        goto c3;
    b3:
        if (o->f94[i] != 0) {
            o->f94[i] = UiObj_DestroyIfClosed(o->f94[i]);
            if (o->f94[i] != 0) goto e3;
        }
        i++;
    c3:
        if (i < o->b85) goto b3;
    e3:
        if (i < o->b85) return;
        UiObj_HideTree(o);
        break;
    }
}

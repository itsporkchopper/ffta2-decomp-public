#include "types.h"
#pragma opt_lifetimes off

typedef struct R {
    u8 pad0[4];
    s16 s4;
    s16 s6;
    u16 u8;
    u16 ua;
} R;

typedef struct F {
    u8 pad0[8];
    u32 flags;
} F;

typedef struct G {
    u8 pad[0x1c];
    u32 f1c;
    u8 pad20[0x5d0 - 0x20];
    u32 f5d0;
    u32 f5d4;
} G;

extern G *gWorldMapMiniRuntimeState;
extern s8 data_021318a6;
extern R *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);
extern void UiObj_SetDrawPriority(void *, u32);
extern F *UiElement_FindById(void *, u32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 func_020e88e8(s32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiText_SetString(void *, u32, u32);
extern void Msg_GetString(u32, u32 *, u32 *);
extern u32 Text_GetNextSegment(u32);

s32 WorldMapMini_HandleAreaInfoWindowMessage(u8 *a, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        F *f;
        u32 g = gWorldMapMiniRuntimeState->f1c;
        if (a == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(a + 0x24, g, 4, a);
        }
        UiObj_SetRect(a, r->s4, r->s6, r->u8, r->ua);
        UiObj_SetDrawPriority(a, 0x64);
        f = UiElement_FindById(a + 0x24, 3);
        f->flags &= ~0x400000;
        f = UiElement_FindById(a + 0x24, 2);
        f->flags |= 0x400000;
        UiObj_ShowTree(a);
        break;
    }
    case 8: {
        u32 v;
        s32 x;
        s32 y;
        u32 tmp[1];
        void *p;
        G *g2;
        x = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(data_021318a6));
        y = func_020e88e8(data_021318a6);
        if (y == 0x20 || x != 0) {
            v = 0x32e8;
        } else {
            v = y + 0x32c8;
        }
        UiText_SetMessage(UiElement_FindById(a + 0x24, 1), (u16)v, 0);
        g2 = gWorldMapMiniRuntimeState;
        if (g2->f5d0 != 0) {
            g2->f5d0 = 0;
            Msg_GetString((u16)gWorldMapMiniRuntimeState->f5d4, tmp, 0);
            UiText_SetString(UiElement_FindById(a + 0x24, 4), tmp[0], 0);
            p = UiElement_FindById(a + 0x24, 5);
            if (tmp[0] != 0) {
                tmp[0] = Text_GetNextSegment(tmp[0]);
            }
            UiText_SetString(p, tmp[0], 0);
            p = UiElement_FindById(a + 0x24, 6);
            if (tmp[0] != 0) {
                tmp[0] = Text_GetNextSegment(tmp[0]);
            }
            UiText_SetString(p, tmp[0], 0);
        }
        break;
    }
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}

#pragma opt_lifetimes reset

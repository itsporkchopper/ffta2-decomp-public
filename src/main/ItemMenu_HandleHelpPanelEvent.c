#include "types.h"

typedef struct { u32 f0; } M;
typedef struct { s16 x; s16 y; } Pt;
typedef struct { Pt p[4]; } Q;
typedef struct { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } P;

typedef struct {
    u8 pad0[0x24];
    u8 f24[0x80 - 0x24];
    s32 f80;
    u8 f84;
    u8 pad2[0xc8 - 0x85];
    s32 fc8;
} S;

typedef struct { u8 b0 : 1; } Fl;
typedef struct { u32 f0; s32 f4; } G;
typedef struct { u32 f0; u32 f4; G *f8; } H;

extern char abs_000023de[];
extern H data_02132410;
extern const Q data_0211b808;
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(S *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(S *, Q *);
extern s32 Heap_AllocById(u32, u32);
extern void func_02107854(u32, u32);
extern void func_0210a9e0(u32, u32);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, s32, u32);
extern void UiTextPanel_HideById(u32);
extern void UiObj_ShowTree(s32);
extern void Heap_FreeById(u32, s32 *);
extern void ItemMenu_UpdateItemHelp(S *);
extern s32 Stub_ReturnZero(S *, u32);

s32 ItemMenu_HandleHelpPanelEvent(S *self, M *msg)
{
    switch (msg->f0) {
    case 1: {
        P *p;
        Q q;
        u32 k = data_02132410.f4;
        if (self == 0) {
            p = 0;
        } else {
            p = UiElements_BuildFromLayout(self->f24, k, 5, self);
        }
        UiObj_SetRect(self, p->f4, p->f6, p->f8, p->fa);
        q = data_0211b808;
        UiObj_ConfigureTransitions(self, &q);
        self->f84 &= ~2;
        self->fc8 = -1;
        break;
    }
    case 3:
        if (self->fc8 == -1) self->fc8 = Heap_AllocById(1, 0x3200);
        if (data_02132410.f8 != 0) {
            if (data_02132410.f8->f4 != 2) {
                func_02107854(0, -0x4a);
            } else {
                func_0210a9e0(0, -0x4a);
            }
            UiTextPanel_SetGroupOffset(0, 0, 0);
            UiTextPanel_SetGroupOffset(2, 0, 0xad);
            UiTextPanel_Show(0, 0x4a, (s32)abs_000023de, 0);
        }
        if (self->f80 != 0) UiObj_ShowTree(self->f80);
        ((Fl *)&self->f84)->b0 = 1;
        break;
    case 5:
        self->f84 |= 2;
        break;
    case 8:
        ItemMenu_UpdateItemHelp(self);
        break;
    case 4:
        UiTextPanel_HideById(0x4a);
        self->f84 &= ~2;
        self->f84 &= ~4;
        break;
    case 6:
        if (self->fc8 != -1) {
            Heap_FreeById(1, &self->fc8);
            self->fc8 = -1;
        }
        UiTextPanel_SetGroupOffset(2, 0, 0);
        self->f84 |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

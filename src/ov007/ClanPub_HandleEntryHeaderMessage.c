#include "types.h"

typedef struct S {
    u8 pad0[0x24];
    u8 sub[0x58];
    u8 f7c;
    u8 pad7d[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 pad80 : 27;
    u8 f84;
    u8 f85;
    u8 f86;
    u8 pad87;
    u32 f88;
    u32 f8c;
    u32 f90;
} S;

typedef struct Msg {
    u32 type;
    u8 *data;
} Msg;

typedef struct R {
    u8 pad0[4];
    s16 s4;
    s16 s6;
    u16 u8;
    u16 u10;
} R;

typedef struct H16 { u16 v[8]; } H16;

extern u32 data_0212f28c;
extern u8 gClanPubEntryHeaderResourceLoadDescriptor[];
extern H16 data_ov007_0214226c;
extern u8 data_ov007_021428ac[];

extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern R *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void *UiElement_FindById(void *a, u32 b);
extern void UiNumber_SetValue(void *a, u32 b, u32 c);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiObj_SetRect(S *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ConfigureTransitions(S *a, void *b);
extern void UiObj_SetDrawPriority(S *a, u32 b);
extern void UiObj_ShowTree(S *a);
extern u32 func_020e51f0(u32 a, void *b);
extern void func_020dfe44(u32 a);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiObj_HideTree(S *a);
extern void UiObj_Destroy(S *a);
extern void func_020dff30(u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
extern u32 Stub_ReturnZero(S *a, u32 b);

u32 ClanPub_HandleEntryHeaderMessage(S *a, Msg *m)
{
    R *r;
    H16 buf;
    u8 *d;
    u8 flag;
    u32 v;
    switch (m->type) {
    case 1:
        d = m->data;
        a->f7c = 0x17;
        *(u32 *)((u8 *)a + 0x80) = 0;
        a->f84 = d[0];
        a->f85 = d[1];
        a->f86 = d[2];
        a->f8c = *(u32 *)(d + 4);
        a->f88 = 0;
        flag = 1;
        if (data_0212f28c != 0) {
            a->f88 = 1;
            flag--;
        }
        a->f90 = ResourceLoad_Start(gClanPubEntryHeaderResourceLoadDescriptor, flag, a);
        break;
    case 7:
        v = a->f8c;
        if (a == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(a->sub, v, 0x10, a);
        }
        UiNumber_SetValue(UiElement_FindById(a->sub, 0xd), 0, a->f85 + 1);
        UiNumber_SetValue(UiElement_FindById(a->sub, 0xf), 0, a->f86);
        UiText_SetMessage(UiElement_FindById(a->sub, 0xc), (u16)(a->f84 + 0xfa0), 0);
        UiObj_SetRect(a, r->s4, r->s6, r->u8, r->u10);
        buf = data_ov007_0214226c;
        UiObj_ConfigureTransitions(a, &buf);
        UiObj_SetDrawPriority(a, 0x65);
        UiObj_ShowTree(a);
        if (a->f88 == 0) {
            data_0212f28c = func_020e51f0(a->f90, data_ov007_021428ac);
        }
        func_020dfe44(0);
        UiTextPanel_SetGroupOffset(2, 0, 0x2c);
        break;
    case 5:
        a->b0 = 1;
        break;
    case 8:
        if (a->b1 != 0) {
            UiObj_HideTree(a);
            a->b1 = 0;
        }
        break;
    case 6:
        a->b3 = 1;
        if (a->b4 != 0) {
            UiObj_Destroy(a);
        }
        break;
    case 2:
        func_020dff30(0);
        if (a->f88 == 0) {
            data_0212f28c = 0;
        }
        if (a->f90 != 0) {
            ResourceLoad_RequestDestroy(a->f90);
            a->f90 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}

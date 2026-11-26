#pragma opt_common_subs off
#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} O;

extern u32 func_ov007_021361d8(u32 a);
extern u8 *func_020cb288(u32 a);
extern O *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(O *o, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(O *o, u8 a);
extern void UiNumber_SetValue(O *o, u32 a, u32 b);
extern u32 func_020f4f08(u32 a);
extern u32 func_020f4f30(u32 a);
extern u32 func_020f5054(u32 a);
extern u32 func_020f4f40(u32 a, u32 b);
extern u32 SaveData_GetFlag(u32 a);
extern void UiNumber_UpdateDigitImages(O *o, u32 a, u32 b, u32 c, u32 d);
extern void UiImage_SetTextureRectIndex(O *o, u32 a);
extern u8 data_ov007_02142780[];
extern u8 data_ov007_02142970[];
extern u32 data_ov007_02142974;

#define G(id) UiElement_FindById(a + 0x24, id)

#pragma opt_strength_reduction off
void MenuWidget_UpdateEntryPanelTextAndNumbers(u8 *a, s32 b)
{
    u32 r4;
    O *t;
    u8 *r5;
    O *o;
    u32 i;

    switch (func_ov007_021361d8(a[0x84])) {
    case 0:
        r5 = func_020cb288(*(u16 *)(a + 0x86));
        if (r5 == 0) {
            return;
        }
        o = G(0x2f);
        o->f = b;
        if (b != 0) {
            UiText_SetMessage(o, (u16)(*(u16 *)(a + 0x86) + 0x1770), 0);
        }
        t = G(0x30);
        UiElement_SetVisibleWithChildren(t, b);
        if (b != 0) {
            UiNumber_SetValue(t, 0, r5[2]);
        }
        i = 0;
        goto c1;
b1:
        G(data_ov007_02142780[i])->f = b;
        i++;
c1:
        if (i < 3) goto b1;
        if (b != 0) {
            if (data_ov007_02142970[0] != 2) {
                if (func_020f4f08(*(u16 *)(a + 0x86)) == 2) {
                    r4 = r5[0x10];
                } else {
                    r4 = func_020f4f30(*(u16 *)(a + 0x86));
                }
                if (r4 != 0) {
                    UiNumber_UpdateDigitImages(G(0x39), 0x18, 3, 0, r4);
                } else {
                    i = 0;
                    goto c2;
b2:
                    UiImage_SetTextureRectIndex(G(data_ov007_02142780[i]), 0x23);
                    i++;
c2:
                    if (i < 3) goto b2;
                }
                UiElement_SetVisibleWithChildren(G(0x40), 0);
            } else {
                r4 = (u8)func_020f5054(*(u16 *)(a + 0x86));
                UiNumber_SetValue(G(0x4d), 0, r4);
                UiElement_SetVisibleWithChildren(G(0x38), 0);
            }
        }
        r5 = 0;
        o = G(0x3c);
        o->f = (u32)r5;
        switch (a[0x84]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            t = G(0x33);
            UiElement_SetVisibleWithChildren(t, b);
            if (b != 0) {
                UiNumber_SetValue(t, (u32)r5, func_020f4f40(*(u16 *)(a + 0x86), *(u32 *)(data_ov007_02142970 + 4)));
            }
            break;
        }
        o = G(0x3f);
        if (b == 0) {
            r5 = (u8 *)(r5 && 0);
        } else {
            r5 = (u8 *)SaveData_GetFlag((u16)(*(u16 *)(a + 0x86) + 0x2e0));
        }
        o->f = (u32)r5;
        return;
    case 1:
        o = G(0x2f);
        o->f = b;
        if (b != 0) {
            UiText_SetMessage(o, (u16)(*(u16 *)(a + 0x86) + 0x1f40), 0);
        }
        UiElement_SetVisibleWithChildren(G(0x40), 0);
        return;
    case 2:
        o = G(0x2f);
        o->f = b;
        if (b != 0) {
            UiText_SetMessage(o, (u16)(*(u16 *)(a + 0x86) + 0x2710), 0);
        }
        UiElement_SetVisibleWithChildren(G(0x40), 0);
        return;
    default:
        return;
    }
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
#pragma opt_propagation reset

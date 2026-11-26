#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    volatile u32 f : 1;
    u32 hi : 9;
} O;

typedef struct Q {
    u32 a;
    u8 *p;
} Q;

extern u8 *func_020cb288(u32 a);
extern O *UiElement_FindById(void *a, u32 b);
extern void UiImage_SetTextureRectIndex(O *o, u32 a);
extern void UiImage_SetPaletteIndex(O *o, u32 a);
extern void MenuWidget_SetElementListVisibility(u8 *a, u8 *b, u32 c, u32 d);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 a);
extern u8 (gMenuWidgetPanelImagePresets)[];
extern u8 (gMenuWidgetPanelImageElementIds)[];
extern Q (gMenuWidgetPanelVisibilityPresets)[][3];
extern u8 (data_ov007_02142770)[];
extern u8 (data_ov007_02142778)[];
extern u8 (data_ov007_02142970)[];

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define G(id) UiElement_FindById(a + 0x24, id)

void MenuWidget_UpdateEntryPanelImages(u8 *a, s32 b)
{
    u32 z;
    O *o;
    O *r4;
    Q *q;
    s32 p9;
    u8 *t;
    s32 i;
    s32 r5;
    u32 r6;

    r5 = a[0x84];
    if (r5 == 4) {
        if (func_020cb288(*(u16 *)(a + 0x86))[0] == 4) {
            r5 = 6;
        }
    }
    i = 0;
    t = gMenuWidgetPanelImageElementIds;
    goto c1;
b1:
    p9 = (s32)(gMenuWidgetPanelImagePresets + r5 * 4);
    o = G(t[i]);
    if (b != 0) {
        u32 x = *(u8 *)(i + p9);
        switch (x) {
        case 0xfe:
            o->f = 1;
            break;
        case 0xff:
            o->f = 0;
            break;
        default:
            o->f = 1;
            UiImage_SetTextureRectIndex(o, x);
            break;
        }
    } else {
        o->f = 0;
    }
    i++;
c1:
    if (i < 4) goto b1;
    q = gMenuWidgetPanelVisibilityPresets[r5];
    i = 0;
    z = i;
    goto c2;
b2:
    {
        u8 *descriptor = q[i].p;
        u32 flag = b != 0 ? q[i].a : z;
        u32 count = descriptor[0];
        descriptor += 2;
        MenuWidget_SetElementListVisibility(a, descriptor, count, flag);
    }
    i++;
c2:
    if (i < 3) goto b2;
    G(0x3f)->f = 0;
    r4 = G(0x3e);
    switch (r5) {
    case 0: case 7:
        r5 = 0;
        break;
    default:
        r6 = MenuWidget_GetEntryDisplayVariant(*(u16 *)(a + 0x86));
        if (r6 == 0) r5 = 0; else r5 = 1;
        break;
    }
    r4->f = r5;
    if (r5 != 0) {
        UiImage_SetTextureRectIndex(r4, data_ov007_02142770[r6]);
        UiImage_SetPaletteIndex(r4, data_ov007_02142778[r6]);
    }
    o = G(gMenuWidgetPanelImageElementIds[0]);
    { s32 fl; switch (r5) { default: fl = 0; break; case 0: fl = 1; } o->f = fl; }
    if (data_ov007_02142970[0] == 2) {
        G(0x3d)->f = 0;
    }
}

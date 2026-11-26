#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} O;
extern O *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(O *o, u32 a, u32 b);
extern void UiText_Clear(O *o);
extern void UiImage_QueueTextureUpload(O *o, u32 a, u32 b, u32 c);
extern void UiImage_SetPaletteIndex(O *o, u32 a);
extern void UiImage_SetTextureRectIndex(O *o, u32 a);
extern void UiElement_SetVisibleWithChildren(O *o, u8 a);
extern void UiNumber_SetValue(O *o, u32 a, u32 b);

#define G(id) UiElement_FindById(a + 0x24, id)

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void MenuWidget_UpdateEntryGroupDisplay(u8 *a, s32 mode, u8 *e, u8 *tbl, s32 flag)
{
    u8 *list;
    O *o;
    O *o4;
    O *ob;
    O *oc;
    u16 text;
    u8 pal;
    s32 r5;
    s32 i;
    s32 off;

    o = G(*(u16 *)e);
    if (flag != 0) {
        UiText_SetMessage(o, *(u16 *)(e + 2), 0);
    } else {
        UiText_Clear(o);
    }
    i = 0;
    goto cond;
body:
    list = e + 8;
    off = i * 10;
    if (*(u16 *)(list + off) == 0xffff) return;
    o4 = G(*(u16 *)(list + off));
    ob = G(*(u16 *)(e + off + 0xa));
    oc = G(*(u16 *)(e + off + 0xc));
    r5 = 1;
    if (i < tbl[0]) {
        switch (mode) {
        case 0:
            pal = (a + i)[0x2e4];
            UiImage_QueueTextureUpload(o4, (u8)i, *(u32 *)(a + 0x2e8) + (i + 4) * 0x80, 0x80);
            UiImage_SetPaletteIndex(o4, pal);
            UiImage_SetTextureRectIndex(o4, (u8)i);
            text = (u16)(*(u16 *)(e + 4) + *(u16 *)(tbl + i * 4 + 2));
            break;
        case 1:
            text = 0xffff;
            o = G(*(u16 *)(e + off + 0xe));
            o4->f = (flag != 0) ? r5 : 0;
            if (flag != 0) {
                pal = 8;
                if ((tbl + i * 4)[4] != 0) {
                    pal = 0xb;
                }
                UiImage_SetPaletteIndex(o, pal);
            }
            o = G(*(u16 *)(e + off + 0x10));
            UiElement_SetVisibleWithChildren(o, ((tbl + i * 4)[4] != 0 && flag != 0) ? 1 : 0);
            break;
        case 2:
            r5 = 0;
            text = (u16)(*(u16 *)(e + 4) + *(u16 *)(tbl + i * 4 + 2));
            break;
        }
    } else {
        r5 = 0;
        text = 0x4281;
    }
    o4->f = r5;
    if (flag != 0 && text != 0xffff) {
        UiText_SetMessage(ob, text, 0);
    } else {
        UiText_Clear(ob);
    }
    r5 = 1;
    if ((tbl + i * 4)[4] == 0) {
        r5 = 0;
    } else if ((tbl + i * 4)[4] == 0xff) {
        r5 = 0;
    }
    UiElement_SetVisibleWithChildren(oc, r5);
    if (r5 != 0) {
        UiNumber_SetValue(oc, 0, (tbl + i * 4)[4]);
    }
    i++;
cond:
    if (i < e[6]) goto body;
}

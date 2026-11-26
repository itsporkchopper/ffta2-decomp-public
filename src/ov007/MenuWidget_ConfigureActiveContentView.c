#include "types.h"
typedef struct {
    u8 pad[0x24];
    u8 f24[0x63];
    u8 f87;
    u8 pad2[0x1d6 - 0x88];
    u8 f1d6;
    u8 pad3[0x2ec - 0x1d7];
    u32 f0 : 1;
    s32 f1 : 1;
    u8 pad4[0x308 - 0x2f0];
    u8 f308;
    u8 f309;
    u8 pad5[0x3e4 - 0x30a];
    u8 *p3e4[4];
    u8 f3f4[4];
} S;
typedef struct {
    u8 pad[0x98];
    u16 f98;
    u8 pad2[0x9e - 0x9a];
    s16 f9e;
} W;
extern u16 gMenuWidgetContentViewElementIds[];
extern void *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern void UiList_SetVisibleRowCount(void *a, u32 b);
extern void UiList_ConfigureGrid(void *a, s32 b, u32 c, u32 d);
extern void func_020b3be0(void *a, u32 b, u32 c, u32 d);
extern void func_ov007_02139864(void *a, u32 b);
extern void MenuWidget_UpdateEntryGroupDisplays(void *a, u32 b);
extern void MenuWidget_UpdateEntryDetailMessages(void *a, u32 b);
extern void MenuWidget_HideUnitPreviewsIfDisabled(void *a, u32 b);

void MenuWidget_ConfigureActiveContentView(S *a) {
    u32 i;
    u8 c = 0;
    W *w;
    i = 0;
    goto cond;
body:
    {
        if (!(a->f1 && i == a->f87)) {
        switch (i) {
        case 0:
            func_ov007_02139864(a, 0);
            break;
        case 1:
            MenuWidget_UpdateEntryGroupDisplays(a, 0);
            break;
        case 2:
            MenuWidget_UpdateEntryDetailMessages(a, 0);
            break;
        case 3:
            MenuWidget_HideUnitPreviewsIfDisabled(a, 0);
            break;
        }
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, gMenuWidgetContentViewElementIds[i]), 0);
        if (a->p3e4[i] != 0) {
            ((W *)a->p3e4[i])->f98 = 0;
            UiList_SetVisibleRowCount(a->p3e4[i], 0);
        }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    if (a->f1) {
        {
            void *o = UiElement_FindById((u8 *)a + 0x24, gMenuWidgetContentViewElementIds[a->f87]);
            u8 q = a->f1 ? 1 : 0;
            UiElement_SetVisibleWithChildren(o, q);
        }
        w = (W *)a->p3e4[a->f87];
        if (w != 0) {
            u32 v = a->f1 ? a->f3f4[a->f87] : 0;
            w->f98 = v;
            UiList_SetVisibleRowCount(w, v);
            switch (a->f87) {
            case 0:
                c = a->f1d6;
                break;
            case 1:
                break;
            case 2:
                c = a->f308;
                break;
            case 3:
                c = a->f309;
                break;
            }
            UiList_ConfigureGrid(w, w->f9e, c, 0);
            func_020b3be0(w, 0, 0, 0);
        }
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x36), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x3c), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x47), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x4d), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x53), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x59), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)a + 0x24, 0x5f), 0);
}

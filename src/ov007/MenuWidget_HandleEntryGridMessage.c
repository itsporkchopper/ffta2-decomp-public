#include "types.h"

typedef struct F72 { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; s32 b5 : 1; s32 b6 : 1; } F72;
typedef struct F80 { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } F80;
typedef struct F78 { s32 pad : 7; s32 b7 : 1; } F78;
typedef struct Fe { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; } Fe;
typedef struct Fl { s32 b0 : 1; s32 b1 : 1; } Fl;

typedef struct P {
    u8 pad0[0x78];
    F78 f78;
    u8 f7c;
    u8 pad7d[3];
    F80 f80;
    u8 f84;
    u8 f85;
    u16 f86;
    u32 cells[400];
    u8 pad6c8[0x6d8 - 0x6c8 - 0];
    u8 pad6d8[0x704 - 0x6d8];
    s16 f704;
    s16 f706;
    s16 f708;
    u32 obj[7];
    u32 f728;
    F72 f72c;
    u32 f730;
} P;

typedef struct M { u32 kind; u32 f4; u32 f8; } M;

extern u8 gMenuWidgetEntryGridLoadDescriptors[];
extern u8 gMenuWidgetEntryGridInitialResourceNameStorage[];

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern void UiObj_SetRect(P *p, s32 a, s32 b, u32 c, u32 d);
extern void MenuWidget_BuildEntryGrid(P *p);
extern void UiObj_ShowTree(P *p);
extern void UiObj_HideTree(P *p);
extern void UiObj_Destroy(void *p);
extern u32 Stub_ReturnZero(P *p, u32 v);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 a, void *b);
extern u32 MenuWidget_CreateListHost(u32 a, Fl *b);
extern u32 MenuWidget_CreateMaskedIconList(void *a, s32 b, u32 c, P *d, Fl *e);
extern void UiTextPanel_SetGroupOffset(s32 a, s32 b, s32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u32 MenuWidget_CreateItemIconTextList(u32 a, u32 b);
extern u32 MenuWidget_CreateTextPanelHost(u32 a, u32 b, u32 c);
extern u32 MenuWidget_CreateScrollIndicator(u32 a);
extern u32 MenuWidget_CreateOscillatingCellOverlay(u32 a);
extern u32 MenuWidget_CreateCellOverlay(u32 a);
extern void MenuWidget_SetOscillatingCellOverlayVisibility(u32 a, u32 b);
extern void MenuWidget_SetCellOverlayVisibility(u32 a, u32 b);
extern void MenuWidget_StartGridCellOverlayMove(P *p, s32 a, u32 b);
extern void MenuWidget_GetMaskedIconGridBounds(u32 o, s16 *out);
extern void MenuWidget_ScrollGridSelectionIntoView(P *p, u32 a, u32 b);
extern void MenuWidget_ApplyGridScrollOffset(P *p, s32 a, s32 b);
extern void MenuWidget_DestroyCompletedGridEntryMessageRequest(P *p);
extern u32 MenuWidget_DestroyGridChildWhenClosed(u32 o);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(P *p, u32 a);
extern void MenuWidget_StepGridScroll(P *p);
extern BOOL MenuWidget_IsGridObjectReady(u32 o);
extern void MenuWidget_SetIconGridInputSuppressed(u32 o, u32 v);
extern void UiTextPanel_HideById(u32 a);
extern void MenuWidget_RequestGridObjectTreeClose(u32 o);
extern BOOL MenuWidget_CanProcessGridInput(P *p);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 a);
extern void MenuWidget_CreateGridEntryMessageRequest(P *p);
extern void MenuWidget_HandleGridListInput(P *p);
extern BOOL MenuWidget_SelectGridCell(P *p, u32 a, u32 b);
extern BOOL MenuWidget_HasNonzeroEntryResultCode(u32 id);
extern void ResourceLoad_RequestDestroy(u32 a);

#pragma opt_lifetimes off
u32 MenuWidget_HandleEntryGridMessage(P *p, M *m)
{
    u32 z;
    s32 i;
    u32 ok;
    u32 r4;
    switch (m->kind) {
    case 1: {
        Fe *a;
        if (m->f8 != 0) {
            MI_CpuCopy8((void *)m->f8, &p->f704, 6);
        } else {
            MI_CpuFill8(&p->f704, 0, 6);
        }
        p->f7c = 10;
        *(u32 *)&p->f80 = 0;
        *(u32 *)&p->f72c = 0;
        a = (Fe *)m->f4;
        if (a != 0) {
            p->f72c.b2 = a->b0;
            if (p->f72c.b2) {
                p->f72c.b4 = 1;
            }
            p->f72c.b5 = a->b1;
            p->f72c.b6 = a->b2;
        }
        p->f84 = 0;
        p->f85 = 0;
        MI_CpuFill8((u8 *)p + 0x6d8, 0, 0x16);
        MI_CpuFill8((u8 *)p + 0x6ee, 0, 0x16);
        p->obj[1] = 0;
        p->obj[0] = 0;
        p->obj[5] = 0;
        p->obj[6] = 0;
        p->obj[3] = 0;
        p->obj[4] = 0;
        p->obj[2] = 0;
        p->f728 = 0;
        p->f730 = ResourceLoad_Start(gMenuWidgetEntryGridLoadDescriptors, 2, p);
        UiObj_SetRect(p, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        MenuWidget_BuildEntryGrid(p);
        p->f86 = *(u16 *)&p->cells[p->f704];
        UiObj_ShowTree(p);
        break;
    case 3: {
        s16 rc[4];
        Fl loc;
        s16 nx, ny;
        p->f84 = 0;
        r4 = ResourceLoad_GetFilePayloadByKey(p->f730, gMenuWidgetEntryGridInitialResourceNameStorage);
        MI_CpuFill8(&loc, 0, 4);
        loc.b0 = p->f72c.b5;
        loc.b1 = p->f72c.b6;
        p->obj[6] = MenuWidget_CreateListHost(r4, &loc);
        p->obj[5] = MenuWidget_CreateMaskedIconList(p->cells, p->f704, r4, p, &loc);
        UiTextPanel_SetGroupOffset(0, 0, -0x36);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (p->f72c.b4 == 0) {
            UiTextPanel_Show(0, 0x71, 0x23de, 1);
            p->obj[1] = MenuWidget_CreateItemIconTextList(p->f86, r4);
            p->obj[2] = MenuWidget_CreateTextPanelHost(0x233b, p->f86 != 0xffff, r4);
            p->obj[0] = MenuWidget_CreateScrollIndicator(r4);
            p->obj[3] = MenuWidget_CreateOscillatingCellOverlay(r4);
            MenuWidget_SetOscillatingCellOverlayVisibility(p->obj[3], 0);
            p->obj[4] = MenuWidget_CreateCellOverlay(r4);
            MenuWidget_SetCellOverlayVisibility(p->obj[4], 0);
            MenuWidget_StartGridCellOverlayMove(p, p->f704, 0);
        }
        MenuWidget_GetMaskedIconGridBounds(p->obj[5], rc);
        *(s16 *)((u8 *)p + 0x6d0) = rc[0];
        *(s16 *)((u8 *)p + 0x6d4) = rc[2] - 0x100;
        *(s16 *)((u8 *)p + 0x6d2) = rc[1];
        *(s16 *)((u8 *)p + 0x6d6) = rc[3] - 0x8b;
        if (p->f706 == 0 && p->f708 == 0) {
            MenuWidget_ScrollGridSelectionIntoView(p, 0, 0);
        } else {
            nx = -p->f706;
            ny = -p->f708;
            MenuWidget_ApplyGridScrollOffset(p, nx, ny);
            *(s16 *)((u8 *)p + 0x6d8) = nx;
            *(s16 *)((u8 *)p + 0x6ee) = ny;
        }
        if (p != 0) {
            p->f78.b7 = 0;
        }
        break;
    }
    case 8:
        if (p->f728 != 0) {
            MenuWidget_DestroyCompletedGridEntryMessageRequest(p);
        }
        if (p->f72c.b4 == 0) {
            if (p->f72c.b1) {
                if (p->obj[0] != 0) {
                    p->obj[0] = MenuWidget_DestroyGridChildWhenClosed(p->obj[0]);
                    if (p->obj[0] != 0) {
                        break;
                    }
                }
                if (p->obj[1] != 0) {
                    p->obj[1] = MenuWidget_DestroyGridChildWhenClosed(p->obj[1]);
                    if (p->obj[1] != 0) {
                        break;
                    }
                }
                if (p->obj[2] != 0) {
                    p->obj[2] = MenuWidget_DestroyGridChildWhenClosed(p->obj[2]);
                    if (p->obj[2] != 0) {
                        break;
                    }
                }
                if (p->obj[3] != 0) {
                    p->obj[3] = MenuWidget_DestroyGridChildWhenClosed(p->obj[3]);
                    if (p->obj[3] != 0) {
                        break;
                    }
                }
                if (p->obj[4] != 0) {
                    p->obj[4] = MenuWidget_DestroyGridChildWhenClosed(p->obj[4]);
                    if (p->obj[4] != 0) {
                        break;
                    }
                }
                MenuWidget_SetEntryGridMaskedIconsVisible(p, 0);
                p->f72c.b2 = 1;
                p->f72c.b1 = 0;
                break;
            } else if (p->f72c.b2) {
                MenuWidget_StepGridScroll(p);
                break;
            } else if (p->f72c.b3) {
                r4 = 1;
                MenuWidget_SetEntryGridMaskedIconsVisible(p, r4);
                if (p->obj[0] != 0) {
                    if (MenuWidget_IsGridObjectReady(p->obj[0]) == 0) {
                        r4 = 0;
                    }
                }
                if (p->obj[1] != 0) {
                    if (MenuWidget_IsGridObjectReady(p->obj[1]) == 0) {
                        r4 = 0;
                    }
                }
                if (p->obj[2] != 0) {
                    if (MenuWidget_IsGridObjectReady(p->obj[2]) == 0) {
                        r4 = 0;
                    }
                }
                if (p->obj[3] != 0) {
                    if (MenuWidget_IsGridObjectReady(p->obj[3]) == 0) {
                        r4 = 0;
                    }
                }
                if (p->obj[4] != 0) {
                    if (MenuWidget_IsGridObjectReady(p->obj[4]) == 0) {
                        r4 = 0;
                    }
                }
                if (r4 != 0) {
                    if (p->obj[5] != 0) {
                        MenuWidget_SetIconGridInputSuppressed(p->obj[5], 0);
                    }
                    p->f72c.b3 = 0;
                }
                break;
            }
        }
        if (p->f80.b0 == 0) {
            i = 0;
            ok = 1;
            z = 0;
            goto c1;
b1:
            if (p->obj[i] != 0) {
                if (MenuWidget_IsGridObjectReady(p->obj[i]) == 0) {
                    ok = z;
                }
            }
            i++;
c1:
            if (i < 7) goto b1;
            p->f80.b0 = ok;
            if (p->f80.b0 != 0) {
                if (p->f72c.b4 != 0 && p->obj[5] != 0) {
                    MenuWidget_SetIconGridInputSuppressed(p->obj[5], 1);
                }
                if (p->obj[3] != 0) {
                    MenuWidget_SetOscillatingCellOverlayVisibility(p->obj[3], 1);
                }
                if (p->obj[4] != 0) {
                    MenuWidget_SetCellOverlayVisibility(p->obj[4], 1);
                }
                p->f72c.b4 = 0;
            }
        } else {
            MenuWidget_StepGridScroll(p);
        }
        if (p->f80.b1) {
            UiTextPanel_HideById(0x71);
            i = 0;
            goto c2;
b2:
            if (p->obj[i] != 0) {
                MenuWidget_RequestGridObjectTreeClose(p->obj[i]);
            }
            i++;
c2:
            if (i < 7) goto b2;
            p->f80.b1 = 0;
            p->f72c.b0 = 1;
        } else if (p->f72c.b0) {
            i = 0;
            goto c3;
b3:
            if (p->obj[i] != 0) {
                p->obj[i] = MenuWidget_DestroyGridChildWhenClosed(p->obj[i]);
                if (p->obj[i] != 0) {
                    return 0;
                }
            }
            i++;
c3:
            if (i < 7) goto b3;
            p->f72c.b0 = 0;
            UiObj_HideTree(p);
        }
        break;
    case 12:
        if (MenuWidget_CanProcessGridInput(p) != 0) {
            if (p->f72c.b2 == 0 && p->f728 == 0) {
                r4 = Pad_GetPressed();
                if (Touch_GetFlags() & 2) {
                    if (UiTextPanel_GetTouchStateById(0x70) == 3) {
                        r4 = 0x800;
                    }
                }
                if (r4 & 0x800) {
                    MenuWidget_CreateGridEntryMessageRequest(p);
                    break;
                }
            }
            if (p->f728 == 0) {
                MenuWidget_HandleGridListInput(p);
            }
        }
        break;
    case 13:
        switch (m->f4) {
        case 0x8000:
            MenuWidget_SelectGridCell(p, m->f8, 0);
            break;
        case 0x8001: {
            u32 id = *(u16 *)&p->cells[m->f8];
            if (id == 0xffff) {
                return 1;
            }
            if (MenuWidget_HasNonzeroEntryResultCode(id)) {
                p->f84 = 1;
                break;
            }
            return 1;
        }
        case 0x8002:
            p->f84 = 2;
            break;
        }
        break;
    case 4:
        if (p != 0) {
            p->f78.b7 = 1;
        }
        break;
    case 6:
        p->f80.b3 = 1;
        if (p->f80.b4) {
            UiObj_Destroy(p);
            p->f80.b4 = 0;
        }
        break;
    case 2:
        i = 0;
        z = 0;
        goto c4;
b4:
        if (p->obj[i] != 0) {
            UiObj_Destroy((void *)p->obj[i]);
            p->obj[i] = z;
        }
        i++;
c4:
        if (i < 7) goto b4;
        if (p->f730 != 0) {
            ResourceLoad_RequestDestroy(p->f730);
            p->f730 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(p, 0);
    }
    return 0;
}

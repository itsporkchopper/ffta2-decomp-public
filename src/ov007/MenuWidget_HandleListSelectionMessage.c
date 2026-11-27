#include "types.h"

typedef struct It {
    u8 b0;
    u8 b1;
    u16 w2;
    u16 w4;
    u16 w6;
    void *p8;
} It;
typedef struct S {
    u8 n;
    u8 cur;
    u8 pad[0x402];
    It e[1];
} S;
typedef struct A {
    u8 pad0[0x78];
    u32 pad78 : 7;
    u32 f78_7 : 1;
    u32 pad78b : 24;
    u8 f7c;
    u8 pad7d[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 pad80 : 26;
    u8 mode;
    u8 f85;
    u8 f86;
    u8 f87;
    u8 f88;
    u8 pad89;
    u16 f8a;
    u8 pad8c[0xa8 - 0x8c];
    S *s;
    void *pac;
    void *pb0;
    void *pb4;
    s32 c0 : 1;
    u32 padb8 : 31;
} A;

extern u8 data_ov007_02142970[];

extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MI_CpuFill8(void *dst, u32 v, u32 n);
extern u32 MenuWidget_GetHostListView(u32 a);
extern u32 MenuWidget_GetCompositeListView(u32 a);
extern u32 MenuWidget_FindListPresetViewIndex(u32 a, u32 b);
extern u32 MenuWidget_GetListPresetViewCount(u32 a);
extern void MenuWidget_RebuildAndSortContentLists(A *a, u32 b);
extern void MenuWidget_ApplyListSelectionState(A *a);
extern void UiObj_SetRect(A *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(A *a);
extern void MenuWidget_Dismiss(void *p);
extern void *MenuWidget_CreateTextChoice(u32 a, u32 b);
extern void *MenuWidget_CreateIndexedTextPanel(u32 a);
extern u32 MenuWidget_GetListPresetView(u32 a, u32 b);
extern void *MenuWidget_CreateList(u32 a, u32 b, It *c);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void MenuWidget_SetInteractionEnabled(void *p, u32 a);
extern u32 MenuWidget_IsReady(void *p);
extern void MenuWidget_CloseTree(void *p);
extern void UiTextPanel_HideById(u32 a);
extern void *MenuWidget_PollClosedObject(void *p);
extern void UiObj_HideTree(A *a);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 a);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern void MenuWidget_SetTextChoiceSelection(void *p, u32 a);
extern void MenuWidget_ApplyListRecord(void *p, It *e, u32 c);
extern void Sound_PlayMenuEffect(u32 a);
extern void MenuWidget_UpdateIndexedTextPanel(void *p, u32 a);
extern u32 MenuWidget_SetHostListViewByChoiceKey(u32 a, u32 b);
extern u32 MenuWidget_SetCompositeListView(u32 a, u32 b);
extern void MenuWidget_RefreshListSelectionRecords(A *a);
extern void Sound_PlayMenuHenseiEffect(u32 a);
extern u16 MenuWidget_GetListVisibleColumnBaseIndex(void *p);
extern void UiObj_Destroy(void *p);
extern u32 Stub_ReturnZero(A *a, u32 b);

u32 MenuWidget_HandleListSelectionMessage(A *a, u32 *m)
{
    S *s;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 ok;
    It *it;

    switch (m[0]) {
    case 1: {
        u8 *m1 = (u8 *)m[1];
        u32 r;
        u32 md;
        *(A **)(data_ov007_02142970 + 8) = a;
        if (m[2] != 0) {
            MI_CpuCopy8((void *)m[2], &a->f8a, 0x1e);
        } else {
            MI_CpuFill8(&a->f8a, 0, 0x1e);
            a->f8a = 0xb;
        }
        a->f7c = 0;
        *(u32 *)((u8 *)a + 0x80) = 0;
        *(u32 *)((u8 *)a + 0xb8) = 0;
        a->f87 = 0;
        a->mode = m1[0];
        a->s = *(S **)(m1 + 4);
        a->pac = 0;
        a->pb0 = 0;
        a->pb4 = 0;
        a->f88 = 0x60;
        MI_CpuFill8(a->s, 0, 0x428);
        md = a->mode;
        if (data_ov007_02142970[0] == 0) {
            r = MenuWidget_GetHostListView(md);
        } else {
            r = MenuWidget_GetCompositeListView(md);
        }
        a->f85 = MenuWidget_FindListPresetViewIndex(a->mode, r);
        a->f86 = MenuWidget_GetListPresetViewCount(a->mode);
        MenuWidget_RebuildAndSortContentLists(a, 0);
        MenuWidget_ApplyListSelectionState(a);
        UiObj_SetRect(a, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(a);
        break;
    }
    case 3:
        a->f87 = 0;
        if (a->s->n >= 2) {
            if (a->pac != 0) {
                MenuWidget_Dismiss(a->pac);
            }
            a->pac = MenuWidget_CreateTextChoice(a->mode, a->s->cur);
        }
        if (a->f86 != 0) {
            if (a->pb0 != 0) {
                MenuWidget_Dismiss(a->pb0);
            }
            a->pb0 = MenuWidget_CreateIndexedTextPanel(MenuWidget_GetListPresetView(a->mode, a->f85));
        }
        if (a->pb4 != 0) {
            MenuWidget_Dismiss(a->pb4);
        }
        a->pb4 = MenuWidget_CreateList(a->f88, a->mode, &a->s->e[a->s->cur]);
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, a->f88, 0x23de, 0);
        if (a != 0) {
            a->f78_7 = 0;
        }
        break;
    case 8:
        if (a->pb4 != 0) {
            MenuWidget_SetInteractionEnabled(a->pb4, a->b5 == 0);
        }
        if (a->b5 == 0) {
            if (a->b0 == 0) {
                ok = 1;
                if (a->pac != 0) {
                    if (MenuWidget_IsReady(a->pac) == 0) {
                        ok = 0;
                    }
                }
                if (a->pb0 != 0) {
                    if (MenuWidget_IsReady(a->pb0) == 0) {
                        ok = 0;
                    }
                }
                if (a->pb4 != 0) {
                    if (MenuWidget_IsReady(a->pb4) == 0) {
                        ok = 0;
                    }
                }
                a->b0 = ok;
            }
            if (a->b1 != 0) {
                if (a->pac != 0) {
                    MenuWidget_CloseTree(a->pac);
                }
                if (a->pb0 != 0) {
                    MenuWidget_CloseTree(a->pb0);
                }
                if (a->pb4 != 0) {
                    MenuWidget_CloseTree(a->pb4);
                }
                UiTextPanel_HideById(a->f88);
                a->b1 = 0;
                a->c0 = 1;
            } else if (a->c0 != 0) {
                if (a->pac != 0) {
                    a->pac = MenuWidget_PollClosedObject(a->pac);
                }
                if (a->pb0 != 0) {
                    a->pb0 = MenuWidget_PollClosedObject(a->pb0);
                }
                if (a->pb4 != 0) {
                    a->pb4 = MenuWidget_PollClosedObject(a->pb4);
                }
                if (a->pac == 0 && a->pb0 == 0 && a->pb4 == 0) {
                    a->c0 = 0;
                    UiObj_HideTree(a);
                }
            }
        }
        break;
    case 12:
        r4 = Pad_GetPressed();
        r5 = Pad_GetRepeat();
        r7 = Touch_GetFlags();
        r6 = 0;
        if (a->b0 != 0) {
            if (a->b5 == 0 && a->f87 == 0) {
                if (r7 & 2) {
                    if (UiTextPanel_GetTouchStateById(0x63) == 3) {
                        r4 = 0x800;
                    }
                }
                if (a->s->n >= 2) {
                    if ((r7 & 5) && (r7 = (u32)a->pac) != 0) {
                        u8 y;
                        u8 x;
                        if (Touch_GetPos(&y, &x) != 0) {
                            s32 r = HitRects_FindAt((u8 *)r7 + 0x84, y, x, 4);
                            if (r != -1 && r != a->s->cur) {
                                r4 = 0;
                                r5 = 0;
                                a->s->cur = r;
                                r6 = 1;
                            }
                        }
                    }
                    if (r5 & 0x20) {
                        s = a->s;
                        if (s->cur != 0) {
                            s->cur--;
                            r6 = 1;
                        } else if (r4 & 0x20) {
                            r6 = 1;
                            s->cur = s->n - 1;
                        }
                    } else if (r5 & 0x10) {
                        s = a->s;
                        if (s->cur < s->n - 1) {
                            s->cur++;
                            r6 = 1;
                        } else if (r4 & 0x10) {
                            s->cur = 0;
                            r6 = 1;
                        }
                    }
                    if (r6 != 0) {
                        if (a->pac != 0) {
                            MenuWidget_SetTextChoiceSelection(a->pac, a->s->cur);
                        }
                        if (a->pb4 != 0) {
                            MenuWidget_ApplyListRecord(a->pb4, &a->s->e[a->s->cur], 0);
                        }
                        Sound_PlayMenuEffect(8);
                    }
                }
                if (r6 == 0 && a->pb0 != 0 && (r4 & 0x800)) {
                    a->f85++;
                    if (a->f85 == a->f86) {
                        a->f85 = 0;
                    }
                    r5 = MenuWidget_GetListPresetView(a->mode, a->f85);
                    MenuWidget_UpdateIndexedTextPanel(a->pb0, r5);
                    r7 = a->mode;
                    if (data_ov007_02142970[0] == 0) {
                        MenuWidget_SetHostListViewByChoiceKey(r7, r5);
                    } else {
                        MenuWidget_SetCompositeListView(r7, r5);
                    }
                    MenuWidget_RefreshListSelectionRecords(a);
                    MenuWidget_ApplyListRecord(a->pb4, &a->s->e[a->s->cur], 0);
                    Sound_PlayMenuHenseiEffect(3);
                }
                if (a->s->e[a->s->cur].w2 == 0) {
                    if (r4 & 2) {
                        a->f87 = 2;
                    }
                }
            }
        }
        break;
    case 13:
        switch (m[1]) {
        case 0x8000:
            it = &a->s->e[a->s->cur];
            it->w6 = m[2];
            it->w4 = MenuWidget_GetListVisibleColumnBaseIndex(a->pb4);
            it->b1 = it->w6 - it->w4;
            break;
        case 0x8001:
            if (a->s->e[a->s->cur].w2 != 0) {
                a->f87 = 1;
            } else {
                return 1;
            }
            break;
        case 0x8002:
            a->f87 = 2;
            break;
        }
        break;
    case 4:
        if (a != 0) {
            *(u32 *)((u8 *)a + 0x78) |= 0x80;
        }
        break;
    case 6:
        a->b3 = 1;
        if (a->b4 != 0) {
            UiObj_Destroy(a);
            a->b4 = 0;
        }
        break;
    case 2:
        *(u32 *)(data_ov007_02142970 + 8) = 0;
        if (a->pac != 0) {
            UiObj_Destroy(a->pac);
            a->pac = 0;
        }
        if (a->pb0 != 0) {
            UiObj_Destroy(a->pb0);
            a->pb0 = 0;
        }
        if (a->pb4 != 0) {
            UiObj_Destroy(a->pb4);
            a->pb4 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}

#include "types.h"

typedef struct {
    u8 a;
    u8 b;
    u16 pad;
    u32 c;
} Rec;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 *f8;
    u8 *fc;
} Row;

typedef struct {
    u8 pad[0x78];
    u32 f78;
    u8 pad7c[0x80 - 0x7c];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
    s32 f80_5 : 1;
    u8 pad84[0x374 - 0x84];
    u16 h374;
    u16 h376;
    Row rows[1];
} O;

typedef struct { u8 pad[0x400]; Rec recs[8]; } Sub;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Msg;

typedef struct {
    u8 b0;
    u8 pad[3];
    u32 f4;
} A;

extern const u8 gItemSelectWindowLayoutLoadKeyStorage[];
extern const u8 gItemSelectWindowLayoutPayloadKeyStorage[];
extern const u8 gItemSelectSelectionConfirmationSuppressedStorage;
extern char abs_000023de[];

extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 SystemData_GetTable(s32 v);
extern void ItemSelect_BuildCategoryLists(void *out, s32 a, void *buf, void *buf2, void *p);
extern s32 ResourceLoad_Start(void *tbl, s32 n, void *o);
extern void UiObj_SetRect(void *o, s32 a, s32 b, s32 c, s32 d);
extern void *ResourceLoad_GetFilePayloadByKey(void *a, const void *b);
extern void UiObj_ShowTree(void *o);
extern void *ItemSelect_CreateCategoryPanel(s32 a, void *b, s32 c);
extern void *ItemSelect_CreateListPanel(s32 a, void *b, s32 c, void *d, s32 e);
extern void *ItemSelect_CreateHelpPanel(u32 a, s32 b);
extern void UiTextPanel_SetGroupOffset(s32 a, s32 b, s32 c);
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void UiTextPanel_HideById(s32 a);
extern void ItemSelect_RequestCloseTree(void *p);
extern void *ItemSelect_PollAndDestroyClosed(void *p);
extern s32 ItemSelect_IsReady(void *p);
extern void UiObj_HideTree(void *o);
extern void UiObj_Destroy(void *o);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *p, u32 a, u32 b, s32 c);
extern void ItemSelect_SetCategorySelection(void *o, u32 v);
extern void ItemSelect_SetListContents(void *o, void *row);
extern void ItemSelect_UpdateSelectedItemHelp(void *o);
extern void Sound_PlayMenuEffect(s32 v);
extern s32 UiTextPanel_GetTouchStateById(s32 v);
extern void ItemSelect_ProcessListInput(void *p);
extern s32 ItemSelect_GetFirstVisibleIndex(void *p);
extern void ResourceLoad_RequestDestroy(void *p);
extern u32 Stub_ReturnZero(void *o, s32 v);

#define F(o, off, T) (*(T *)((u8 *)(o) + (off)))

u32 ItemSelect_HandleWindowEvent(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        A *a;
        Rec *t;
        Rec *rp;
        u8 *bp;
        u32 v;
        u32 idx;
        s32 n;
        a = (A *)m->f4;
        if (m->f8 != 0) {
            MI_CpuCopy8((void *)m->f8, (u8 *)o + 0x86, 0x88);
        } else {
            MI_CpuFill8((u8 *)o + 0x86, 0, 0x88);
        }
        F(o, 0x7c, u8) = 0x13;
        F(o, 0x80, u32) = 0;
        F(o, 0x85, u8) = 0;
        F(o, 0x84, u8) = a->b0;
        F(o, 0x404, u32) = a->f4;
        F(o, 0x3f8, u32) = 0;
        F(o, 0x3fc, u32) = 0;
        F(o, 0x400, u32) = 0;
        F(o, 0x44c, u32) &= ~1;
        F(o, 0x44c, u32) &= ~2;
        F(o, 0x408, u8) = 0x4a;
        MI_CpuFill8((u8 *)o + 0x10e, 0, 0x198);
        if (SystemData_GetTable(0x12) != 0) {
            ItemSelect_BuildCategoryLists((u8 *)o + 0x374, F(o, 0x84, u8), (u8 *)o + 0x10e, (u8 *)o + 0x2a6, (u8 *)o + 0x86);
            F(o, 0x44c, u32) |= 2;
        }
        F(o, 0x409, u8) = 0;
        v = F(o, 0x404, u32);
        if (v != 0) {
            rp = &((Sub *)((u8 *)o + 0xc))->recs[F(o, 0x409, u8)];
            rp->a = 0xf;
            rp->b = 0xff;
            rp->c = v;
        } else {
            rp = &((Sub *)((u8 *)o + 0xc))->recs[F(o, 0x409, u8)];
            rp->a = 1;
            rp->b = 0xff;
            rp->c = (u32)gItemSelectWindowLayoutLoadKeyStorage;
        }
        bp = (u8 *)o + 0xc;
        t = (Rec *)(bp + 0x400);
        n = ++F(o, 0x409, u8);
        rp = &t[n];
        rp->a = 3; rp->b = 6; rp->c = 0xb;
        n = ++F(o, 0x409, u8);
        rp = &t[n];
        rp->a = 3; rp->b = 6; rp->c = 0x12;
        n = ++F(o, 0x409, u8);
        rp = &t[n];
        rp->a = 3; rp->b = 6; rp->c = 0x27;
        n = ++F(o, 0x409, u8);
        rp = &t[n];
        rp->a = 4; rp->b = 6; rp->c = 0x12;
        n = ++F(o, 0x409, u8);
        rp = &t[n];
        rp->a = 0xb; rp->b = 0xff; rp->c = 8;
        n = ++F(o, 0x409, u8);
        F(o, 0x450, s32) = ResourceLoad_Start(t, n, o);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        if (F(o, 0x404, u32) == 0) {
            F(o, 0x404, void *) = ResourceLoad_GetFilePayloadByKey(F(o, 0x450, void *), gItemSelectWindowLayoutPayloadKeyStorage);
        }
        if (!((F(o, 0x44c, s32) << 30) >> 31)) {
            ItemSelect_BuildCategoryLists((u8 *)o + 0x374, F(o, 0x84, u8), (u8 *)o + 0x10e, (u8 *)o + 0x2a6, (u8 *)o + 0x86);
            F(o, 0x44c, u32) |= 2;
        }
        UiObj_ShowTree(o);
        break;
    case 3: {
        Row *r;
        u32 v;
        F(o, 0x85, u8) = 0;
        F(o, 0x3f8, void *) = ItemSelect_CreateCategoryPanel(F(o, 0x84, u8), (u8 *)o + 0x374, F(o, 0x404, s32));
        F(o, 0x3fc, void *) = ItemSelect_CreateListPanel(F(o, 0x84, u8), &o->rows[o->h376], F(o, 0x404, s32), o, F(o, 0x450, s32));
        r = &o->rows[o->h376];
        if (r->h2 == 0) {
            v = 0xffff;
        } else {
            v = r->f8[r->h6];
        }
        F(o, 0x400, void *) = ItemSelect_CreateHelpPanel(v, F(o, 0x404, s32));
        if (o != 0) o->f78 &= ~0x80;
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xb0);
        UiTextPanel_Show(0, F(o, 0x408, u8), (s32)abs_000023de, 0);
        break;
    }
    case 8:
        if (o->f80_1) {
            if (F(o, 0x3f8, void *) != 0) ItemSelect_RequestCloseTree(F(o, 0x3f8, void *));
            if (F(o, 0x3fc, void *) != 0) ItemSelect_RequestCloseTree(F(o, 0x3fc, void *));
            if (F(o, 0x400, void *) != 0) ItemSelect_RequestCloseTree(F(o, 0x400, void *));
            UiTextPanel_HideById(F(o, 0x408, u8));
            o->f80_1 = 0;
            F(o, 0x44c, u32) &= ~1;
            F(o, 0x44c, u32) |= 1;
        } else if (F(o, 0x44c, s32) << 31 >> 31) {
            if (F(o, 0x3f8, void *) != 0) F(o, 0x3f8, void *) = ItemSelect_PollAndDestroyClosed(F(o, 0x3f8, void *));
            if (F(o, 0x3fc, void *) != 0) F(o, 0x3fc, void *) = ItemSelect_PollAndDestroyClosed(F(o, 0x3fc, void *));
            if (F(o, 0x400, void *) != 0) F(o, 0x400, void *) = ItemSelect_PollAndDestroyClosed(F(o, 0x400, void *));
            if (F(o, 0x3f8, void *) == 0 && F(o, 0x3fc, void *) == 0 && F(o, 0x400, void *) == 0) {
                F(o, 0x44c, u32) &= ~1;
                UiObj_HideTree(o);
            }
        } else if (!o->f80_0) {
            s32 ok = 1;
            if (F(o, 0x3f8, void *) != 0) {
                if (ItemSelect_IsReady(F(o, 0x3f8, void *)) == 0) ok = 0;
            }
            if (F(o, 0x3fc, void *) != 0) {
                if (ItemSelect_IsReady(F(o, 0x3fc, void *)) == 0) ok = 0;
            }
            if (F(o, 0x400, void *) != 0) {
                if (ItemSelect_IsReady(F(o, 0x400, void *)) == 0) ok = 0;
            }
            o->f80_0 = ok;
        }
        break;
    case 12: {
        s32 a, b, c, ch;
        u8 x1, x0;
        a = Pad_GetPressed();
        b = Pad_GetRepeat();
        c = Touch_GetFlags();
        ch = 0;
        if (!o->f80_0) break;
        if (o->f80_5 || F(o, 0x85, u8) != 0) break;
        if (o->h374 >= 2) {
            void *w;
            if ((c & 5) != 0 && (w = F(o, 0x3f8, void *)) != 0) {
                if (Touch_GetPos(&x1, &x0) != 0) {
                    s32 r = HitRects_FindAt((u8 *)w + 0x84, x1, x0, 4);
                    if (r != -1 && r != o->h376) {
                        a = ch;
                        b = a;
                        o->h376 = (u8)r;
                        ch = 1;
                    }
                }
            }
            if (b & 0x20) {
                if (o->h376 != 0) {
                    o->h376 = o->h376 - 1;
                    ch = 1;
                } else if (a & 0x20) {
                    ch = 1;
                    o->h376 = (u8)(o->h374 - 1);
                }
            } else if (b & 0x10) {
                if (o->h376 < o->h374 - 1) {
                    o->h376 = o->h376 + 1;
                    ch = 1;
                } else if (a & 0x10) {
                    o->h376 = 0;
                    ch = 1;
                }
            }
            if (ch != 0) {
                if (F(o, 0x3f8, void *) != 0) ItemSelect_SetCategorySelection(F(o, 0x3f8, void *), (u8)o->h376);
                if (F(o, 0x3fc, void *) != 0) ItemSelect_SetListContents(F(o, 0x3fc, void *), &o->rows[o->h376]);
                ItemSelect_UpdateSelectedItemHelp(o);
                F(o, 0x85, u8) = 3;
                Sound_PlayMenuEffect(8);
                break;
            }
        }
        if (o->rows[o->h376].h2 == 0) {
            if (c & 2) {
                if (UiTextPanel_GetTouchStateById(F(o, 0x408, u8)) == 3) a = 2;
            }
            if (a & 2) {
                F(o, 0x85, u8) = 2;
                Sound_PlayMenuEffect(4);
            }
        } else {
            if (F(o, 0x85, u8) == 0) ItemSelect_ProcessListInput(F(o, 0x3fc, void *));
        }
        break;
    }
    case 13: {
        u32 id = m->f4;
        switch (id) {
        case 0x8000: {
            Row *r = &o->rows[o->h376];
            ItemSelect_UpdateSelectedItemHelp(o);
            r->h6 = m->f8;
            r->h4 = ItemSelect_GetFirstVisibleIndex(F(o, 0x3fc, void *));
            r->b1 = r->h6 - r->h4;
            F(o, 0x85, u8) = 4;
            break;
        }
        case 0x8001: {
            u8 *row = (u8 *)o + o->h376 * 0x10;
            u8 v = F(row, 0x384, u8 *)[m->f8];
            if (gItemSelectSelectionConfirmationSuppressedStorage == 1) break;
            if (v & 1) return 1;
            if (F(row, 0x37a, u16) != 0) {
                F(o, 0x85, u8) = 1;
                break;
            }
            return 1;
            break;
        }
        case 0x8002: {
            F(o, 0x85, u8) = 2;
        }
        }
        break;
    }
    case 4:
        if (o != 0) o->f78 |= 0x80;
        break;
    case 6:
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
            o->f80_4 = 0;
        }
        break;
    case 2:
        if (F(o, 0x3f8, void *) != 0) {
            UiObj_Destroy(F(o, 0x3f8, void *));
            F(o, 0x3f8, u32) = 0;
        }
        if (F(o, 0x3fc, void *) != 0) {
            UiObj_Destroy(F(o, 0x3fc, void *));
            F(o, 0x3fc, u32) = 0;
        }
        if (F(o, 0x400, void *) != 0) {
            UiObj_Destroy(F(o, 0x400, void *));
            F(o, 0x400, u32) = 0;
        }
        if (F(o, 0x450, void *) != 0) {
            ResourceLoad_RequestDestroy(F(o, 0x450, void *));
            F(o, 0x450, u32) = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}

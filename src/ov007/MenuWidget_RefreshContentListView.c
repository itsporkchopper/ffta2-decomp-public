#include "types.h"
typedef struct {
    s16 x, y;
    u16 w, h;
} Rc;
typedef struct {
    u8 pad[0xc];
    s16 f0c;
    s16 f0e;
    u16 f10;
    u16 f12;
} Q;
typedef struct {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad2[0x84 - 0x20];
    u8 f84;
    u8 pad3[2];
    u8 f87;
    u8 pad4[0x1d5 - 0x88];
    u8 f1d5;
    u8 pad5[0x2ec - 0x1d6];
    u32 f0 : 1;
    s32 f1 : 1;
    u8 pad6[0x3e4 - 0x2f0];
    u8 *p3e4[4];
} S;
extern void func_ov007_02139e98(void *a);
extern void func_ov007_02139864(void *a, u32 b);
extern void func_ov007_02139b10(void *a, u32 b);
extern void func_ov007_02139d30(void *a, u32 b);
extern void func_ov007_02139e80(void *a, u32 b);
extern void HitRects_Unregister(void *a);
extern void HitRects_Init(void *a);
extern Q *UiElement_FindById(void *a, u32 b);
extern Q *func_020afe8c(void *a, u32 b);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void UiList_AddScrollbarHitRects(void *a, void *b);
extern void HitRects_Register(void *a);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);

void MenuWidget_RefreshContentListView(S *a) {
    s32 r[4];
    Q *q;
    func_ov007_02139e98(a);
    if (!a->f1) {
        return;
    }
    switch (a->f87) {
    case 0:
        func_ov007_02139864(a, 1);
        break;
    case 1:
        func_ov007_02139b10(a, 1);
        break;
    case 2:
        func_ov007_02139d30(a, 1);
        break;
    case 3:
        func_ov007_02139e80(a, 1);
        break;
    }
    HitRects_Unregister((u8 *)a + 0x8c);
    HitRects_Init((u8 *)a + 0x8c);
    if (a->f84 == 0) {
        q = func_020afe8c(UiElement_FindById((u8 *)a + 0x24, 0xa), 8);
        r[0] = a->f1c + q->f0c;
        r[1] = a->f1e + q->f0e;
        r[2] = a->f1c + q->f0c + q->f10;
        r[3] = a->f1e + q->f0e + q->f12;
        HitRects_Add((u8 *)a + 0x8c, r, 1);
        if (a->f87 == 0) {
            UiList_AddScrollbarHitRects(a->p3e4[a->f87], (u8 *)a + 0x8c);
        }
        HitRects_Register((u8 *)a + 0x8c);
        return;
    }
    if (a->p3e4[a->f87] != 0) {
        UiList_InitHitRects(a->p3e4[a->f87], (u8 *)a + 0x8c, 0xffff, 0);
    }
    {
        u8 v = a->f1d5;
        u8 *p = a->p3e4[a->f87];
        if (p != 0) {
            p[0xbf] = v;
        }
    }
}

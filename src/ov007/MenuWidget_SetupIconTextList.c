#include "types.h"
#pragma opt_lifetimes off
typedef struct {
    u16 id;
    u8 mode;
    u8 v;
} Ent;
typedef struct {
    u16 w0;
    u8 pad2[3];
    u8 cnt;
    struct {
        u16 id;
        u8 v;
        u8 pad;
    } e[1];
} Src;
typedef struct {
    u8 pad[0x7c];
    u8 *p7c;
} Q;
typedef struct {
    u8 pad[0x14];
    Q *p14;
} P;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[0x2ec - 0x85];
    u32 f0 : 1;
    s32 f1 : 1;
    Src *p2f0;
    Ent ents[4];
    u8 pad4[0x308 - 0x304];
    u8 f308;
    u8 pad5[0x3ec - 0x309];
    Q *p3ec;
    u8 pad6[0x3f6 - 0x3f0];
    u8 f3f6;
    u8 pad7[0x400 - 0x3f7];
    u32 f400;
} S;
extern u32 data_02131b8c;
extern P *UiElement_FindById(void *a, u32 b);
extern u32 UiList_GetVisibleRowCount(Q *q);
extern void UiList_SetVisibleRowCount(Q *q, s32 index);
extern void func_020b18dc(void *a, u32 b);
extern void UiList_SetItemDrawCallback(Q *q, void *cb);
extern u32 func_020e524c(u32 a);
extern void func_020b0c04(void *a, u32 b);
extern u32 MenuWidget_DrawIconTextListItem(void);

void MenuWidget_SetupIconTextList(S *a) {
    Ent *e;
    u8 *t;
    s32 i;
    Src *s;
    a->p3ec = UiElement_FindById((u8 *)a + 0x24, 0x65)->p14;
    if (a->f3f6 == 0) {
        a->f3f6 = UiList_GetVisibleRowCount(a->p3ec);
        *(u16 *)((u8 *)a->p3ec + 0x98) = 0;
        UiList_SetVisibleRowCount(a->p3ec, 0);
    }
    t = a->p3ec ? a->p3ec->p7c : 0;
    if (t != 0) {
        func_020b18dc(t + 0x24, 0x3e);
    }
    UiList_SetItemDrawCallback(a->p3ec, MenuWidget_DrawIconTextListItem);
    if (a->f84 != 0) {
        return;
    }
    s = (Src *)func_020e524c(a->f400);
    t = a->p3ec ? a->p3ec->p7c : 0;
    func_020b0c04(UiElement_FindById(t + 0x24, 3), (u32)s);
    a->f308 = 0;
    a->f0 = 0;
    if (a->p2f0->w0 != 0) {
        data_02131b8c = a->p2f0->w0;
        e = &a->ents[a->f308];
        e->id = 0xaffa;
        e->mode = 0;
        e->v = 0xff;
        a->f308++;
        a->f0 = 1;
    }
    i = 0;
    goto cond;
body:
    e = &a->ents[a->f308];
    e->id = s->e[i].id + 0x2af8;
    e->mode = 1;
    e->v = a->p2f0->e[i].v;
    i++;
    a->f308++;
cond:
    s = a->p2f0;
    if (i < s->cnt) goto body;
}

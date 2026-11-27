#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct Tbl { u16 v[8]; } Tbl;
typedef struct Fe { s32 f0 : 1; s32 f1 : 1; } Fe;
typedef struct Arg { u32 a; u32 b; u32 c; u32 d; Fe e; } Arg;
typedef struct Rc { u8 pad[4]; s16 x; s16 y; u16 w; u16 h; } Rc;
typedef struct Ob { u8 pad[0xc]; s16 a; s16 b; u16 c; u16 d; u32 e; } Ob;
typedef struct Tg { u8 pad[0x7c]; u32 f7c; } Tg;

extern Tbl gMenuWidgetMaskedIconListTransitions;
extern void MenuWidget_DrawMaskedIconListItem();
extern Rc *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern Ob *UiElement_FindById(u8 *p, u32 i);
extern void UiList_SetItemDrawCallback(u32 a, void *b);
extern void UiList_SetScrollAndSelection(u32 a, u32 b, u32 c, u32 d);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(u8 *p, Tbl *t);
extern void UiObj_ShowTree(u8 *p);
extern void UiElement_ApplyStoredImageListAttributes(Tg *a, u32 b, u32 c);
extern void UiObj_HideTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_CallHandler(u32 a);
extern s32 Stub_ReturnZero(u8 *p, u32 v);

s32 MenuWidget_HandleMaskedIconListMessage(u8 *p, s32 *m)
{
    Fl *fl = (Fl *)(p + 0x80);
    switch (m[0]) {
    case 1: {
        Arg *a = (Arg *)m[1];
        Rc *rc;
        Ob *o;
        Tbl t;
        Tg *g;
        u32 id;
        u32 z;
        p[0x7c] = 0xd;
        id = a->c;
        if (p == 0) {
            rc = 0;
        } else {
            rc = UiElements_BuildFromLayout(p + 0x24, id, 2, p);
        }
        o = UiElement_FindById(p + 0x24, 0);
        *(u32 *)(p + 0x88) = o->e;
        UiList_SetItemDrawCallback(*(u32 *)(p + 0x88), MenuWidget_DrawMaskedIconListItem);
        UiList_SetScrollAndSelection(*(u32 *)(p + 0x88), 0, a->b, 0);
        *(s16 *)(p + 0x8c) = o->a;
        *(s16 *)(p + 0x8e) = o->b;
        *(u16 *)(p + 0x90) = o->c;
        *(u16 *)(p + 0x92) = o->d;
        *(u32 *)(p + 0xa0) = a->d;
        *(u32 *)(p + 0x80) = 0;
        *(u32 *)(p + 0x9c) = 0;
        ((Fl *)(p + 0x9c))->f1 = 1;
        ((Fl *)(p + 0x9c))->f2 = 1;
        *(u32 *)(p + 0x84) = a->a;
        UiObj_SetRect(p, rc->x, rc->y, rc->w, rc->h);
        t = gMenuWidgetMaskedIconListTransitions;
        if (a->e.f0) {
            t.v[0] = 0;
        }
        if (a->e.f1) {
            t.v[4] = 0;
        }
        UiObj_ConfigureTransitions(p, &t);
        UiObj_ShowTree(p);
        if (*(u32 *)(p + 0x88) != 0) {
            g = *(Tg **)(*(u32 *)(p + 0x88) + 0x7c);
        } else {
            g = 0;
        }
        if (g != 0) {
            *(u32 *)((u8 *)g + 0x70) = 0x9470;
        }
        UiElement_ApplyStoredImageListAttributes(g, 1, 5);
        break;
    }
    case 5:
        fl->f0 = 1;
        break;
    case 8:
        if (fl->f1) {
            UiObj_HideTree(p);
            fl->f1 = 0;
        }
        break;
    case 13:
        UiObj_CallHandler(*(u32 *)(p + 0xa0));
        return;
    case 6:
        fl->f3 = 1;
        if (fl->f4) {
            UiObj_Destroy(p);
        }
        break;
    default:
        return Stub_ReturnZero(p, 0);
    }
    return 0;
}

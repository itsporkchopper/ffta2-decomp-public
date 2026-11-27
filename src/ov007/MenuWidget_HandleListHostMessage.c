#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct Tbl { u16 v[8]; } Tbl;
typedef struct Fe { s32 f0 : 1; s32 f1 : 1; } Fe;
typedef struct Arg { u32 a; Fe b; } Arg;
typedef struct Rc { u8 pad[4]; s16 x; s16 y; u16 w; u16 h; } Rc;
typedef struct Ob { u8 pad[0xc]; s16 a; s16 b; u16 c; u16 d; u32 e; } Ob;
typedef struct Tg { u8 pad[0x70]; u32 f70; u32 f74; u32 f78; u32 f7c; } Tg;
typedef struct It { u32 pad0[2]; u32 pad : 19; u32 k : 3; u32 b : 1; } It;

extern Tbl gMenuWidgetListHostTransitions;
extern void MenuWidget_NoOpListRowDraw();
extern Rc *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern Ob *UiElement_FindById(u8 *p, u32 i);
extern void UiList_SetItemDrawCallback(u32 a, void *b);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(u8 *p, Tbl *t);
extern void UiObj_ShowTree(u8 *p);
extern void UiElement_ApplyStoredImageListAttributes(void *a, u32 b, u32 c);
extern void UiObj_HideTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern void Map_SetLayerDrawingEnabled(u32 a);
extern void Scene3D_SetBackdropDrawingEnabled(u32 a);
extern void Scene3D_SetWeatherDrawingEnabled(u32 a);
extern u32 MenuWidget_AreCompositeListElementsVisible(void);

s32 MenuWidget_HandleListHostMessage(u8 *p, u32 *m)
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
        p[0x7c] = 0xe;
        id = a->a;
        if (p == 0) {
            rc = 0;
        } else {
            rc = UiElements_BuildFromLayout(p + 0x24, id, 0, p);
        }
        o = UiElement_FindById(p + 0x24, 7);
        *(u32 *)(p + 0x84) = o->e;
        *(s16 *)(p + 0x88) = *(s16 *)(*(u32 *)(p + 0x84) + 0x9c);
        *(s16 *)(p + 0x8a) = *(s16 *)(*(u32 *)(p + 0x84) + 0x9e);
        *(s16 *)(p + 0x8c) = o->a;
        *(s16 *)(p + 0x8e) = o->b;
        *(u16 *)(p + 0x90) = o->c;
        *(u16 *)(p + 0x92) = o->d;
        UiList_SetItemDrawCallback(*(u32 *)(p + 0x84), MenuWidget_NoOpListRowDraw);
        *(u32 *)(p + 0x80) = 0;
        UiObj_SetRect(p, rc->x, rc->y, rc->w, rc->h);
        t = gMenuWidgetListHostTransitions;
        if (a->b.f0) {
            t.v[0] = 0;
        }
        if (a->b.f1) {
            t.v[4] = 0;
        }
        UiObj_ConfigureTransitions(p, &t);
        UiObj_ShowTree(p);
        if (*(u32 *)(p + 0x84) != 0) {
            g = *(Tg **)(*(u32 *)(p + 0x84) + 0x7c);
        } else {
            g = 0;
        }
        if (p != 0) {
            ((Tg *)p)->f70 = 0xbb80;
        }
        if (g != 0) {
            g->f70 = 0xbb80;
        }
        UiElement_ApplyStoredImageListAttributes(p, 0, 0);
        UiElement_ApplyStoredImageListAttributes(g, 0, 0);
        break;
    }
    case 5:
        fl->f0 = 1;
        Map_SetLayerDrawingEnabled(0);
        Scene3D_SetBackdropDrawingEnabled(0);
        Scene3D_SetWeatherDrawingEnabled(0);
        break;
    case 8: {
        u32 r = MenuWidget_AreCompositeListElementsVisible();
        u8 *q = p + 0x24;
        u32 i = 0;
        goto cond;
body: {
            It *it;
            if (q != 0) {
                it = ((It **)*(u32 *)(p + 0x28))[i];
            } else {
                it = 0;
            }
            i++;
            if (it->k == 2) {
                it->b = r;
            }
        }
cond:
        if (i < *(u32 *)(p + 0x2c)) goto body;
        if (fl->f1) {
            UiObj_HideTree(p);
            fl->f1 = 0;
        }
        break;
    }
    case 4:
        Map_SetLayerDrawingEnabled(1);
        Scene3D_SetBackdropDrawingEnabled(1);
        Scene3D_SetWeatherDrawingEnabled(1);
        break;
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

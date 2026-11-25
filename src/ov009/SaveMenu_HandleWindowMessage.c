#include "types.h"

typedef struct A {
    u8 pad[0x24];
    u8 o24[0x58];
    struct A *p7c;
    u8 o80[4];
} A;

typedef struct {
    u32 pad[5];
    A *w14;
} W;

typedef struct {
    u32 w0;
} G;

extern G *gSaveMenu;
extern void *UiElements_BuildFromLayout(void *p, u32 a, u32 b, void *o);
extern W *UiElement_FindById(void *p, u32 i);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);
extern u32 func_0210ced4(void);
extern void func_ov009_02133478(void *a);
extern void UiText_SetMessage(void *w, u16 s, u32 z);
extern void UiList_SetItemDrawCallback(void *p, void *f);
extern void UiObj_ShowTree(void *p);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);
extern void UiTextPanel_HideById(u32 v);
extern void func_020b1834(void *p);
extern void SaveMenu_UpdateSlotRow(void);

u32 SaveMenu_HandleWindowMessage(A *a, u32 *b)
{
    u32 v;
    W *w;
    u32 s;

    switch (*b) {
    case 1:
        v = gSaveMenu->w0;
        if (a != 0) {
            UiElements_BuildFromLayout(a->o24, v, 0, a);
        }
        a->p7c = UiElement_FindById(a->o24, 0x10)->w14;
        UiList_InitHitRects(a->p7c, a->o80, 0x38, 0);
        w = UiElement_FindById(a->o24, 0xe);
        switch (func_0210ced4()) {
        case 0:
        case 3:
            s = 0xcb8d;
            func_ov009_02133478(UiElement_FindById(a->o24, 0));
            break;
        case 1:
        case 2:
            s = 0xcb8e;
            break;
        }
        UiText_SetMessage(w, s, 0);
        UiList_SetItemDrawCallback(a->p7c, SaveMenu_UpdateSlotRow);
        UiObj_ShowTree(a);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 1, 0x23de, 0);
        break;
    case 5:
        HitRects_Register(a->o80);
        break;
    case 4:
        HitRects_Unregister(a->o80);
        UiTextPanel_HideById(1);
        break;
    case 8:
        if (a->p7c != 0 && a->p7c->p7c != 0) {
            func_020b1834(a->p7c->p7c->o24);
        }
        break;
    }
    return 0;
}

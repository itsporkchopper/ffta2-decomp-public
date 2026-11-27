#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 b7c; u8 pad7d[3]; u8 b80; u8 b81; u8 b82; u8 b83; u8 b84; u8 b85; } O;
typedef struct { u32 id; u32 *p; } M;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } R;
typedef struct { s16 pad[6]; s16 hc; s16 he; } W;
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p[4]; } T;
extern T gUiWindowItemRewardIndicatorTransitions;
extern R *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern W *UiElement_FindById(void *a, s32 b);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(void *o, void *t);
extern void UiObj_ShowTree(void *o);
extern void UiElement_ApplyReferencedImageListAttributesThunk(void *a, s32 b, s32 c);
extern void UiWindow_AnimateItemRewardIndicator(void *o);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleItemRewardIndicatorMessage(O *o, M *m)
{
    R *r;
    W *w;
    T t;
    u32 k;
    switch (m->id) {
    case 1:
        k = m->p[0];
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->b24, k, 5, o);
        }
        o->b7c = 3;
        w = UiElement_FindById(o->b24, 0xd);
        o->b80 = w->hc;
        o->b81 = w->he;
        o->b82 = 0;
        o->b83 = 0;
        o->b84 = 0;
        o->b85 = 0;
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        t = gUiWindowItemRewardIndicatorTransitions;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 4;
        break;
    case 8:
        UiWindow_AnimateItemRewardIndicator(o);
        break;
    case 10:
        UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(o->b24, 0), 0, 0);
        break;
    case 6:
        o->b7c = 6;
        break;
    default:
        Stub_ReturnZero(o, 0);
        return;
    }
    return 0;
}

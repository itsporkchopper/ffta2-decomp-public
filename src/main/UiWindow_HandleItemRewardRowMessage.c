#include "types.h"
typedef struct { u8 pad[0x24]; u8 b24[0x58]; u8 b7c; u8 pad7d[3]; u8 b80; u8 b81; u16 h82; u32 f84; u32 f88; u32 f8c; } O;
typedef struct { u32 id; u8 *p; } M;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } R;
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p[4]; } T;
typedef struct { u8 b0; u8 b1; u16 h2; u32 f4; u32 f8; } I;
extern T gUiWindowItemRewardRowTransitions;
extern u32 ItemIcon_GetBankIndex(u32 a);
extern u32 ResourceLoad_Start(void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(u32 a);
extern R *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiWindow_PopulateItemRewardRow(void *o, u32 a);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(void *o, void *t);
extern void UiObj_ShowTree(void *o);
extern void UiObj_HideTree(void *o);
extern void Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleItemRewardRowMessage(O *o, M *m)
{
    I *in;
    u32 v;
    u32 k;
    R *r;
    T t;
    struct { u8 b0; u8 b1; u32 f8; } req;
    switch (m->id) {
    case 1:
        in = (I *)m->p;
        o->b80 = in->b0;
        o->b81 = 0;
        o->h82 = in->h2;
        o->f84 = in->f4;
        o->f88 = in->f8;
        o->b7c = 1;
        v = ItemIcon_GetBankIndex(o->h82);
        req.b0 = 10;
        req.b1 = 5;
        req.f8 = v << 16;
        o->f8c = ResourceLoad_Start(&req, 1, o);
        break;
    case 7:
        k = o->f88;
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(o->b24, k, 6, o);
        }
        UiWindow_PopulateItemRewardRow(o, o->f84);
        if (o->f8c != 0) {
            ResourceLoad_RequestDestroy(o->f8c);
            o->f8c = 0;
        }
        o->b7c = 3;
        UiObj_SetRect(o, r->h4, (s16)(r->h6 + r->ha * o->b80), r->h8, r->ha);
        t = gUiWindowItemRewardRowTransitions;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        break;
    case 5:
        o->b7c = 4;
        break;
    case 8:
        v = o->b81;
        if (v != 0) {
            v--;
            o->b81 = v;
            if ((v & 0xff) == 0) UiObj_HideTree(o);
        }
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

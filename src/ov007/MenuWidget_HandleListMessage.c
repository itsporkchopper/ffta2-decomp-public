#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad1[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 pad80b : 26;
    u8 f84;
    u8 pad2[0x94 - 0x85];
    u8 f94[0x1d8 - 0x94];
    u8 *f1d8;
} O;

typedef struct { u16 a, b; } H;
typedef struct { u8 pad[4]; s16 a4; s16 a6; u16 a8; u16 aa; } R;
typedef struct { u8 pad[0x14]; u8 *f14; } P14;
typedef struct { u8 pad[0xbf]; u8 fbf; } Q;

extern void func_020b18dc(void *p, u32 i);
extern R *UiElements_BuildFromLayout(void *p, void *a, u32 b, void *c);
extern P14 *UiElement_FindById(void *p, u32 i);
extern void UiList_SetItemDrawCallback(void *p, void *f);
extern void func_ov007_021371d0(O *o, void *a, u32 b);
extern void UiObj_SetRect(O *o, s32 a, s32 b, u32 c, u32 d);
extern void MenuWidget_AdjustListViewport(O *o);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(O *o, void *p);
extern void UiObj_ShowTree(O *o);
extern void HitRects_Register(void *p);
extern void UiObj_HideTree(O *o);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *a, u32 b, u32 c, u32 d, u32 e);
extern u32 UiObj_CallHandler(void *p);
extern void HitRects_Unregister(void *p);
extern void UiObj_Destroy(O *o);
extern u32 Stub_ReturnZero(O *o, u32 a);
extern void *func_020f86fc(void);
extern void *func_0210649c(void);
extern void *ClanPub_GetResource(void);
extern u8 data_ov007_02142970[];
extern H data_ov007_021425fe[];
extern void func_ov007_0213751c(void);

u32 MenuWidget_HandleListMessage(O *o, u32 *m)
{
    switch (m[0]) {
    case 1: {
        u8 *a = (u8 *)m[1];
        void *v;
        R *r;
        H tmp[4];
        P14 *p;
        o->f7c = 2;
        o->f84 = a[0];
        if (o) {
            func_020b18dc(o->f94 - 0x70, 0x3e);
        }
        switch (data_ov007_02142970[0]) {
        case 0:
            v = func_020f86fc();
            break;
        case 1:
            v = func_0210649c();
            break;
        case 2:
            v = ClanPub_GetResource();
            break;
        default:
            v = 0;
            break;
        }
        if (o) {
            r = UiElements_BuildFromLayout((u8 *)o + 0x24, v, 0, o);
        } else {
            r = 0;
        }
        p = UiElement_FindById((u8 *)o + 0x24, 0xf);
        o->f1d8 = p->f14;
        {
            u8 v1 = a[1];
            if (o->f1d8) {
                ((Q *)o->f1d8)->fbf = v1;
            }
        }
        UiList_SetItemDrawCallback(o->f1d8, func_ov007_0213751c);
        func_ov007_021371d0(o, *(void **)(a + 4), 1);
        *(u32 *)((u8 *)o + 0x80) = 0;
        UiObj_SetRect(o, r->a4, r->a6, r->a8, r->aa);
        MenuWidget_AdjustListViewport(o);
        UiList_InitHitRects(o->f1d8, o->f94, 0xffff, 0);
        {
            u32 i;
            H *d = tmp;
            H *sp = data_ov007_021425fe;
            for (i = 4; i != 0; i--) {
                *d = *sp;
                sp++;
                d++;
            }
        }
        UiObj_ConfigureTransitions(o, tmp);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        HitRects_Register(o->f94);
        o->b0 = 1;
        break;
    case 8:
        if (!o->b5 && o->b1) {
            UiObj_HideTree(o);
            o->b1 = 0;
        }
        break;
    case 12:
        if (!o->b5) {
            u8 *t = o->f1d8;
            u32 a = Pad_GetPressed();
            u32 b = Pad_GetRepeat();
            u32 c = Pad_GetHeld();
            UiList_HandleInput(t, a, b, c, Touch_GetFlags());
        }
        break;
    case 13:
        return UiObj_CallHandler(*(void **)(data_ov007_02142970 + 8));
    case 4:
        HitRects_Unregister(o->f94);
        break;
    case 6:
        o->b3 = 1;
        if (o->b4) {
            UiObj_Destroy(o);
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}

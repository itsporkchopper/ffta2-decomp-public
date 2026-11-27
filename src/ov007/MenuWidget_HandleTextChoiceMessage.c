#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x7c - 0x20];
    u8 b7c;
    u8 pad2[3];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 sub[0x1c8 - 0x84];
    u8 b1c8;
} O;
typedef struct {
    u32 w0;
    u8 *arg;
} M;
typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;
typedef struct {
    u8 pad[8];
    s32 pad8 : 22;
    s32 f : 1;
    s32 pad9 : 9;
    s16 xc;
    s16 ye;
    u16 w10;
    u16 h12;
} B;
typedef struct {
    s16 h[8];
} T;
typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} Rc;

extern u8 gMenuWidgetResourceSource[];
extern u16 gMenuWidgetTextChoiceMessageIdPrefixStorage[];
extern T gMenuWidgetTextChoiceTransitionStorage;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern R *UiElements_BuildFromLayout(void *p, u32 a, u32 b, void *o);
extern void UiObj_SetRect(O *o, s32 a, s32 b, u32 c, u32 d);
extern u32 MenuWidget_CollectTextChoiceElements(O *o, B **out);
extern void HitRects_Init(void *p);
extern u8 MenuWidget_GetListPresetCode(u32 m, u32 i);
extern void UiText_SetMessage(B *b, u32 id, u32 z);
extern s32 Msg_MeasureMaxLineWidth(u32 id, u32 v);
extern void HitRects_Add(void *p, Rc *r, u32 n);
extern void MenuWidget_SetTextChoiceSelection(O *o, u32 idx);
extern void UiObj_ConfigureTransitions(O *o, T *t);
extern void UiObj_ShowTree(O *o);
extern void HitRects_Register(void *p);
extern void UiObj_HideTree(O *o);
extern void HitRects_Unregister(void *p);
extern void UiObj_Destroy(O *o);
extern u32 Stub_ReturnZero(O *o, u32 a);

u32 MenuWidget_HandleTextChoiceMessage(O *o, M *m)
{
    u8 *arg;
    B *arr[3];
    Rc rc;
    T tmp;
    R *r;
    s32 n;
    u32 id;
    s32 i;
    switch (m->w0) {
    case 1:
        arg = m->arg;
        o->b7c = 1;
        switch (gMenuWidgetResourceSource[0]) {
        case 0:
            id = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            id = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            id = ClanPub_GetResource();
            break;
        default:
            id = 0;
            break;
        }
        if (o == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout((u8 *)o + 0x24, id, 9, o);
        }
        UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
        *(u32 *)((u8 *)o + 0x80) = 0;
        o->b1c8 = arg[0];
        n = MenuWidget_CollectTextChoiceElements(o, arr);
        HitRects_Init(o->sub);
        if (n != 0) {
            i = 0;
            goto c1;
b1:
            {
                u32 t = gMenuWidgetTextChoiceMessageIdPrefixStorage[MenuWidget_GetListPresetCode(o->b1c8, (u8)i)];
                UiText_SetMessage(arr[i], t, 0);
                rc.x0 = o->x + arr[i]->xc;
                rc.y0 = o->y + arr[i]->ye;
                rc.x1 = rc.x0 + Msg_MeasureMaxLineWidth(t, 0);
                rc.y1 = rc.y0 + arr[i]->h12;
                HitRects_Add(o->sub, &rc, 4);
            }
            i++;
c1:
            if (i < n) goto b1;
            goto c2;
b2:
            arr[i]->f = 0;
            i++;
c2:
            if (i < 3) goto b2;
        }
        MenuWidget_SetTextChoiceSelection(o, arg[1]);
        tmp = gMenuWidgetTextChoiceTransitionStorage;
        UiObj_ConfigureTransitions(o, &tmp);
        UiObj_ShowTree(o);
        break;
    case 5:
        HitRects_Register(o->sub);
        o->f0 = 1;
        break;
    case 8:
        if (o->f1) {
            UiObj_HideTree(o);
            o->f1 = 0;
        }
        break;
    case 4:
        HitRects_Unregister(o->sub);
        break;
    case 6:
        o->f3 = 1;
        if (o->f4) {
            UiObj_Destroy(o);
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}

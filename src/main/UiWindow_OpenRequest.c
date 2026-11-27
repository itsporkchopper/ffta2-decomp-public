#include "types.h"

typedef struct M {
    u8 pad0[8];
    u32 pad : 19;
    u32 t : 3;
    u32 rest : 10;
} M;

typedef struct R {
    u8 pad0[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;

typedef struct O {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[0x24 - 0x20];
    u8 f24[8];
    u32 f2c;
    u8 pad30[0x6a - 0x30];
    u8 f6a;
    u8 pad6b[0x80 - 0x6b];
    u8 f80, f81, f82, f83;
    s16 f84;
    s16 f86;
    u8 pad88[0x98 - 0x88];
    u32 f98;
    u8 pad9c[0xa3 - 0x9c];
    u8 fa3;
    u32 fa4;
    u32 fa8;
} O;

extern void UiWindow_StartTextRequest(O *o);
extern void UiWindow_StartChoiceRequest(O *o);
extern void UiWindow_OpenQueuedMessageRequest(O *o);
extern void UiWindow_OpenLoadedMessageRequest(O *o);
extern void UiWindow_ShowRequestTree(O *o);
extern R *UiElements_BuildFromLayout(void *p, u32 a, u32 b, O *o);
extern M *UiElement_FindById(void *p, u32 i);
extern void UiImage_SetRelativePolygonId(M *m, u32 v);
extern void UiObj_SetRect(O *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(O *o);

static inline R *lk(O *o, u32 a, u32 b)
{
    if (o == 0) return 0;
    return UiElements_BuildFromLayout(o->f24, a, b, o);
}

void UiWindow_OpenRequest(O *o)
{
    R *r;
    u32 i;
    o->fa8 &= ~2;
    switch (o->f80 - 0x80) {
    case 0:
        UiWindow_StartTextRequest(o);
        return;
    case 1:
        UiWindow_StartChoiceRequest(o);
        return;
    case 2:
        UiWindow_OpenQueuedMessageRequest(o);
        return;
    case 3:
        UiWindow_OpenLoadedMessageRequest(o);
        return;
    case 4:
        UiWindow_ShowRequestTree(o);
        return;
    }
    o->f84 = o->f1c;
    o->f86 = o->f1e;
    r = lk(o, o->f98, o->f81);
    if (o->f82 != 0xff) {
        i = 0;
        goto cond;
    body:
        {
            M *m = UiElement_FindById(o->f24, i);
            if (m->t == 2) UiImage_SetRelativePolygonId(m, o->f82);
            i++;
        }
    cond:
        if (i < o->f2c) goto body;
    }
    o->fa3 = 1;
    o->fa4 = 0;
    o->f6a = 0;
    UiObj_SetRect(o, r->h4, r->h6, r->h8, r->ha);
    UiObj_ShowTree(o);
}

#include "types.h"

typedef struct W {
    u8 pad1[0x7c];
    u8 *f7c;
    u8 pad2[0x1e];
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} W;

typedef struct O {
    u8 pad[8];
    u32 f8;
} O;

extern void UiElement_SetVisibleWithChildren(void *p, u32 f);
extern O *UiElement_GetFollowingElement(void *p, s32 a);
extern u32 UiImage_GetDescriptorTextureRectIndex(O *o);
extern void UiImage_SetTextureRectIndex(O *o, u32 v);

static inline s32 pos(W *w)
{
    if (w == 0) {
        return 0;
    }
    return w->f9e * (w->fa6 + w->fa4) + (w->fa8 + w->fa2);
}

void UiList_UpdateSelectedRowMarker(W *w, s32 unused, s32 k)
{
    u8 *lr = w != 0 ? w->f7c : 0;
    u32 v = 0;
    u8 *q;
    void *s;
    O *o;

    if (k == pos(w)) {
        v = 1;
    }
    q = lr + 0x24;
    s = q != 0 ? **(void ***)(lr + 0x28) : 0;
    UiElement_SetVisibleWithChildren(s, v);
    o = UiElement_GetFollowingElement(s, 3);
    v = UiImage_GetDescriptorTextureRectIndex(o);
    if (k == pos(w)) {
        v = (u8)(v + 1);
    }
    UiImage_SetTextureRectIndex(o, v);
    o->f8 |= 0x400000;
}

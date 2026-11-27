#include "types.h"

typedef struct { u8 pad[0x7c]; u16 f7c; u8 idx; u8 p3; u8 *h[1]; } P;
typedef struct { u32 pad[7]; P *f1c; } G;
typedef struct { s32 f0; s32 f4; s32 b0 : 1; } M;
typedef struct { u8 pad[8]; s32 f8; u32 pad2[3]; u32 pad3 : 2; u32 f20_2 : 1; u32 rest : 29; s32 fc; } X;
typedef struct { u8 pad[8]; u32 f8; u32 fc; u8 pad2[0x10]; u32 pad3 : 2; u32 b2 : 1; u32 rest : 29; } Y;
extern G gUiWindows;
extern void UiSequence_TryAdvanceWindowRequest(void *);
extern s32 UiWindow_CanReopenTextRequest(void *);
extern u8 *UiWindow_GetTextRequestDescriptor(void *);
extern void UiWindow_ReplaceTextRequestMessage(void *, u32);
extern void UiWindow_OpenRequest(void *);
extern void *UiWindow_GetRequestObjectId(void *);
extern void Obj_SetWindowFrameColorPreset(void *, s32);

void UiWindow_ReplaceAlternatingTextRequest(u32 a, M *m)
{
    s32 v;
    s32 md;
    s32 t;
    void *h;
    P *p;
    Y *y;
    p = gUiWindows.f1c;
    t = 0;
    if (p == 0) return;
    p->f7c = a;
    v = 0;
    if (m != 0) {
        v = m->f0;
        if (v >= 2) v = 0;
    }
    if (m != 0) {
        if (m->f4 == 1) t = 1;
    }
    switch (v) {
    case 0:
        md = 0;
        break;
    case 1:
        md = 1;
        break;
    default:
        md = 0;
        break;
    }
    if (p->idx != 0xff) {
        u32 *q = (u32 *)p->h[p->idx];
        q[0xa8 / 4] |= 0x10;
        UiSequence_TryAdvanceWindowRequest(q);
    }
    p->idx = (p->idx == 0);
    h = p->h[p->idx];
    if (UiWindow_CanReopenTextRequest(h) == 0) {
        UiSequence_TryAdvanceWindowRequest(h);
        p->idx = 0xff;
        return;
    }
    y = (Y *)UiWindow_GetTextRequestDescriptor(h);
    y->f8 = md;
    y->b2 = t;
    y->fc = (m->b0 != 0) ? 0 : 2;
    UiWindow_ReplaceTextRequestMessage(h, a);
    UiWindow_OpenRequest(h);
    if (m->b0 == 0) {
        Obj_SetWindowFrameColorPreset(UiWindow_GetRequestObjectId(h), 0);
    }
}

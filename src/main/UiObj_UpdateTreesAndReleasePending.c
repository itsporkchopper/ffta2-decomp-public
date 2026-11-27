#include "types.h"

typedef struct T {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x10];
    u8 f18;
    u8 pad19[0x27];
    u32 h0 : 1;
    u32 h1 : 1;
    u32 h2 : 1;
    u32 h3 : 29;
    u8 pad44[0x1e];
    u8 f62;
    u8 pad63[8];
    u8 f6b;
    u8 pad6c[0xc];
    u32 g0 : 6;
    u32 g6 : 1;
    u32 g7 : 1;
} T;

typedef struct { u32 a, b, c; } V3;
typedef struct { u8 pad[0x70]; T *t[0x1c]; } Tab;

extern const V3 gUiObjUpdateMessageTemplate;
extern Tab gUiObjectRegistry;
extern s32 UiObj_CallHandler(T *t, void *v);
extern T *UiObj_StepPreorderCursor(T *t, T **out);
extern void UiObj_ReleaseTreeRecords(T *t);
extern void UiElements_UpdateImageOffsets(void *p);

#pragma opt_strength_reduction off
void UiObj_UpdateTreesAndReleasePending(u32 a)
{
    T *n;
    V3 v = gUiObjUpdateMessageTemplate;
    Tab *tb = &gUiObjectRegistry;
    s32 i = 0;
    T *o;
    goto cond;
body:
    o = tb->t[i];
    if (o == 0) goto next;
    if (o->f4 != 0) return;
    if (o->g6 != 0) {
        UiObj_ReleaseTreeRecords(o);
        goto next;
    }
    if (o->g7 == 0 && o->f6b == a) {
        UiObj_CallHandler(o, &v);
        if (o->h0 != 0 && o->h2 != 0) {
            UiElements_UpdateImageOffsets((u8 *)o + 0x24);
        }
    }
    if (o->f18 == 0) goto next;
    for (;;) {
        o = UiObj_StepPreorderCursor(o, &n);
        if (o == 0) break;
        if (n == 0) continue;
        if (n->g7 == 0 && n->f6b == a) {
            UiObj_CallHandler(n, &v);
            if (n->h0 != 0 && n->h2 != 0) {
                UiElements_UpdateImageOffsets((u8 *)n + 0x24);
            }
        }
    }
next:
    i++;
cond:
    if (i < 0x1c) goto body;
}
#pragma opt_strength_reduction reset

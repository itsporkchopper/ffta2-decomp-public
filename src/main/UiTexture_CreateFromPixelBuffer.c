#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p0, p1; } W;
typedef struct { W w; u8 pad[4]; u16 fc; u8 pad2[0xa]; void *f18; } T;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; s32 f10; T *f14; } E;
extern T *UiTexture_FindByName(s32);
extern T *UiTexture_ReserveCacheEntry(s32);
extern E *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(T *, s32, u32);
T *UiTexture_CreateFromPixelBuffer(W *src, s32 a, s32 name, u8 c) {
    T *t = UiTexture_FindByName(name);
    E *e;
    if (t == 0) {
        t = UiTexture_ReserveCacheEntry(name);
    } else if ((t->fc & 0x10) == 0) {
        return 0;
    }
    e = UiResource_GetFreeLoadRequest();
    e->f8 = 2;
    e->fa = 3;
    e->f14 = t;
    e->fc = c;
    t->w.p0 = src->p0;
    t->w.p1 = src->p1;
    t->w.p0.a = 0;
    ((u8 *)t)[7] = 0;
    t->fc |= 0x10;
    t->fc &= ~4;
    UiTexture_PrepareDataAndQueueUploads(e->f14, a, e->fc);
    t->f18 = e;
    return t;
}

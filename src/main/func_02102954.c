#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 f24; } O;
extern void *func_020a193c(u32 a, s32 b);
extern void Heap_FreeById(u32 a, s32 *p);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ResourceHeap_Free(u32 a, void *p);
extern void Mem_FreeThunk(u8 *p);
void func_02102954(O *o, s32 a)
{
    u32 i;
    u32 n;
    void *r;
    if (o->f1c != -1) {
        if (a != 0) {
            n = o->f14;
            r = func_020a193c(10, o->f1c);
            MI_CpuFill8(r, 0, n);
        }
        Heap_FreeById(10, &o->f1c);
    }
    if (o->fc != 0) {
        i = 0;
        goto cond;
    body:
        if (o->fc[i].p != 0) {
            ResourceHeap_Free(4, o->fc[i].p);
        }
        i++;
    cond:
        if (i < o->f8) goto body;
        ResourceHeap_Free(4, o->fc);
        o->fc = 0;
    }
    if (o->f18 != 0) {
        Mem_FreeThunk(o->f18);
        o->f18 = 0;
    }
}

#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 f24; } O;
extern void *func_020a193c(u32 a, s32 b);
extern void func_020a18a4(u32 a, s32 *p);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_021144c8(u32 a, void *p);
extern void func_0208610c(u8 *p);
void func_02102954(O *o, s32 a)
{
    u32 i;
    u32 n;
    void *r;
    if (o->f1c != -1) {
        if (a != 0) {
            n = o->f14;
            r = func_020a193c(10, o->f1c);
            func_02009594(r, 0, n);
        }
        func_020a18a4(10, &o->f1c);
    }
    if (o->fc != 0) {
        i = 0;
        goto cond;
    body:
        if (o->fc[i].p != 0) {
            func_021144c8(4, o->fc[i].p);
        }
        i++;
    cond:
        if (i < o->f8) goto body;
        func_021144c8(4, o->fc);
        o->fc = 0;
    }
    if (o->f18 != 0) {
        func_0208610c(o->f18);
        o->f18 = 0;
    }
}

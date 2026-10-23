#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 *f4;
    u32 f8;
    u8 fc : 1;
} S;

extern void func_02009650(u8 *, void *, u32);
extern u8 func_02084d58(u16, u8 *, s32);

void func_02085078(u8 *base, s32 unused, s32 idx, S *o)
{
    u32 off;
    u32 v;
    off = idx * 10;
    o->fc = 0;
    func_02009650(&base[off + 2], &o->f2, 4);
    func_02009650(&base[off + 6], &v, 4);
    o->f1 = *(base + off + 10);
    o->f4 = base + v;
    o->f8 = 0;
    o->f0 = func_02084d58(o->f2, o->f4, 0);
}

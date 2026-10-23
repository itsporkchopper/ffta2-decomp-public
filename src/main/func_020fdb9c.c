#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; } Fl;
typedef struct { u8 pad[0x98]; Fl f98; } O;
extern void *func_020b1888(void *p, u32 id);
extern u32 func_ov000_01ffcf68(void);
extern void func_020e6550(void *e, s32 a, u32 b);
extern void func_020e6524(void *o, s32 a, u32 b);
void func_020fdb9c(O *o, u32 id)
{
    s32 i = 0;
    u32 t;
    void *e;
    goto c;
b:
    if (id == func_ov000_01ffcf68()) goto done;
    i++;
c:
    if (i < 0x40) goto b;
done:
    if (o->f98.b0 != 0) {
        func_020e6550(func_020b1888((u8 *)o + 0x24, 8), 0, 0);
        e = func_020b1888((u8 *)o + 0x24, 0x10);
        func_020e6550(e, 2, func_ov000_01ffcf68());
    } else {
        func_020e6550(func_020b1888((u8 *)o + 0x24, 0), 0, 0);
    }
    t = func_ov000_01ffcf68();
    func_020e6550(func_020b1888((u8 *)o + 0x24, 0x1a), 2, t);
    if (o->f98.b1 == 0) {
        func_020e6550(func_020b1888((u8 *)o + 0x24, 0x1d), 2, t);
        func_020e6550(func_020b1888((u8 *)o + 0x24, 0x36), 2, t);
    }
    func_020e6550(func_020b1888((u8 *)o + 0x24, 0x22), 2, t);
    if (o->f98.b2 != 0) {
        func_020e6550(func_020b1888((u8 *)o + 0x24, 0x25), 2, t);
        func_020e6550(func_020b1888((u8 *)o + 0x24, 0x3a), 2, t);
    }
    func_020e6524(o, 2, t);
}

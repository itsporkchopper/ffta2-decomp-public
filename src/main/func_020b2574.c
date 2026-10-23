#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;

extern void func_020b24fc(O *o, s32 i, void *s);

void func_020b2574(O *o, u8 *s)
{
    if (o == 0) {
        return;
    }
    if (s != 0) {
        func_020b24fc(o, 0, s);
        func_020b24fc(o, 1, s + 8);
    } else {
        func_020b24fc(o, 0, 0);
        func_020b24fc(o, 1, 0);
    }
}

#include "types.h"

typedef struct {
    u8 b[0x44];
} Slot;

typedef struct {
    u8 pad[0x40];
    s16 f40;
} T;

typedef struct {
    u8 pad[0x143];
    u8 f43;
    u32 f44;
} T2;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

void func_0203f1f0(u8 *e, u32 v)
{
    s32 s;
    s16 *cnt;
    s32 off;
    u8 *q;
    s32 *row;
    u32 i;
    Slot *p;
    u32 z;
    u8 w;
    i = 0;
    q = e + 0x66;
    w = v & 1;
    row = (s32 *)(e + w * 16);
    cnt = (s16 *)(e + 0x140);
    z = 0;
    ((T *)(e + 0x100))->f40 = 0;
    goto c;
b:
    s = row[4 + i];
    if (s != -1) {
        if (s != 0) {
            *(s32 *)(e + ((T *)(e + 0x100))->f40 * 0x44 + 0x30) = s;
        }
        off = i * 0x44;
        p = (Slot *)(e + off);
        p->b[0x60] = z;
        p->b[0x61] = z;
        *(u16 *)(p->b + 0x62) = z;
        *(u16 *)(q + off) &= ~8;
        *(u16 *)(p->b + 0x64) = z;
        p->b[0x5a] = 0xff;
        *(u16 *)(p->b + 0x58) = 0xffff;
        *cnt = *cnt + 1;
    }
    i++;
c:
    if (i < 4) goto b;
    if (((T2 *)e)->f43 == v) return;
    ((T2 *)e)->f44 &= 0xffffae7f;
    ((T2 *)e)->f43 = v;
}

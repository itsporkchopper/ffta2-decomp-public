#include "types.h"
#pragma opt_common_subs off
#pragma opt_strength_reduction off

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



void func_0203f1f0(u8 *e, u32 v)
{
    u32 k;
    u32 z;
    u32 off;
    s32 s;
    s32 *row;
    u32 i;
    u8 w;
    k = 0xff;
    i = 0;
    w = v & 1;
    row = (s32 *)(e + w * 16);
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
        ((Slot *)(e + off))->b[0x60] = z;
        ((Slot *)(e + off))->b[0x61] = z;
        *(u16 *)(((Slot *)(e + off))->b + 0x62) = z;
        *(u16 *)(e + 0x66 + off) &= ~8;
        *(u16 *)(((Slot *)(e + off))->b + 0x64) = z;
        ((Slot *)(e + off))->b[0x5a] = k;
        *(u16 *)(((Slot *)(e + off))->b + 0x58) = 0xffff;
        *(s16 *)(e + 0x140) += 1;
    }
    i++;
c:
    if (i < 4) goto b;
    if (((T2 *)e)->f43 == v) return;
    ((T2 *)e)->f44 &= 0xffffae7f;
    ((T2 *)e)->f43 = v;
}


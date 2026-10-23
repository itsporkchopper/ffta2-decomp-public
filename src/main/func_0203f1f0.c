#include "types.h"

typedef struct {
    u8 pad[0x10];
    s32 f10[8];
    u8 pad2[0x140 - 0x30];
    s16 f140;
    u8 pad3;
    u8 f143;
    u32 f144;
} E;

#pragma opt_strength_reduction off
void func_0203f1f0(u8 *e, u32 v)
{
    u32 i = 0;
    u8 w = v & 1;
    s32 *row = (s32 *)(e + w * 16);
    s32 s;
    u8 *p;
    u8 *q = e + 0x66;
    s32 off;
    ((E *)e)->f140 = 0;
    goto c;
b:
    s = row[4 + i];
    if (s != -1) {
        if (s != 0) {
            *(s32 *)(e + ((E *)e)->f140 * 0x44 + 0x30) = s;
        }
        off = i * 0x44;
        p = e + off;
        p[0x60] = 0;
        p[0x61] = 0;
        *(u16 *)(p + 0x62) = 0;
        *(u16 *)(q + off) &= ~8;
        *(u16 *)(p + 0x64) = 0;
        p[0x5a] = 0xff;
        *(u16 *)(p + 0x58) = 0xffff;
        ((E *)e)->f140 = ((E *)e)->f140 + 1;
    }
    i++;
c:
    if (i < 4) goto b;
    if (((E *)e)->f143 == v) return;
    ((E *)e)->f144 &= 0xffffae7f;
    ((E *)e)->f143 = v;
}

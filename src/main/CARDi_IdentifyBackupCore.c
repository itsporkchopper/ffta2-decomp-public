#include "types.h"
typedef struct { u32 f0; u32 f4; u8 pad8[0x10]; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; u32 f40; u32 f44; u8 f48; u8 pad49[3]; u32 f4c; } Q;
typedef struct { Q *f0; } G;
extern G gCardCommonAndThreadStack;
extern void MI_CpuFill8(void *, u32, u32);
void CARDi_IdentifyBackupCore(s32 a) {
    Q *q = gCardCommonAndThreadStack.f0;
    u32 bit;
    u32 kind;
    MI_CpuFill8(&q->f18, 0, 0x48);
    q->f4 = a;
    q->f4c = 0x3f;
    if (a == 0) return;
    bit = 1 << ((a >> 8) & 0xff);
    kind = a & 0xff;
    q->f18 = bit;
    q->f48 = 0xff;
    if (kind == 1) {
        switch (bit) {
        case 0x200:
            q->f20 = 0x10;
            q->f24 = 1;
            q->f28 = 5;
            q->f48 = 0xf0;
            break;
        case 0x2000:
            q->f20 = 0x20;
            q->f24 = 2;
            q->f28 = 5;
            q->f48 = 0;
            break;
        case 0x10000:
            q->f20 = 0x80;
            q->f24 = 2;
            q->f28 = 10;
            q->f48 = 0;
            break;
        default:
            goto fail;
        }
        q->f1c = q->f20;
        q->f4c |= 0x340;
        return;
    } else if (kind == 2) {
        switch (bit) {
        case 0x40000:
        case 0x80000:
        case 0x100000:
            q->f2c = 0x19;
            q->f30 = 300;
            q->f44 = 300;
            q->f3c = 0x1388;
            q->f4c |= 0x480;
            break;
        case 0x200000:
            q->f2c = 0x17;
            q->f30 = 300;
            q->f3c = 500;
            q->f40 = 0x1388;
            q->f34 = 10000;
            q->f38 = 60000;
            q->f48 = 0;
            q->f4c |= 0x80; q->f4c |= 0x400; q->f4c |= 0x1000;
            break;
        case 0x400000:
            q->f3c = 600;
            q->f40 = 3000;
            q->f34 = 0x59d8;
            q->f38 = 800000;
            q->f48 = 0;
            q->f4c |= 0x1000;
            break;
        case 0x800000:
            q->f3c = 1000;
            q->f40 = 3000;
            q->f34 = 0x109a0;
            q->f38 = 160000;
            q->f48 = 0;
            q->f4c |= 0x1000;
            break;
        default:
            goto fail;
        }
        q->f1c = 0x10000;
        q->f20 = 0x100;
        q->f24 = 3;
        q->f28 = 5;
        q->f4c |= 0xb40;
        return;
    } else if (kind == 3) {
        if (bit == 0x2000 || bit == 0x8000) {
            q->f20 = bit;
            q->f1c = bit;
            q->f24 = 2;
            q->f48 = 0;
            q->f4c |= 0x340;
            return;
        }
    }
fail:
    q->f18 = q->f4 = 0;
    gCardCommonAndThreadStack.f0->f0 = 3;
}

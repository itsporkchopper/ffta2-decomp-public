#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 c[4];
    u8 f1c;
    u8 pad[3];
    u32 f20;
    u8 rest[0x54 - 0x24];
} S;

extern struct { u8 pad[0x44]; s32 f44; u32 f48; } data_0212eacc;
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02085df8(S *s);

#pragma opt_strength_reduction off
void func_0208817c(void)
{
    S s;
    s32 i;
    u32 c;
    u16 t;
    u16 *p;
    u16 *q;
    u32 z;
    u32 d;

    if (data_0212eacc.f44 == 0) {
        return;
    }
    func_02009594(&s, 0, 0x54);
    c = 0x7fff;
    s.c[3] = c;
    t = s.c[3];
    s.f4 = data_0212eacc.f48;
    i = 0;
    s.c[2] = t;
    s.c[1] = t;
    s.c[0] = t;
    s.f20 = 0;
    s.fc = 0x100000;
    s.f10 = 0xc0000;
    switch (data_0212eacc.f44) {
    default:
        p = s.c;
        d = 0x1f;
        goto c4;
    b4:
        p[i] = d;
        i++;
    c4:
        if (i < 4) goto b4;
        s.f1c = 10;
        break;
    case 1:
        q = s.c;
        goto c1;
    b1:
        q[i] = c;
        i++;
    c1:
        if (i < 4) goto b1;
        s.f1c = 0x1f;
        break;
    case 2:
        q = s.c;
        z = i;
        goto c2;
    b2:
        q[i] = z;
        i++;
    c2:
        if (i < 4) goto b2;
        s.f1c = 0x1f;
        break;
    case 3:
        p = s.c;
        z = i;
        goto c3;
    b3:
        p[i] = z;
        i++;
    c3:
        if (i < 4) goto b3;
        s.f1c = 0x10;
        break;
    }
    s.f20 = 0;
    func_02085df8(&s);
}

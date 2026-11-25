#include "types.h"
#pragma opt_lifetimes off

typedef struct O {
    u8 pad[0x56];
    s8 f56;
    s8 f57;
    u8 pad2[2];
    u8 f5a;
    u8 pad3[0xf4 - 0x5b];
    u8 ff4;
} O;

typedef struct X {
    u8 pad[4];
    O *f4;
    u8 pad2[0xc];
    s32 f14;
    s32 f18;
    s32 f1c;
} X;

typedef struct S {
    u8 pad[8];
    X *f8;
    void (*fc)(s32);
} S;

void UnitActor_RunAnimationSwitchFadeTask(S *self)
{
    X *x = self->f8;
    s32 i;
    s8 a, b;
    x->f4->ff4 |= 4;
    a = x->f4->f56;
    b = x->f4->f57;
    if (x->f14 == 0) {
        i = 0;
        goto c1;
    b1:
        x->f4->f57 = b - i;
        self->fc(1);
        i++;
    c1:
        if (i < 8) goto b1;
        self->fc(4);
    } else {
        self->fc(0xc);
    }
    i = 0x1f;
    goto c2;
b2:
    x->f4->f5a = i;
    self->fc(1);
    i -= 2;
c2:
    if (i >= 0) goto b2;
    x->f4->f5a = 0;
    x->f4->f56 = a;
    x->f4->f57 = b;
    i = 1;
    x->f18 = 1;
    goto c3;
b3:
    self->fc(i);
c3:
    if (x->f18 != 0) goto b3;
    i = 0;
    goto c4;
b4:
    x->f4->f5a = i;
    self->fc(1);
    i += 2;
c4:
    if (i < 0x1f) goto b4;
    x->f4->f5a = 0x1f;
    x->f4->ff4 &= ~4;
    x->f1c = 1;
}

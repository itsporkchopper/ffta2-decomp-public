#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 pad;
    u16 h4;
} P;
typedef struct {
    u32 a, b, c;
} T;
typedef struct {
    u8 pad[8];
    u32 state;
} O;

extern u32 data_02126168;
extern u8 data_0212616c[];
extern P *data_0212618c;
extern u16 data_02126160;
extern T data_021260d8[];
extern u16 data_0212615e;

extern void func_02009594(u8 *p, u32 v, u32 n);
extern void func_0201ee78(u32 n);
extern void func_0201db30(u32 a, u32 b, u32 c, u32 d);
extern void func_0201dcc4(u32 a);

void func_0201f1f4(O *self)
{
    T *t;
    u32 z;
    switch (self->state) {
    case 0:
        z = 0;
        data_02126168 = z + 1;
        data_0212618c = (P *)data_0212616c;
        func_02009594(data_0212616c, z, 8);
        data_0212618c->h4 = 1;
        self->state = 1;
        return;
    case 1:
        if (data_0212618c->h4 == 1) {
            z = 0;
        data_02126168 = z + 1;
            data_0212618c = (P *)data_0212616c;
            func_02009594(data_0212616c, z, 8);
            data_0212618c->h4 = 1;
        }
        data_02126160 = data_0212618c->h4;
        if (data_0212618c->h4 == 9) {
            func_0201ee78(0);
        }
        t = &data_021260d8[data_02126160];
        func_0201db30(0, t->a, t->b, 0x80);
        data_0212615e = 0xffff;
        self->state = 3;
        return;
    case 3:
        if (data_0212615e == 0xffff) {
            return;
        }
        if (!(data_0212615e & 0x8000)) {
            return;
        }
        *(vu32 *)0x04000540 = 1;
        func_0201dcc4(0x80);
        data_0212615e = data_0212615e & 0x7fff;
        data_0212618c->h4 = data_0212615e;
        self->state = 1;
        return;
    }
}

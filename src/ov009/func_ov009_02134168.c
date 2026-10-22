#include "types.h"

typedef struct {
    u32 w0;
    u8 pad[0x28 - 4];
} E;

typedef struct {
    u8 pad[0x2c];
    u32 w2c;
    u8 pad30[0x1ec - 0x30];
    E e[1];
} G;

extern G *data_ov009_02134e6c;
extern void func_0201e80c(u32 a, u32 b, u32 c);
extern void func_0210dd04(u32 a, u32 b);
extern void func_02091a9c(u32 a);
extern void func_ov009_02133db0(u32 a, u32 b);

void func_ov009_02134168(u32 a, u32 b, s32 idx, u32 flag)
{
    func_0201e80c(a, b, 0);
    if (flag != 0) {
        func_0210dd04(a, 0x90ab);
    }
    data_ov009_02134e6c->w2c = 0;
    func_02091a9c(idx + 1);
    func_ov009_02133db0(a, 0xcb83);
    data_ov009_02134e6c->e[idx].w0 = 0;
}

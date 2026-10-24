#pragma opt_strength_reduction off
#include "types.h"

typedef struct E { u8 cnt; u8 name[0x43]; u32 h; } E;
typedef struct Buf { u8 b[0x40]; } Buf;
extern E data_02128a3c[4];
extern Buf data_02119900;
extern void func_020140f0(u8 *b, u8 *s);
extern s32 func_02014120(u8 *a, u8 *b);
extern void func_020423a0(u32 h);
extern void func_0202802c(E *e);

void func_02028198(u32 *out, u8 *name, u32 flag)
{
    Buf buf = data_02119900;
    u8 i;
    E *e;
    func_020140f0(buf.b, name);
    i = 0;
    goto test;
body:
    e = &data_02128a3c[i];
    if (func_02014120(e->name, buf.b) == 0) {
        e->cnt = e->cnt - 1;
        if (flag == 0) {
            if (e->cnt != 0) return;
        }
        func_020423a0(e->h);
        func_0202802c(e);
        *out = 0;
        return;
    }
    i = i + 1;
test:
    if (i < 4) goto body;
    if (flag != 0) {
        *out = 0;
    }
}

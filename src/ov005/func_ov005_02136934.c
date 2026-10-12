#include "types.h"

typedef struct E { s8 c[5]; } E;
typedef struct S { u8 pad[0x3e8]; s32 idx; } S;
extern S *data_ov005_02138dc0;
extern u8 *func_020e89a0(void);
extern s32 func_020e88e8(s32);
extern s32 func_020e89b4(s32);
extern s32 func_020e8a94(s32);
extern s32 func_ov005_021335f8(void);

s32 func_ov005_02136934(void)
{
    s32 r = 0xabf9;
    s32 i;
    u8 *base;
    base = func_020e89a0();
    i = 0;
    goto c;
b:
    {
        s8 *q = (s8 *)(base + data_ov005_02138dc0->idx * 5);
        s32 c;
        q += i;
        c = q[0x74];
        if (c == 0) goto e;
        if (func_020e88e8(c) == 0x20) {
            r = 0xabfa;
            if (func_020e8a94(func_020e89b4(c)) != 0) r = 0xabfb;
        }
        i++;
    }
c:
    if (i < 4) goto b;
e:
    if (func_ov005_021335f8() != 0) r = 0xabfb;
    return r;
}

#include "types.h"

typedef struct G {
    u8 pad0[0x100];
    s32 f100;
} G;

extern G *data_ov006_02136200;
extern u8 *func_020e89a0(void);
extern u8 *func_020cb688(void);
extern void func_ov006_02134074(s32, s32, u8 *, s32);

void func_ov006_02134234(void)
{
    u8 *w = func_020e89a0();
    u8 *base = w + data_ov006_02136200->f100 * 5;
    s32 j;
    s32 k;
    j = k = 0;
    goto cond;
body:
    if (*(s8 *)(base + j + 0x74) != 0) {
        u8 *q = func_020cb688();
        func_ov006_02134074(q[0xa], k, q, 0);
        func_ov006_02134074(q[0xb], k, q, 1);
        func_ov006_02134074(q[0xc], k, q, 2);
        func_ov006_02134074(q[0xd], k, q, 3);
        func_ov006_02134074(q[0xe], k, q, 4);
        func_ov006_02134074(q[0xf], k, q, 5);
        func_ov006_02134074(q[0x10], k, q, 6);
        func_ov006_02134074(q[0x11], k, q, 7);
        k++;
    }
    j++;
cond:
    if (j < 5) goto body;
}

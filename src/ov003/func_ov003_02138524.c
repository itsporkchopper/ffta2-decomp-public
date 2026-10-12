#include "types.h"

typedef struct { u8 pad0[0x100]; s16 id; u8 pad1[0xd6]; u8 *d8; } G0;
typedef struct { u8 pad[0x8300]; u8 pad2[0x7c]; s16 h; } G1;
extern u8 *data_ov003_0213f0a0;
extern const s8 data_ov003_0213ee2c[];
extern s32 func_020918b4(void);
extern s32 func_020cad30(s32 a);
extern void func_0204d684(u16 a, void *b);
extern u16 func_0204c7f0(void *a);

void func_ov003_02138524(void)
{
    u8 buf[0x160];
    s16 id;
    u8 *d;
    s16 *t;
    s32 k;
    if (*(s16 *)(data_ov003_0213f0a0 + 0x837c) != -1) return;
    if (func_020918b4() != 0) return;
    if (func_020cad30(*(s16 *)(data_ov003_0213f0a0 + 0x100)) == 0) return;
    id = *(s16 *)(data_ov003_0213f0a0 + 0x100);
    d = *(u8 **)(data_ov003_0213f0a0 + 0xd8);
    func_0204d684((s16)(id + 0xfa0), buf);
    k = data_ov003_0213ee2c[id];
    *(s16 *)(buf + 0) = 0;
    *(s16 *)(buf + 2) = 0;
    *(s32 *)(buf + 0x154) = 1;
    *(u16 *)(data_ov003_0213f0a0 + 0x837c) = func_0204c7f0(buf);
    *(s32 *)(data_ov003_0213f0a0 + 0x8380) = *(s16 *)(d + 8 + k * 4);
    *(s32 *)(data_ov003_0213f0a0 + 0x8384) = *(s16 *)(d + 8 + k * 4 + 2);
}

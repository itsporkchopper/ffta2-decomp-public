#include "types.h"

extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020406a4(void *p, u32 a, u32 b);
extern void func_0204069c(void *p, u32 v);
extern void func_0204067c(void *p, u32 v);
extern void func_02040670(void *p, u32 a, u32 b);

void func_020406bc(u8 *p)
{
    func_02009594(p, 0, 0x54);
    *(s16 *)(p + 0x1a) = -1;
    *(s16 *)(p + 0x1c) = -1;
    *(s16 *)(p + 0x1e) = -1;
    func_020406a4(p, 0, 1);
    func_0204069c(p, 0x7fff);
    func_0204067c(p, 0x1f);
    func_02040670(p, 0x1000, 0x1000);
}

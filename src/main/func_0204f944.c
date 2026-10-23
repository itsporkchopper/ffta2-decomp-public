#include "types.h"
extern void func_0204e4ac(void *o, int n);
extern void func_0204ebe0(void *o, int n);
extern void func_0204f6c0(void *o, s32 a, s32 b);
extern void func_02099ec0(s32 a, s32 b, int c);
void func_0204f944(u8 *o)
{
    s32 x;
    u8 *q;
    q = o + 0x318;
    func_0204e4ac(o, 0x2bc);
    if (*(s32 *)(o + 0x288) == 7) func_0204ebe0(q, 0x1f4);
    if (*(s32 *)(o + 0x284) == 1 && *(s32 *)(o + 0x288) == 2 && q[0] == 0)
        func_0204f6c0(o, *(s32 *)(o + 0x360), *(s32 *)(o + 0x35c));
    if (*(s32 *)(o + 0x360) == 0) return;
    switch (*(s32 *)(o + 0x35c)) {
    case 0:
    case 2:
        x = *(s16 *)(o + 0x10);
        break;
    case 1:
    case 3:
        x = (s16)(*(s16 *)(o + 0x10) + *(u16 *)(o + 0x14));
        break;
    }
    func_02099ec0(x, (s16)(*(s16 *)(o + 0x12) + o[0x16] - 6), 0x258);
}

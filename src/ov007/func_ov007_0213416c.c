#include "types.h"

typedef struct Sx {
    u8 pad0[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
} Sx;

extern u32 func_0201ead8(void);
extern u32 func_0201eae8(void);
extern void func_020ac718(u32 a);

void func_ov007_0213416c(Sx *a)
{
    u32 t, r, v;
    if (a->b5 != 0) {
        return;
    }
    t = func_0201ead8();
    r = func_0201eae8();
    if (t & 0x200) {
        v = 1;
    } else if (t & 0x100) {
        v = 2;
    } else if (r & 0x200) {
        v = 3;
    } else if (r & 0x100) {
        v = 4;
    } else {
        return;
    }
    a->b3 = 0;
    func_020ac718(v);
}

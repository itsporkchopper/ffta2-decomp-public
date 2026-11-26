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

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern void func_020ac718(u32 a);

void ClanPub_HandleUnitScrollInput(Sx *a)
{
    u32 t, r, v;
    if (a->b5 != 0) {
        return;
    }
    t = Pad_GetPressed();
    r = Pad_GetRepeat();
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

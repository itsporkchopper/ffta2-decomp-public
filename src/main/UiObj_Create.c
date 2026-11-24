#include "types.h"

extern void *UiObj_ReservePoolSlot(void);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void UiObj_InitRecord(void *o, u32 size, u32 vt, void *src, u32 a, u32 b);

void *UiObj_Create(void *self, u32 size, u32 vt, void *src)
{
    void *p;
    s32 flag = 0;
    u32 isnew;

    if (self != 0) {
        p = self;
    } else {
        if (size <= 0xc0) {
            p = UiObj_ReservePoolSlot();
            if (p != 0) {
                flag = 1;
            }
        }
        if (flag == 0) {
            p = Mem_AllocFromHeap(3, (s32)size >= 0 ? (s32)size : -(s32)size, 2, 0);
        }
    }
    switch ((u32)self) {
    default:
        isnew = 0;
        break;
    case 0:
        isnew = 1;
    }
    UiObj_InitRecord(p, size, vt, src, isnew, flag);
    return p;
}

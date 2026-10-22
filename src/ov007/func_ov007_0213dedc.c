#include "types.h"
extern s32 func_ov007_0213de80(u8 *o);
extern void func_ov007_0213de9c(u8 *o);
extern void func_ov007_0213dda4(u8 *o);
void func_ov007_0213dedc(u8 *o)
{
    if (o == 0) return;
    if (func_ov007_0213de80(o) != 0) {
        func_ov007_0213de9c(o);
        return;
    }
    func_ov007_0213dda4(o);
    *(u32 *)(o + 0x80) |= 0x10;
}

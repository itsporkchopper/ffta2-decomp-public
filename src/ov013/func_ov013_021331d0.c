#include "types.h"

extern void func_ov013_02133088(void);
extern u8 data_ov013_0213820c[];
extern void func_0201de00(void *f, void *d, s32 sz, void *a, s32 b, s32 c, s32 d2);

void func_ov013_021331d0(void *a)
{
    func_0201de00(func_ov013_02133088, data_ov013_0213820c, 0x4000, a, 0, 0, 0);
}

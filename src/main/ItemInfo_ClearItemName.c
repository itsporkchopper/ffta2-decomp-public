#include "types.h"

extern u8 data_0211e88c[];
extern u8 data_0211e890[];
extern void Obj_DestroyById(void *p);
extern void func_0210de1c(s32 a, s32 b);

void ItemInfo_ClearItemName(void)
{
    Obj_DestroyById(data_0211e88c);
    Obj_DestroyById(data_0211e890);
    func_0210de1c(6, 1);
}

#include "types.h"

extern struct { u8 pad[0x94]; u16 h94; u16 h96; } gItemInfoState;
extern u8 gItemInfoFirstUnitLabelObjectId[];
extern u8 data_0211e884[];
extern void Obj_DestroyById(void *p);

void ItemInfo_ClearUnitLabels(void)
{
    Obj_DestroyById(gItemInfoFirstUnitLabelObjectId);
    Obj_DestroyById(data_0211e884);
    gItemInfoState.h94 = 0;
    gItemInfoState.h96 = 0;
}

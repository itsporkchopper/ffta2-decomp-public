#include "types.h"
typedef struct { u8 p0[0x6cc]; s32 f6cc; } G;
extern G data_02130510;
extern u8 data_02130bdc[];
extern void Obj_DestroyById(void *p);
extern void MenuGraphics_ResetStatusTextCache(u32 v);
void MenuGraphics_ClearUnitStripTextObjects(void)
{
    if (data_02130510.f6cc != -1) Obj_DestroyById(data_02130bdc);
    MenuGraphics_ResetStatusTextCache(0);
}

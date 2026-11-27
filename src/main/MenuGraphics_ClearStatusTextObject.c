#include "types.h"
typedef struct { u8 p0[0x6cc]; s32 f6cc; u8 p1[4]; u8 f6d4; } G;
extern G data_02130510;
extern u8 data_02130bdc[];
extern void Obj_DestroyById(void *p);
void MenuGraphics_ClearStatusTextObject(void)
{
    data_02130510.f6d4 = 0xff;
    if (data_02130510.f6cc != -1) Obj_DestroyById(data_02130bdc);
}

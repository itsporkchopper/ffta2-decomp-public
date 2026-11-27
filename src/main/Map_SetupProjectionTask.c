#include "types.h"
extern s32 func_0203c118(void);
extern void Map_ConfigureScaledOrthographicProjection(s32, void *);
void Map_SetupProjectionTask(void)
{
    u8 buf[0x30];
    Map_ConfigureScaledOrthographicProjection(func_0203c118(), buf);
}

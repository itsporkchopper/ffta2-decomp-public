#include "types.h"
extern s32 Graphics_GetProjectionMatrixStorage(void);
extern void Map_ConfigureScaledOrthographicProjection(s32, void *);
void Map_SetupProjectionTask(void)
{
    u8 buf[0x30];
    Map_ConfigureScaledOrthographicProjection(Graphics_GetProjectionMatrixStorage(), buf);
}

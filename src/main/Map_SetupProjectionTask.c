#include "types.h"
extern s32 func_0203c118(void);
extern void func_0208f56c(s32, void *);
void Map_SetupProjectionTask(void)
{
    u8 buf[0x30];
    func_0208f56c(func_0203c118(), buf);
}

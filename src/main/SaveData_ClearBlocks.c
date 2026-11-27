#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
extern void DC_FlushAll(void);
extern void DC_WaitWriteBufferEmpty(void);
extern u8 gMainSaveBlock[];
extern u8 gSecondarySaveBlock[];
void SaveData_ClearBlocks(void)
{
    MI_CpuFill8(gMainSaveBlock, 0, 0x3400);
    MI_CpuFill8(gSecondarySaveBlock, 0, 0x1600);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}

#include "types.h"

extern u8 gMainSaveBlock[];
u8 *SaveData_GetMainBlock(void)
{
    return gMainSaveBlock;
}

extern u8 gSecondarySaveBlock[];
u8 *SaveData_GetSecondaryBlock(void)
{
    return gSecondarySaveBlock;
}

u8 *SaveData_GetMetadata(void)
{
    return gMainSaveBlock;
}

extern void MI_CpuFill8(void *, u32, u32);
extern void DC_FlushAll(void);
extern void DC_WaitWriteBufferEmpty(void);
void SaveData_ClearBlocks(void)
{
    MI_CpuFill8(gMainSaveBlock, 0, 0x3400);
    MI_CpuFill8(gSecondarySaveBlock, 0, 0x1600);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}

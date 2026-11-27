#include "types.h"
extern u8 *data_02131b7c;
extern const u8 data_0211e49c[];
extern s32 ResourceLoad_GetFilePayloadByKey(u32, const u8 *);
s32 MenuWidget_GetTimedEntryFlowLayoutResource(void)
{
    if (data_02131b7c == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(*(u32 *)(data_02131b7c + 0xe0), data_0211e49c);
}

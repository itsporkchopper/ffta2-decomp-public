#include "types.h"
extern u8 *gMenuWidgetTimedEntryFlowState;
extern const u8 gMenuWidgetTimedEntryFlowLayoutKeyStorage[];
extern s32 ResourceLoad_GetFilePayloadByKey(u32, const u8 *);
s32 MenuWidget_GetTimedEntryFlowLayoutResource(void)
{
    if (gMenuWidgetTimedEntryFlowState == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(*(u32 *)(gMenuWidgetTimedEntryFlowState + 0xe0), gMenuWidgetTimedEntryFlowLayoutKeyStorage);
}

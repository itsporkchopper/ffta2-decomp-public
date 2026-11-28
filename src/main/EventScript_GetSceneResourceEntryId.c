#include "types.h"
typedef struct { s32 f[8]; u16 sceneResourceEntryId; } EventResourceSelectionPrefixView;
extern EventResourceSelectionPrefixView gEventResources;
u32 EventScript_GetSceneResourceEntryId(void)
{
    u32 sceneResourceEntryId = gEventResources.sceneResourceEntryId;
    if (sceneResourceEntryId == 0 || sceneResourceEntryId == 0xffff) sceneResourceEntryId = 0;
    return sceneResourceEntryId;
}

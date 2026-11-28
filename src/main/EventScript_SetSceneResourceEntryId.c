#include "types.h"
typedef struct { s32 f[8]; u16 sceneResourceEntryId; } EventResourceSelectionPrefixView;
extern EventResourceSelectionPrefixView gEventResources;
void EventScript_SetSceneResourceEntryId(u16 sceneResourceEntryId)
{
    gEventResources.sceneResourceEntryId = sceneResourceEntryId;
}

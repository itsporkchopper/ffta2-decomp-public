#include "types.h"
typedef struct { u8 pad[0x47c]; u16 originSceneId; } EventScriptOriginSceneManagerPrefixView;
extern EventScriptOriginSceneManagerPrefixView *gEventScriptManagerControl;
void EventScript_SetOriginSceneId(u16 sceneId)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->originSceneId = sceneId;
}

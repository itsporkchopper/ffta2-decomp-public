#include "types.h"
typedef struct { u8 pad[0x47c]; u16 originSceneId; } EventScriptOriginSceneManagerPrefixView;
extern EventScriptOriginSceneManagerPrefixView *gEventScriptManagerControl;
u32 EventScript_GetOriginSceneId(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->originSceneId;
    return 0;
}

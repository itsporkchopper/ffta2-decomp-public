#include "types.h"
typedef struct { u8 pad[0x478]; u32 effectSignaledUnit; u8 pad2[0x1d]; u8 f499; } EventScriptEffectSignalManagerPrefixView;
extern EventScriptEffectSignalManagerPrefixView *gEventScriptManagerControl;
void EventScript_SetEffectSignaledUnit(u32 signaledUnit)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->effectSignaledUnit = signaledUnit;
}

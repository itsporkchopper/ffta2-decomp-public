#include "event_script_context.h"
extern void MenuGraphics_StartSubTilemapLoadTask(void);
extern s32 MenuGraphics_IsSubTilemapLoadComplete(void);
s32 EventScript_OpLoadSubTilemaps(EventScriptContext *opcodeContext, u8 *command) {
    MenuGraphics_StartSubTilemapLoadTask();
    opcodeContext->waitPredicate = MenuGraphics_IsSubTilemapLoadComplete;
    return 0x15;
}

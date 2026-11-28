#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void MenuGraphics_StartSubTilemapLoadTask(void);
extern void MenuGraphics_IsSubTilemapLoadComplete(void);
s32 EventScript_OpLoadSubTilemaps(EventScriptContext *opcodeContext, u8 *command) {
    S *s = (S *)opcodeContext;
    MenuGraphics_StartSubTilemapLoadTask();
    s->f1c = MenuGraphics_IsSubTilemapLoadComplete;
    return 0x15;
}

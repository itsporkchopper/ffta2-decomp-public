#include "event_script_opcode.h"
typedef struct { u8 pad[0xc]; u8 b0c; } O;
extern s32 EventScript_IsThreadRunning(u32);
static inline s32 f2(O *o, u32 v) { if (EventScript_IsThreadRunning(v) != 0) return 0x11; o->b0c = 0; return 0x10; }
s32 EventScript_OpWaitThread(EventScriptContext *opcodeContext, u8 *p)
{
    O *o = (O *)opcodeContext;
  if (EventScript_IsThreadRunning(o->b0c = p[2]) == 0) { o->b0c = 0; return 0x10; } return 0x11;
}

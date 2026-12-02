#include "event_script_context.h"
extern s32 EventScript_IsThreadRunning(u32);
static inline s32 f2(EventScriptContext *scriptView, u32 threadId) { if (EventScript_IsThreadRunning(threadId) != 0) return 0x11; scriptView->waitByte = 0; return 0x10; }
s32 EventScript_OpWaitThread(EventScriptContext *opcodeContext, u8 *command)
{
  if (EventScript_IsThreadRunning(opcodeContext->waitByte = command[2]) == 0) { opcodeContext->waitByte = 0; return 0x10; } return 0x11;
}

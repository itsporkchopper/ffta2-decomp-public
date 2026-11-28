#include "event_script_opcode.h"
extern void EfxPool_AppendAttachmentTile(u32, u32, u32);
s32 EventScript_OpAppendEffectAttachmentTile(EventScriptContext *scriptContext, u8 *command)
{
    EfxPool_AppendAttachmentTile(command[2], command[3] & 0xf, (command[3] >> 4) & 0xf);
    return 0x10;
}

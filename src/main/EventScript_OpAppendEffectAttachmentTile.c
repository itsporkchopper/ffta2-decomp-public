#include "event_script_opcode.h"
extern void EfxPool_AppendAttachmentTile(u32, u32, u32);
s32 EventScript_OpAppendEffectAttachmentTile(EventScriptContext *o, u8 *p)
{
    EfxPool_AppendAttachmentTile(p[2], p[3] & 0xf, (p[3] >> 4) & 0xf);
    return 0x10;
}

#include "event_script_opcode.h"
s32 EventScript_MeasureCommandBlock(u8 *p, u32 k)
{
    u8 *q = p;
    u32 id;
    do {
        id = (u16)(q[0] | (q[1] << 8));
        q += gEventScriptOpcodeTable[id].byteLength;
    } while (k != (u32)gEventScriptOpcodeHandlers[id].handler);
    return q - p;
}

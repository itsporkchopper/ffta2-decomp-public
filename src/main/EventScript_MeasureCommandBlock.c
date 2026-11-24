#include "types.h"
extern const u32 gEventScriptOpcodeHandlers[][2];
extern const u32 gEventScriptOpcodeTable[][2];
s32 EventScript_MeasureCommandBlock(u8 *p, u32 k)
{
    u8 *q = p;
    u32 id;
    do {
        id = (u16)(q[0] | (q[1] << 8));
        q += gEventScriptOpcodeTable[id][0];
    } while (k != gEventScriptOpcodeHandlers[id][0]);
    return q - p;
}

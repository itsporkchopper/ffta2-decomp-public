#include "types.h"

#pragma opt_strength_reduction off

extern s32 *Battle_GetUnitTable(void);
extern s32 Array_HasS32Value(s32 a, s32 b, s32 c);
extern s32 Battle_IsUnitOrderCandidate(s32 a);
extern void Battle_InitializeUnitOrderRecord(void *o, s32 id);

s32 Battle_BuildUnitOrderRecords(u8 *out, s32 unused, s32 b, s32 c)
{
    s32 i, n;
    i = n = 0;
    goto cond;
body:
    if (Battle_GetUnitTable()[i] == 0) goto next;
    if (Array_HasS32Value(Battle_GetUnitTable()[i], b, c) != 0) goto next;
    if (Battle_IsUnitOrderCandidate(Battle_GetUnitTable()[i]) == 0) goto next;
    Battle_InitializeUnitOrderRecord(out + n * 12, Battle_GetUnitTable()[i]);
    n++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return n;
}

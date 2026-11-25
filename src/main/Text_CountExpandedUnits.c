#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
extern BOOL Text_ControlCodeEquals(u32 v, s32 w);
extern u32 Text_GetControlArgument(u8 *p);
extern u8 *Text_ResolveSubstitution(u32 a, u32 *b);
s32 Text_CountExpandedUnits(u8 *text)
{
    s32 i = 0;
    s32 unitCount = 0;
    u32 encodedByte = text[0];
    u32 x;
    goto cond;
body:
    if (Text_IsControlCode(encodedByte) == 0) {
        unitCount++;
    } else if (Text_ControlCodeEquals(encodedByte, 10)) {
        unitCount += Text_CountExpandedUnits(Text_ResolveSubstitution(Text_GetControlArgument(text + i), &x));
    } else if (Text_ControlCodeEquals(encodedByte, 11)) {
        unitCount++;
    }
    if (Text_IsControlCode(encodedByte)) i++;
    i++;
    encodedByte = text[i];
cond:
    if (encodedByte != 0 && !Text_ControlCodeEquals(encodedByte, 0) && !Text_ControlCodeEquals(encodedByte, 1)) goto body;
    return unitCount;
}

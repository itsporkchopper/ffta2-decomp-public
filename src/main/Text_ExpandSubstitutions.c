#include "types.h"

extern s32 Text_IsControlCode(u32 c);
extern s32 Text_ControlCodeEquals(u32 c, s32 m);
extern u32 Text_GetControlArgument(u8 *p);
extern u32 Text_ResolveSubstitution(u32 a, s32 b);
extern s32 Text_CopyEncodedWithoutTerminator(u8 *dst, u32 v);

s32 Text_ExpandSubstitutions(u8 *dst, u8 *src)
{
    s32 i = 0;
    s32 outputOffset = 0;
    goto cond;
body:
    if (Text_ControlCodeEquals(src[i], 10) == 0) {
        if (Text_IsControlCode(src[i]) != 0) {
            dst[outputOffset++] = src[i++];
        }
        dst[outputOffset++] = src[i];
    } else {
        outputOffset += Text_CopyEncodedWithoutTerminator(dst + outputOffset, Text_ResolveSubstitution(Text_GetControlArgument(src + i), 0));
        i++;
    }
    i++;
cond:
    if (src[i] != 0 && Text_ControlCodeEquals(src[i], 1) == 0) goto body;
    dst[outputOffset] = 0;
    return outputOffset + 1;
}

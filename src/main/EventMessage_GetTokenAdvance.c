#include "types.h"

typedef struct { u8 pad0[4]; u8 *f4; u8 pad[0x14]; u8 *f1c; } G;
extern G gTextFontPaletteBlockCount;

extern s32 Text_IsControlCode(s32);
extern s32 Text_GetControlArgument(u8 *);
extern s32 Text_GetControlCode(s32);
extern s32 Text_ResolveSubstitution(s32, s32);
extern s32 Text_GetLineWidth(s32, s32);
extern s32 Text_GetInlineGraphicWidth(s32);
extern void MI_CpuCopy8(u8 *, void *, u32);

s32 EventMessage_GetTokenAdvance(u8 *p)
{
    s32 r4;
    u32 v;
    r4 = *p;
    if (p == 0) {
        return 0;
    }
    if (Text_IsControlCode(r4) != 0) {
        r4 = Text_GetControlArgument(p);
        switch (Text_GetControlCode(*p) - 10) {
        case 0:
            return Text_GetLineWidth(Text_ResolveSubstitution(r4, 0), 0);
        case 2:
            return -r4;
        case 3:
            return r4;
        case 1:
            return Text_GetInlineGraphicWidth(r4);
        case 5:
            if (r4 == 0) {
                return 6;
            }
            return 0;
        default:
            return 0;
        }
    }
    MI_CpuCopy8(gTextFontPaletteBlockCount.f1c + ((u8)(r4 - 1) * 4 + 2), &v, 4);
    return gTextFontPaletteBlockCount.f4[*(u16 *)(gTextFontPaletteBlockCount.f1c + v + 2) + 2];
}

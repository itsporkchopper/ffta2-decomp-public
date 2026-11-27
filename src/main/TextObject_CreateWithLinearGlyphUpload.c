#include "types.h"

typedef struct O {
    u8 pad0[8]; s16 id; u8 pad1[0xa]; u32 f14; u32 f18;
    u8 pad2[0x100]; u32 f11c; u8 pad3[0x28]; u32 f148;
} O;
extern O *TextObject_CreateFromParameters(void);
extern u32 Text_AllocAndBuildGlyphUploadFromLinearBuffer(u32 a, u32 *b, u32 c);

s32 TextObject_CreateWithLinearGlyphUpload(O *a)
{
    O *o = TextObject_CreateFromParameters();
    o->f18 = Text_AllocAndBuildGlyphUploadFromLinearBuffer(o->f11c, &o->f14, a->f148);
    o->f148 |= 0x80;
    return o->id;
}

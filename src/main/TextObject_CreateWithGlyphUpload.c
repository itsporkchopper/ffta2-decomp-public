#include "types.h"

typedef struct O {
    u8 pad0[8]; s16 id; u8 pad1[0xa]; u32 f14; u32 f18;
    u8 pad2[0x100]; u32 f11c; u8 pad3[0x28]; u32 f148;
} O;
typedef struct F { u32 pad : 6; u32 b6 : 1; } F;
extern O *TextObject_CreateFromParameters(void);
extern u32 Text_AllocAndBuildGlyphUpload(u32 a, u32 *b, u32 c, u32 d);

s32 TextObject_CreateWithGlyphUpload(O *a)
{
    O *o = TextObject_CreateFromParameters();
    u32 r;
    if (((F *)&o->f148)->b6 == 0) {
        r = Text_AllocAndBuildGlyphUpload(o->f11c, &o->f14, a->f148, 1);
    } else {
        r = Text_AllocAndBuildGlyphUpload(o->f11c, &o->f14, a->f148, 8);
    }
    o->f18 = r;
    return o->id;
}

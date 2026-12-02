#include "types.h"

typedef struct O {
    u8 pad0[8]; s16 id; u8 pad1[0xa]; u32 f14; u32 f18;
    u8 pad2[0x100]; u32 encodedText; u8 pad3[0x28]; u32 f148;
} O;
extern O *TextObject_CreateFromParameters(O *parameters);
extern u32 Text_AllocAndBuildGlyphUploadFromLinearBuffer(u32 encodedText, u32 *out, u32 glyphBuildArgument);

s32 TextObject_CreateWithLinearGlyphUpload(O *textParameters)
{
    O *textObject = TextObject_CreateFromParameters(textParameters);
    textObject->f18 = Text_AllocAndBuildGlyphUploadFromLinearBuffer(textObject->encodedText, &textObject->f14, textParameters->f148);
    textObject->f148 |= 0x80;
    return textObject->id;
}

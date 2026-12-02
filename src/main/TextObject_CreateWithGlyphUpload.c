#include "types.h"

typedef struct TextObject {
    u8 pad0[8]; s16 id; u8 pad1[0xa]; u32 allocationAddress; u32 f18;
    u8 pad2[0x100]; u32 encodedText; u8 pad3[0x28]; u32 f148;
} TextObject;
typedef struct F { u32 pad : 6; u32 b6 : 1; } F;
extern TextObject *TextObject_CreateFromParameters(TextObject *parameters);
extern u32 Text_AllocAndBuildGlyphUpload(u32 encodedText, u32 *out, u32 glyphBuildArgument, u32 heapIndex);

s32 TextObject_CreateWithGlyphUpload(TextObject *textParameters)
{
    TextObject *textObject = TextObject_CreateFromParameters(textParameters);
    u32 r;
    if (((F *)&textObject->f148)->b6 == 0) {
        r = Text_AllocAndBuildGlyphUpload(textObject->encodedText, &textObject->allocationAddress, textParameters->f148, 1);
    } else {
        r = Text_AllocAndBuildGlyphUpload(textObject->encodedText, &textObject->allocationAddress, textParameters->f148, 8);
    }
    textObject->f18 = r;
    return textObject->id;
}

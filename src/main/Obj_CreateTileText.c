#pragma opt_lifetimes off
#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p0[8]; u32 nextObjectId; } TileTextObjectListPrefixView;
typedef struct { u32 f0; TileTextObjectListPrefixView *objectList; } TileTextObjectManagerPrefixView;
typedef struct {
    u16 positionX, positionY, c, d;
    u8 *encodedText;
    u8 glyphAdvanceReduction, w1;
    u8 p0e[2];
    u32 fontPaletteEntryIndex, f14, bgIndex;
    u16 messageId;
    u8 p1e[2];
    u32 suppliedTileGraphics;
    u32 centerHorizontally : 1;
} TileTextCreationParameters;
extern TileTextObjectManagerPrefixView gObjManager;
extern u8 gObjTileTextEncodedLineStorage[];
extern u8 *ResourceHeap_Alloc(s32 heapId, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void Obj_InitBaseState(u8 *object);
extern s32 Text_GetLineWidth(u8 *encodedText, s32 v);
extern s32 Text_IsControlCode(u32 encodedByte);
extern s32 Text_ControlCodeEquals(u32 encodedByte, s32 controlCode);
extern u32 Text_GetControlCode(u32 encodedByte);
extern u32 Text_GetControlArgument(u8 *controlToken);
extern s32 Text_GetLineLength(u8 *encodedText);
extern u8 *Text_ResolveSubstitution(u32 substitutionId, s32 b);
extern u32 FX_ModS32(u32 dividend, u32 divisor);
extern void Obj_InitializeTileTextTransferLayout(u8 *tileTextObject, s32 glyphAdvanceReduction, s32 b, u8 *encodedLine);
extern void Obj_BuildAndUploadTileTextGraphics(u8 *tileTextObject, s32 glyphAdvanceReduction, s32 b, u8 *encodedLine, u32 suppliedTileGraphics);
extern void DList_Append(u8 *object, TileTextObjectListPrefixView *objectList);
u32 Obj_CreateTileText(TileTextCreationParameters *parameters)
{
    u32 *paletteGroupWords;
    u8 *encodedLineBuffer;
    u32 r4;
    u8 *tileTextObject;
    u8 *encodedTextCursor;
    u32 paletteGroupBits;
    u32 encodedByteCount;
    u8 *substitutionText;
    struct { volatile s32 parsedLineCount; u32 encodedBytePaletteGroups[62]; } encodedLineWorkspace;
    tileTextObject = ResourceHeap_Alloc(4, 0x3a0);
    MI_CpuFill8(tileTextObject, 0, 0x3a0);
    Obj_InitBaseState(tileTextObject);
    *(u32 *)(tileTextObject + 8) = gObjManager.objectList->nextObjectId;
    *(u32 *)(tileTextObject + 0xc) = 3;
    *(Pt *)(tileTextObject + 0x10) = *(Pt *)&parameters->positionX;
    *(Pt *)(tileTextObject + 0x14) = *(Pt *)&parameters->c;
    *(u32 *)(tileTextObject + 0x198) = parameters->f14;
    MI_CpuFill8(tileTextObject + 0x274, 0, 0xfc);
    *(u32 *)(tileTextObject + 0x384) = parameters->fontPaletteEntryIndex;
    *(u32 *)(tileTextObject + 0x388) = parameters->bgIndex;
    *(u16 *)(tileTextObject + 0x372) = parameters->messageId;
    if (parameters->centerHorizontally == 1) {
        *(u16 *)(tileTextObject + 0x10) = (256 - Text_GetLineWidth(parameters->encodedText, 0)) / 2;
    }
    paletteGroupBits = 0;
    encodedLineWorkspace.parsedLineCount = 0;
    encodedTextCursor = parameters->encodedText;
    goto cond;
body:
    encodedByteCount = 0;
    MI_CpuFill8(encodedLineWorkspace.encodedBytePaletteGroups, 0, 0xf8);
    MI_CpuFill8(gObjTileTextEncodedLineStorage, 0, 0x3e);
    encodedLineBuffer = gObjTileTextEncodedLineStorage;
    paletteGroupWords = encodedLineWorkspace.encodedBytePaletteGroups;
    goto icond;
ibody:
    if (Text_IsControlCode(*encodedTextCursor) == 0) goto plain;
    r4 = Text_GetControlArgument(encodedTextCursor);
    switch (Text_GetControlCode(*encodedTextCursor)) {
    default:
        encodedTextCursor += 2;
        break;
    case 5:
        paletteGroupBits = r4;
        encodedTextCursor += 2;
        break;
    case 10:
        substitutionText = Text_ResolveSubstitution(r4, 0);
        if (substitutionText == 0) {
            encodedTextCursor += 2;
            break;
        }
        r4 = 0;
        goto fcond;
    fbody:
        encodedLineBuffer[encodedByteCount] = substitutionText[r4];
        paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(*(u32 *)(tileTextObject + 0x384), 4);
        encodedTextCursor += 2;
        encodedByteCount = (u8)(encodedByteCount + 1);
        r4++;
    fcond:
        if (r4 < Text_GetLineLength(substitutionText)) goto fbody;
        break;
    case 12:
    case 13:
    case 15:
        encodedLineBuffer[encodedByteCount] = *encodedTextCursor; encodedTextCursor++;
        paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(*(u32 *)(tileTextObject + 0x384), 4);
        encodedByteCount = (u8)(encodedByteCount + 1);
        goto plain;
    }
    goto icond;
plain:
    encodedLineBuffer[encodedByteCount] = *encodedTextCursor; encodedTextCursor++;
    paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(*(u32 *)(tileTextObject + 0x384), 4);
    encodedByteCount = (u8)(encodedByteCount + 1);
icond:
    if (Text_ControlCodeEquals(*encodedTextCursor, 0) != 0) goto idone;
    if (Text_ControlCodeEquals(*encodedTextCursor, 1) != 0) goto idone;
    if (*encodedTextCursor != 0) goto ibody;
idone:
    tileTextObject[0x274] = encodedByteCount;
    MI_CpuCopy8(encodedLineWorkspace.encodedBytePaletteGroups, tileTextObject + 0x278, 0xf8);
    if (Text_ControlCodeEquals(*encodedTextCursor, 1) != 0 && *encodedTextCursor == 0) goto end;
    if (Text_IsControlCode(*encodedTextCursor) != 0) encodedTextCursor++;
    encodedLineWorkspace.parsedLineCount = (u8)(encodedLineWorkspace.parsedLineCount + 1);
    encodedTextCursor++;
cond:
    if ((u32)(encodedTextCursor - parameters->encodedText) < Text_GetLineLength(parameters->encodedText) + 1) goto body;
end:
    Obj_InitializeTileTextTransferLayout(tileTextObject, parameters->glyphAdvanceReduction, parameters->w1, gObjTileTextEncodedLineStorage);
    Obj_BuildAndUploadTileTextGraphics(tileTextObject, parameters->glyphAdvanceReduction, parameters->w1, gObjTileTextEncodedLineStorage, parameters->suppliedTileGraphics);
    DList_Append(tileTextObject, gObjManager.objectList);
    gObjManager.objectList->nextObjectId++;
    return *(u32 *)(tileTextObject + 8);
}

#include "obj_tile_text.h"
#include "obj_window.h"
#include "obj_bounds_storage.h"

typedef struct { u16 a, b; } Pt;

u8 gObjTileTextEncodedLineStorage[0x3e];

extern ObjWindowManager gObjManager;
extern u8 *ResourceHeap_Alloc(s32 heapId, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void Obj_InitBaseState(ObjWindow *object);
extern s32 Text_GetLineWidth(u8 *encodedText, s32 unused);
extern s32 Text_IsControlCode(u32 encodedByte);
extern s32 Text_ControlCodeEquals(u32 encodedByte, s32 controlCode);
extern u32 Text_GetControlCode(u32 encodedByte);
extern u32 Text_GetControlArgument(u8 *controlToken);
extern s32 Text_GetLineLength(u8 *encodedText);
extern u8 *Text_ResolveSubstitution(u32 substitutionId, s32 arg);
extern u32 FX_ModS32(u32 dividend, u32 divisor);
extern void Obj_InitializeTileTextTransferLayout(ObjTileText *tileTextObject, s32 glyphAdvanceReduction, s32 unused, u8 *encodedLine);
extern void Obj_BuildAndUploadTileTextGraphics(ObjTileText *tileTextObject, s32 glyphAdvanceReduction, s32 b, u8 *encodedLine, u8 *suppliedTileGraphics);
extern void DList_Append(void *object, ObjWindowList *objectList);
extern ObjWindow *Obj_FindById(s32 objectId);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u32 destination);

#pragma opt_lifetimes off
u32 Obj_CreateTileText(ObjTileTextCreateInfo *parameters)
{
    u32 *paletteGroupWords;
    u8 *encodedLineBuffer;
    u32 r4;
    ObjTileText *tileTextObject;
    u8 *encodedTextCursor;
    u32 paletteGroupBits;
    u32 encodedByteCount;
    u8 *substitutionText;
    struct { volatile s32 parsedLineCount; u32 encodedBytePaletteGroups[62]; } encodedLineWorkspace;
    tileTextObject = (ObjTileText *)ResourceHeap_Alloc(4, 0x3a0);
    MI_CpuFill8(tileTextObject, 0, 0x3a0);
    Obj_InitBaseState(&tileTextObject->base);
    tileTextObject->base.id = gObjManager.objectList->nextObjectId;
    tileTextObject->base.kind = 3;
    *(Pt *)&tileTextObject->base.x = *(Pt *)&parameters->positionX;
    *(Pt *)&tileTextObject->base.width = *(Pt *)&parameters->width;
    tileTextObject->base.unk_198 = parameters->textMetadata;
    MI_CpuFill8(&tileTextObject->encodedByteCount, 0, 0xfc);
    tileTextObject->fontPaletteEntryIndex = parameters->fontPaletteEntryIndex;
    tileTextObject->subBgLayer = parameters->bgIndex;
    tileTextObject->messageId = parameters->messageId;
    if (parameters->centerHorizontally == 1) {
        tileTextObject->base.x = (256 - Text_GetLineWidth(parameters->encodedText, 0)) / 2;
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
        paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(tileTextObject->fontPaletteEntryIndex, 4);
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
        paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(tileTextObject->fontPaletteEntryIndex, 4);
        encodedByteCount = (u8)(encodedByteCount + 1);
        goto plain;
    }
    goto icond;
plain:
    encodedLineBuffer[encodedByteCount] = *encodedTextCursor; encodedTextCursor++;
    paletteGroupWords[encodedByteCount] = paletteGroupBits | FX_ModS32(tileTextObject->fontPaletteEntryIndex, 4);
    encodedByteCount = (u8)(encodedByteCount + 1);
icond:
    if (Text_ControlCodeEquals(*encodedTextCursor, 0) != 0) goto idone;
    if (Text_ControlCodeEquals(*encodedTextCursor, 1) != 0) goto idone;
    if (*encodedTextCursor != 0) goto ibody;
idone:
    tileTextObject->encodedByteCount = encodedByteCount;
    MI_CpuCopy8(encodedLineWorkspace.encodedBytePaletteGroups, tileTextObject->glyphPaletteGroups, 0xf8);
    if (Text_ControlCodeEquals(*encodedTextCursor, 1) != 0 && *encodedTextCursor == 0) goto end;
    if (Text_IsControlCode(*encodedTextCursor) != 0) encodedTextCursor++;
    encodedLineWorkspace.parsedLineCount = (u8)(encodedLineWorkspace.parsedLineCount + 1);
    encodedTextCursor++;
cond:
    if ((u32)(encodedTextCursor - parameters->encodedText) < Text_GetLineLength(parameters->encodedText) + 1) goto body;
end:
    Obj_InitializeTileTextTransferLayout(tileTextObject, parameters->glyphAdvanceReduction, parameters->unused_0d, gObjTileTextEncodedLineStorage);
    Obj_BuildAndUploadTileTextGraphics(tileTextObject, parameters->glyphAdvanceReduction, parameters->unused_0d, gObjTileTextEncodedLineStorage, parameters->suppliedTileGraphics);
    DList_Append(tileTextObject, gObjManager.objectList);
    gObjManager.objectList->nextObjectId++;
    return tileTextObject->base.id;
}
#pragma opt_lifetimes reset

u16 Obj_GetTileTextMessageId(s32 objectId)
{
    ObjTileText *tileTextObject = (ObjTileText *)Obj_FindById(objectId);
    return tileTextObject->messageId;
}

u32 Obj_GetTileTextSubBgLayer(s32 objectId)
{
    ObjTileText *tileTextObject = (ObjTileText *)Obj_FindById(objectId);
    return tileTextObject->subBgLayer;
}

u32 Obj_PollGraphicsTransfer(s32 objectId)
{
    ObjTileText *tileTextObject = (ObjTileText *)Obj_FindById(objectId);
    if (tileTextObject != 0) {
        if (tileTextObject->lastLineTileGraphics != 0) {
            if (GraphicsTransferQueue_ContainsTransfer((u32)tileTextObject->lastLineTileGraphics, tileTextObject->characterTileIndices[tileTextObject->lineCount - 1] << 5) != 0) return 0;
        }
        tileTextObject->lastLineTileGraphics = 0;
        return 1;
    }
    return 1;
}

u8 *ObjBounds_GetRectangles(u8 *boundsCountOut)
{
    if (boundsCountOut != 0) *boundsCountOut = gObjManager.boundsCount;
    return (u8 *)gObjBoundsRectangles;
}

u8 *ObjBounds_GetCenteredRectangleBuffer(void)
{
    return (u8 *)gObjBoundsCenteredRectangles;
}

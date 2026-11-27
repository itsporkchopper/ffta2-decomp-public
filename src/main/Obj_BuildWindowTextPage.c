#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct WindowTextControlEntry { s32 kind; s16 argument; u8 rowIndex; u8 rowByteIndex; } WindowTextControlEntry;
typedef struct Y {
    u8 *window; s16 remainingBufferByteCount; u8 pad6[2]; void *remainingTextBuffer; void *nextPageCursor; s32 pageAdvanceMode; u8 pad14[8]; s32 revealDelayMode; u8 controlEntryCount;
    u8 pad21[3]; WindowTextControlEntry controlEntries[16];
    u8 pada4[8]; s16 ac[24];
    u32 ownsRemainingTextBuffer : 1;
} Y;

extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern s32 Text_GetControlCode(s32 c);
extern u8 Text_GetControlArgument(u8 *p);
extern u8 *Text_ResolveSubstitution(u32 v, s32 *out);
extern u32 Text_GetLineLength(u8 *s);
extern s32 HitRects_InitIndexedStorage(s32 v);
extern s32 FX_ModS32(s32 a, s32 b);
extern u32 *SaveData_GetMenuOptionFlags(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void *Mem_AllocSigned(s32 heap, s32 size);
extern void Mem_FreeThunk(void *p);
extern s32 Text_GetLineWidth(void *p, s32 v);
extern void Text_Copy(void *a, void *b);
extern s32 TextObject_CreateWithGlyphUpload(void *p);
extern s32 TextObject_CreateWithLinearGlyphUpload(void *p);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 id, s32 v);
extern void TextObject_OffsetGlyphXPositionsById(s32 id, s32 i, s32 d);
extern void TextObject_SetIdArrayPosition(void *ids, s32 n, s32 x, s32 y);
extern void TextObject_TranslateIdArray(void *ids, s32 n, s32 x, s32 y);
extern void HitRects_Add(void *handle, void *rect, u32 flag);
extern void TextObject_SetRevealSoundEnabled(s32 id, s32 v);

typedef struct WindowTextRowParameters {
    s16 x, y;
    s32 z;
    u32 initialRevealDelay;
    u8 *text;
    s32 glyphPaletteOffsets[62];
    u8 revealDelayBytes[64];
    u32 extra;
    void *owner;
    u8 dflt;
    u8 pad151;
    u16 vertexColor;
    u32 horizontalAlignment;
    u32 allocationHeap;
    u8 b0 : 1;
    u8 ownsTextBuffer : 1;
    u8 formatTextAsEncodedValue : 1;
    u8 useAllocationHeapOverride : 1;
    u8 b4 : 1;
    u8 pad15c : 3;
    u8 pad15d[3];
} WindowTextRowParameters;
typedef struct WindowTextObjectIdView { u8 pad[0x354]; s16 id; } WindowTextObjectIdView;
typedef struct Q { s32 x0, y0, x1, y1; } Q;

void Obj_BuildWindowTextPage(void *window, Y *pageState, u8 *sourceText, u32 sourceByteCount, s32 initializeRemainingBuffer, s32 flag)
{
    u8 rowTextBuffer[0x3e];
    u8 rowRevealDelays[0x3e];
    WindowTextRowParameters rowParameters;
    Q choiceHitRect;
    s32 rowIndex;
    u16 cumulativeRevealDelay;
    u8 previousRowByteCount;
    u8 choiceBlockActive;
    s8 remainingChoiceRows;
    u8 suppressRevealSound;
    s16 choiceAlignedX;
    u8 hitRectWidthReduction;
    u8 c0;
    s16 textObjectId;
    s32 out40;
    u8 rowByteCount;
    u8 *textCursor;
    s32 rowPaletteOffsets[62];
    s32 currentPaletteOffset;
    s32 controlArgument;
    s32 i;
    rowIndex = 0;
    cumulativeRevealDelay = 0;
    previousRowByteCount = 0;
    choiceBlockActive = 0;
    remainingChoiceRows = 0;
    suppressRevealSound = 0;
    choiceAlignedX = 0;
    hitRectWidthReduction = 0;
    textCursor = sourceText;
    currentPaletteOffset = 0;
    c0 = 0;
    goto outer_cond;
outer_body:
    rowByteCount = 0;
    goto inner_cond;
inner_body:
    if (Text_IsControlCode(*textCursor) == 0) goto plain;
    controlArgument = Text_GetControlArgument(textCursor);
    switch (Text_GetControlCode(*textCursor)) {
    case 2: pageState->pageAdvanceMode = 2; break;
    case 3: pageState->pageAdvanceMode = 1; break;
    case 4:
        if (controlArgument == 0) pageState->revealDelayMode = 0;
        else if (controlArgument == 1) pageState->revealDelayMode = 1;
        break;
    case 5: currentPaletteOffset = controlArgument; break;
    case 7:
        U32(window, 0x19c) = HitRects_InitIndexedStorage(1);
        U8(pageState, 0xa4) = (controlArgument >> 4) + 2;
        U8(pageState, 0xa5) = FX_ModS32(controlArgument, 0x10);
        choiceBlockActive = 1;
        remainingChoiceRows = S8(pageState, 0xa4);
        c0 = (u8)(c0 + 1);
        break;
    case 8:
        if (controlArgument == 1) U8(pageState, 0xa7) = U8(pageState, 0xa4) - remainingChoiceRows;
        remainingChoiceRows = (s8)(remainingChoiceRows - 1);
        c0 = (u8)(c0 + 1);
        goto inner_exit;
    case 10: {
        u8 *substitutionText;
        u32 substitutionByteCount;
        out40 = 0;
        substitutionText = Text_ResolveSubstitution(controlArgument, &out40);
        if (substitutionText == 0) break;
        if (U32(window, 0x198) == 0) U32(window, 0x198) = out40;
        substitutionByteCount = Text_GetLineLength(substitutionText);
        i = 0;
        goto c10_cond;
    c10_body: {
            rowTextBuffer[rowByteCount] = substitutionText[i];
            rowPaletteOffsets[rowByteCount] = currentPaletteOffset;
            switch (pageState->revealDelayMode) {
            case 0:
                if ((((*SaveData_GetMenuOptionFlags()) << 30) >> 31) == 1) rowRevealDelays[rowByteCount] = 2;
                else rowRevealDelays[rowByteCount] = 0;
                break;
            case 1:
                rowRevealDelays[rowByteCount] = 0;
                break;
            }
            rowByteCount = rowByteCount + 1;
        }
        i++;
    c10_cond:
        if (i < substitutionByteCount) goto c10_body;
        break;
    }
    case 11: goto plain;
    case 12:
        pageState->controlEntries[pageState->controlEntryCount].kind = 12;
        pageState->controlEntries[pageState->controlEntryCount].argument = -controlArgument;
        pageState->controlEntries[pageState->controlEntryCount].rowIndex = rowIndex;
        pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = rowByteCount;
        pageState->controlEntryCount = pageState->controlEntryCount + 1;
        break;
    case 13:
        pageState->controlEntries[pageState->controlEntryCount].kind = 13;
        pageState->controlEntries[pageState->controlEntryCount].argument = controlArgument;
        pageState->controlEntries[pageState->controlEntryCount].rowIndex = rowIndex;
        pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = rowByteCount;
        pageState->controlEntryCount = pageState->controlEntryCount + 1;
        break;
    case 15:
        pageState->controlEntries[pageState->controlEntryCount].kind = 15;
        pageState->controlEntries[pageState->controlEntryCount].argument = controlArgument + 1;
        pageState->controlEntries[pageState->controlEntryCount].rowIndex = rowIndex;
        pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = rowByteCount;
        pageState->controlEntryCount = pageState->controlEntryCount + 1;
        break;
    case 6:
    case 9:
    case 14:
        if (Text_GetControlCode(*textCursor) == 14) suppressRevealSound = 1;
        pageState->controlEntries[pageState->controlEntryCount].kind = Text_GetControlCode(*textCursor);
        pageState->controlEntries[pageState->controlEntryCount].argument = controlArgument;
        if (rowByteCount == 0) {
            if (rowIndex == 0) {
                pageState->controlEntries[pageState->controlEntryCount].rowIndex = 0;
                pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = 0;
            } else {
                pageState->controlEntries[pageState->controlEntryCount].rowIndex = (u8)(rowIndex - 1);
                pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = (u8)(previousRowByteCount - 1);
            }
        } else {
            pageState->controlEntries[pageState->controlEntryCount].rowIndex = rowIndex;
            pageState->controlEntries[pageState->controlEntryCount].rowByteIndex = rowByteCount - 1;
        }
        pageState->controlEntryCount = pageState->controlEntryCount + 1;
        break;
    default:
        break;
    }
    textCursor += 2;
    goto inner_cond;
plain:
    rowTextBuffer[rowByteCount] = *textCursor;
    rowPaletteOffsets[rowByteCount] = currentPaletteOffset;
    switch (pageState->revealDelayMode) {
    case 0:
        if ((((*SaveData_GetMenuOptionFlags()) << 30) >> 31) == 1) rowRevealDelays[rowByteCount] = 2;
        else rowRevealDelays[rowByteCount] = 0;
        break;
    case 1:
        rowRevealDelays[rowByteCount] = 0;
        break;
    }
    if (Text_ControlCodeEquals(*textCursor, 11) != 0) {
        rowByteCount = rowByteCount + 1;
        rowTextBuffer[rowByteCount] = textCursor[1];
        rowPaletteOffsets[rowByteCount] = currentPaletteOffset;
        switch (pageState->revealDelayMode) {
        case 0:
            if ((((*SaveData_GetMenuOptionFlags()) << 30) >> 31) == 1) rowRevealDelays[rowByteCount] = 2;
            else rowRevealDelays[rowByteCount] = 0;
            break;
        case 1:
            rowRevealDelays[rowByteCount] = 0;
            break;
        }
    }
    if (Text_IsControlCode(*textCursor) != 0) textCursor++;
    textCursor++;
    rowByteCount = rowByteCount + 1;
inner_cond:
    if (Text_ControlCodeEquals(*textCursor, 0) != 0) goto inner_exit;
    if (Text_ControlCodeEquals(*textCursor, 1) == 0) goto inner_body;
inner_exit:
    if (rowByteCount != 0) {
        s32 j;
        WindowTextControlEntry *controlEntries;
        rowTextBuffer[rowByteCount] = 0;
        previousRowByteCount = rowByteCount;
        textObjectId = -1;
        MI_CpuFill8(&rowParameters, 0, 0x160);
        rowParameters.initialRevealDelay = cumulativeRevealDelay;
        rowParameters.b0 = 1;
        rowParameters.dflt = 0x1f;
        rowParameters.b0 = 0;
        rowParameters.vertexColor = 0x7fff;
        rowParameters.text = Mem_AllocSigned(3, rowByteCount + 1);
        rowParameters.ownsTextBuffer = 1;
        Text_Copy(rowParameters.text, rowTextBuffer);
        MI_CpuCopy8(rowPaletteOffsets, rowParameters.glyphPaletteOffsets, 0xf8);
        MI_CpuCopy8(rowRevealDelays, rowParameters.revealDelayBytes, 0x3e);
        rowParameters.extra = U32(window, 0x198);
        j = 0;
        goto accum_cond;
    accum_body:
        cumulativeRevealDelay = (u16)(cumulativeRevealDelay + rowParameters.revealDelayBytes[j]);
        j++;
    accum_cond:
        if (j < rowByteCount) goto accum_body;
        rowParameters.owner = window;
        rowParameters.b4 = (u8)flag;
        switch (S32(window, 0xc)) {
        case 0:
            switch (U32(pageState->window, 0x35c)) {
            case 0:
            case 2:
                if (U32(pageState->window, 0x360) != 0) {
                    hitRectWidthReduction = 0x4c;
                    rowParameters.x = 0x40;
                } else {
                    hitRectWidthReduction = 0x48;
                    rowParameters.x = 8;
                }
                break;
            case 1:
            case 3:
                hitRectWidthReduction = 0x4c;
                rowParameters.x = 0x114 - U16(window, 0x14);
                break;
            default:
                break;
            }
            rowParameters.y = S16(window, 0x12) + 7 + (rowIndex << 4);
            rowParameters.z = -500;
            textObjectId = TextObject_CreateWithGlyphUpload(&rowParameters);
            ((WindowTextObjectIdView *)(pageState->window + rowIndex * 2))->id = textObjectId;
            TextObject_SetAllGlyphPaletteOffsetsById(textObjectId, 8);
            break;
        case 1:
            if (((U32(window, 0x270) << 24) >> 31) == 0) {
                hitRectWidthReduction = 0x10;
                rowParameters.x = S16(window, 0x10) + 8;
            } else {
                s32 rowWidthPixels;
                hitRectWidthReduction = 0x10;
                rowWidthPixels = Text_GetLineWidth(rowParameters.text, 0);
                rowParameters.x = S16(window, 0x10) + ((s32)(U16(window, 0x14) - rowWidthPixels) / 2);
            }
            if (S32(window, 0x1b0) == 0) {
                rowParameters.y = S16(window, 0x12) + 4 + (rowIndex << 4);
            } else {
                rowParameters.y = S16(window, 0x12) + 13 + (rowIndex << 4);
            }
            rowParameters.z = -100;
            if (((U32(window, 0x270) << 19) >> 31) != 0) {
                textObjectId = TextObject_CreateWithLinearGlyphUpload(&rowParameters);
            } else {
                textObjectId = TextObject_CreateWithGlyphUpload(&rowParameters);
            }
            ((WindowTextObjectIdView *)(pageState->window + rowIndex * 2))->id = textObjectId;
            break;
        }
        j = 0;
        controlEntries = pageState->controlEntries;
        goto ent_cond;
    ent_body: {
        WindowTextControlEntry *controlEntry = &controlEntries[j];
        if (controlEntry->kind != 12 && controlEntry->kind != 13) goto other;
        if (controlEntry->argument != 0) {
            s32 positionControlShiftIndex;
            TextObject_OffsetGlyphXPositionsById(((WindowTextObjectIdView *)(pageState->window + rowIndex * 2))->id, controlEntry->rowByteIndex, controlEntry->argument);
            positionControlShiftIndex = j;
            goto shift1_cond;
        shift1_body:
            pageState->controlEntries[positionControlShiftIndex] = pageState->controlEntries[positionControlShiftIndex + 1];
            positionControlShiftIndex++;
        shift1_cond:
            if (positionControlShiftIndex < pageState->controlEntryCount - 1) goto shift1_body;
            j--;
            pageState->controlEntryCount--;
        } else other: if (controlEntry->kind == 15 && controlEntry->argument != 0) {
            s32 spacingControlShiftIndex;
            if (controlEntry->argument == 1) {
                TextObject_OffsetGlyphXPositionsById(((WindowTextObjectIdView *)(pageState->window + rowIndex * 2))->id, controlEntry->rowByteIndex, 6);
            }
            spacingControlShiftIndex = j;
            goto shift2_cond;
        shift2_body:
            pageState->controlEntries[spacingControlShiftIndex] = pageState->controlEntries[spacingControlShiftIndex + 1];
            spacingControlShiftIndex++;
        shift2_cond:
            if (spacingControlShiftIndex < pageState->controlEntryCount - 1) goto shift2_body;
            j--;
            pageState->controlEntryCount--;
        }
        }
        j++;
    ent_cond:
        if (j < pageState->controlEntryCount) goto ent_body;
        if (choiceBlockActive == 1) {
            pageState->ac[(u8)(U8(pageState, 0xa4) - remainingChoiceRows - 1)] = textObjectId;
            if (((U32(window, 0x270) << 24) >> 31) == 1) {
                if (choiceAlignedX == 0) {
                    choiceAlignedX = rowParameters.x;
                } else {
                    TextObject_SetIdArrayPosition(&textObjectId, 1, choiceAlignedX, rowParameters.y);
                }
            } else {
                TextObject_TranslateIdArray(&textObjectId, 1, 12, 0);
            }
            TextObject_SetAllGlyphPaletteOffsetsById(textObjectId, 0);
            if (remainingChoiceRows == 0) choiceBlockActive = 0;
            if (PTR(window, 0x19c) != 0) {
                choiceHitRect.x0 = rowParameters.x;
                choiceHitRect.y0 = rowParameters.y;
                choiceHitRect.x1 = choiceHitRect.x0 + U16(window, 0x14) - hitRectWidthReduction;
                choiceHitRect.y1 = choiceHitRect.y0 + 16;
                HitRects_Add(PTR(window, 0x19c), &choiceHitRect, 1);
            }
        }
    }
    if (Text_ControlCodeEquals(*textCursor, 1) != 0) {
        if (initializeRemainingBuffer != 0) {
            u32 offset = (textCursor + 2) - sourceText;
            if (sourceByteCount != offset) {
                pageState->remainingBufferByteCount = sourceByteCount - offset;
                if (pageState->ownsRemainingTextBuffer == 0) {
                    pageState->remainingTextBuffer = textCursor + 2;
                } else {
                    pageState->remainingTextBuffer = Mem_AllocSigned(3, pageState->remainingBufferByteCount);
                    MI_CpuCopy8(textCursor + 2, pageState->remainingTextBuffer, pageState->remainingBufferByteCount);
                }
                pageState->nextPageCursor = pageState->remainingTextBuffer;
            }
            if (pageState->ownsRemainingTextBuffer != 0) Mem_FreeThunk(sourceText);
        } else {
            pageState->nextPageCursor = textCursor + 2;
            if ((s32)((u8 *)pageState->nextPageCursor - (u8 *)pageState->remainingTextBuffer) >= pageState->remainingBufferByteCount) {
                if (pageState->ownsRemainingTextBuffer != 0) Mem_FreeThunk(pageState->remainingTextBuffer);
                pageState->remainingTextBuffer = 0;
                pageState->nextPageCursor = 0;
                pageState->remainingBufferByteCount = 0;
            }
        }
        goto finish;
    } else {
        if (Text_IsControlCode(*textCursor) != 0) textCursor++;
        rowIndex++;
        textCursor++;
        if (S32(window, 0xc) == 0 && rowIndex >= c0 + 3) {
            pageState->pageAdvanceMode = 1;
            if (initializeRemainingBuffer != 0) {
                u32 offset = textCursor - sourceText;
                if (sourceByteCount != offset) {
                    pageState->remainingBufferByteCount = sourceByteCount - offset;
                    if (pageState->ownsRemainingTextBuffer == 0) {
                        pageState->remainingTextBuffer = textCursor;
                    } else {
                        pageState->remainingTextBuffer = Mem_AllocSigned(3, pageState->remainingBufferByteCount);
                        MI_CpuCopy8(textCursor, pageState->remainingTextBuffer, pageState->remainingBufferByteCount);
                    }
                    pageState->nextPageCursor = pageState->remainingTextBuffer;
                }
                if (pageState->ownsRemainingTextBuffer != 0) Mem_FreeThunk(sourceText);
            } else {
                pageState->nextPageCursor = textCursor;
            }
            goto finish;
        }
    }
outer_cond:
    if ((u32)(textCursor - sourceText) <= sourceByteCount) goto outer_body;
finish:
    if (suppressRevealSound == 0) return;
    switch (U32(window, 0xc)) {
    case 0:
        i = 0;
        goto fina_cond;
    fina_body:
        if (i >= 3) return;
        if (((WindowTextObjectIdView *)(pageState->window + i * 2))->id != -1) TextObject_SetRevealSoundEnabled(((WindowTextObjectIdView *)(pageState->window + i * 2))->id, 0);
        i++;
    fina_cond:
        if (i < rowIndex + 1) goto fina_body;
        return;
    case 1:
        i = 0;
        goto finb_cond;
    finb_body:
        if (i >= 10) return;
        if (((WindowTextObjectIdView *)(pageState->window + i * 2))->id != -1) TextObject_SetRevealSoundEnabled(((WindowTextObjectIdView *)(pageState->window + i * 2))->id, 0);
        i++;
    finb_cond:
        if (i < rowIndex + 1) goto finb_body;
    }

}

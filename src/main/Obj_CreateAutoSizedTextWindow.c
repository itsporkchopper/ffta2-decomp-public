#include "types.h"
typedef struct { u8 textLineCount; u8 pad[3]; u8 *primaryTextLines[1]; } AutoSizedTextLineListPrefixView;
typedef struct { u8 pad[8]; s32 id; u8 pad1[0x384 - 0xc]; s32 showTextOnOpenMode; } AutoSizedFramedWindowPrefixView;

extern AutoSizedFramedWindowPrefixView *Obj_CreateFramedWindow(void *windowParameters, s32 contentWidthPixels, s32 contentLineCount);
extern s32 EventMessage_GetTokenAdvance(u8 *encodedToken, s32 z);
extern s32 Text_IsControlCode(s32 encodedValue);
extern void Obj_SetFramedWindowTextLines(AutoSizedFramedWindowPrefixView *window, AutoSizedTextLineListPrefixView *textLines);

s32 Obj_CreateAutoSizedTextWindow(void *windowParameters, AutoSizedTextLineListPrefixView *textLines)
{
    u32 maximumLineWidthPixels = 0;
    u32 textLineIndex = 0;
    u32 z = 0;
    u32 lineWidthPixels, encodedByteIndex;
    u8 *encodedTextLine;
    AutoSizedFramedWindowPrefixView *window;
    goto cond;
body:
    lineWidthPixels = 0;
    encodedByteIndex = lineWidthPixels;
    goto icond;
ibody:
    lineWidthPixels = (u8)(lineWidthPixels + EventMessage_GetTokenAdvance(encodedTextLine + encodedByteIndex, z));
    if (Text_IsControlCode(encodedTextLine[encodedByteIndex]) != 0) encodedByteIndex++;
    encodedByteIndex++;
icond:
    encodedTextLine = textLines->primaryTextLines[textLineIndex];
    if (encodedTextLine[encodedByteIndex] != 0) goto ibody;
    if (lineWidthPixels > maximumLineWidthPixels) maximumLineWidthPixels = lineWidthPixels;
    textLineIndex++;
cond:
    if (textLineIndex < textLines->textLineCount) goto body;
    window = Obj_CreateFramedWindow(windowParameters, maximumLineWidthPixels, textLines->textLineCount);
    window->showTextOnOpenMode = 1;
    Obj_SetFramedWindowTextLines(window, textLines);
    return window->id;
}

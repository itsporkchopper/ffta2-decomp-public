#include "obj_window.h"
extern void MI_CpuFill8(void *destination, int fillValue, int byteCount);
extern void Mem_FreeThunk(s32);
void Obj_ResetWindowTextState(ObjWindowTextState *textState)
{
    u8 choiceTextObjectIndex;
    s32 zeroValue;
    textState->window = 0;
    textState->textByteCount = 0;
    if (textState->textBuffer != 0) {
        Mem_FreeThunk(textState->textBuffer);
        textState->textBuffer = 0;
    }
    zeroValue = 0;
    textState->nextPageCursor = zeroValue;
    textState->pageAdvanceMode = zeroValue;
    textState->state = zeroValue;
    textState->timer = zeroValue - 1;
    textState->revealDelayMode = zeroValue;
    textState->controlCount = zeroValue;
    MI_CpuFill8(textState->controls, 0, 0x80);
    MI_CpuFill8(&textState->choices, 0, 0x20);
    choiceTextObjectIndex = 0;
    goto c;
 b: textState->choices.choiceTextObjectIds[choiceTextObjectIndex] = -1; choiceTextObjectIndex++;
 c: if (choiceTextObjectIndex < 4) goto b;
    {
        /* the text control bits at 0xdc, written as one word */
        u32 *textControlBits = (u32 *)((u8 *)textState + 0xdc);
        *textControlBits = (*textControlBits & ~1) | 1;
        *textControlBits &= ~2;
        *textControlBits &= ~4;
        *textControlBits &= ~8;
    }
    textState->destroyTextCallback = 0;
    textState->buildNextPageCallback = 0;
    textState->isTextRevealCompleteCallback = 0;
    textState->setTextVisibleCallback = 0;
    textState->isGlyphRevealCompleteCallback = 0;
    textState->fastForwardTextCallback = 0;
}

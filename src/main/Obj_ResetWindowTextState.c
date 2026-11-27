#include "types.h"
extern void MI_CpuFill8(void *destination, int fillValue, int byteCount);
extern void Mem_FreeThunk(s32);
void Obj_ResetWindowTextState(u8 *textState)
{
    u8 choiceTextObjectIndex;
    s32 zeroValue;
    *(s32 *)textState = 0;
    *(u16 *)(textState + 4) = 0;
    if (*(s32 *)(textState + 8) != 0) {
        Mem_FreeThunk(*(s32 *)(textState + 8));
        *(s32 *)(textState + 8) = 0;
    }
    zeroValue = 0;
    *(s32 *)(textState + 0xc) = zeroValue;
    *(s32 *)(textState + 0x10) = zeroValue;
    *(s32 *)(textState + 0x14) = zeroValue;
    *(s32 *)(textState + 0x18) = zeroValue - 1;
    *(s32 *)(textState + 0x1c) = zeroValue;
    textState[0x20] = zeroValue;
    MI_CpuFill8(textState + 0x24, 0, 0x80);
    MI_CpuFill8(textState + 0xa4, 0, 0x20);
    choiceTextObjectIndex = 0;
    goto c;
 b: ((s16 *)(textState + 0xac))[choiceTextObjectIndex] = -1; choiceTextObjectIndex++;
 c: if (choiceTextObjectIndex < 4) goto b;
    {
        u32 *textControlBits = (u32 *)(textState + 0xdc);
        *textControlBits = (*textControlBits & ~1) | 1;
        *textControlBits &= ~2;
        *textControlBits &= ~4;
        *textControlBits &= ~8;
    }
    *(s32 *)(textState + 0xc4) = 0;
    *(s32 *)(textState + 0xc8) = 0;
    *(s32 *)(textState + 0xcc) = 0;
    *(s32 *)(textState + 0xd0) = 0;
    *(s32 *)(textState + 0xd4) = 0;
    *(s32 *)(textState + 0xd8) = 0;
}

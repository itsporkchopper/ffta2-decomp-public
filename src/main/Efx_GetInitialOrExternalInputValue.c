#include "types.h"
typedef struct { u8 pad0[0x10]; u8 initialInputBytes[0x1df]; u8 initialInputByteCount; u8 pad[2]; u16 b : 9; u16 useExternalInputValues : 1; } EfxInputSelectionInstanceAccessView;
extern EfxInputSelectionInstanceAccessView *gEfxCurrentInstance;
extern struct { u8 pad[0x1e8]; s32 externalInputCount; } gEfxContextInstanceByte3Copy;
extern s32 gEfxFirstExternalInputValue[];
s32 Efx_GetInitialOrExternalInputValue(s32 inputIndex)
{
    if (gEfxCurrentInstance->useExternalInputValues == 0) {
        if (inputIndex > gEfxCurrentInstance->initialInputByteCount) return -1;
        return gEfxCurrentInstance->initialInputBytes[inputIndex];
    }
    if (inputIndex == -1) inputIndex = 0;
    if (inputIndex >= gEfxContextInstanceByte3Copy.externalInputCount) return -1;
    return gEfxFirstExternalInputValue[inputIndex];
}

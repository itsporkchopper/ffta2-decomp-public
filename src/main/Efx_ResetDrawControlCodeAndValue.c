#include "types.h"

typedef struct EfxDrawControlWords { s32 drawControlCode, f4, drawControlValueLowWord, drawControlValueHighWord; } EfxDrawControlWords;
extern EfxDrawControlWords gEfxDrawControlCode;

void Efx_ResetDrawControlCodeAndValue(void)
{
    EfxDrawControlWords *drawControl = &gEfxDrawControlCode;
    drawControl->drawControlCode = 0;
    drawControl->drawControlValueLowWord = 0;
    drawControl->drawControlValueHighWord = 0;
}

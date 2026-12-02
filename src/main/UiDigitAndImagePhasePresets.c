#include "types.h"

typedef struct {
    u8 spacePaddedNumberFormat[4];
    u8 zeroPaddedNumberFormat[5];
    s8 imagePhaseLimits[3];
} UiDigitAndImagePhasePresets;

const UiDigitAndImagePhasePresets gUiDigitFormatsAndImagePhaseLimits = {
    "%8d",
    "%08d",
    { 6, 10, 8 },
};

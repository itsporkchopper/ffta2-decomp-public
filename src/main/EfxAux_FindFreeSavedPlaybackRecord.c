#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
u8 *EfxAux_FindFreeSavedPlaybackRecord(void) {
    s32 i;
    u8 *p = SaveData_GetSecondaryBlockThunk() + 0x133c;
    i = 0;
    goto cond;
body:
    if (*p == 0) return p;
    i++;
    p += 8;
cond:
    if (i < 10) goto body;
    return 0;
}

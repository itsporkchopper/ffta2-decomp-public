#include "types.h"
typedef struct { u8 a; u8 pad[7]; } E;
extern u8 *SaveData_GetSecondaryBlockThunk(void);
E *EfxAux_GetSavedPlaybackRecordByIndex(s32 i) {
    E *e = (E *)(SaveData_GetSecondaryBlockThunk() + 0x133c);
    if (i < 0) i = 0;
    else if (i > 9) i = 9;
    if (e[i].a != 0) return &e[i];
    return 0;
}

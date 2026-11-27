#include "types.h"
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *SaveData_GetSecondaryBlockThunk(void);
u32 EventScript_QuerySecondarySaveBitEight(void)
{
    return SaveData_GetSecondaryBlockThunk()->f;
}

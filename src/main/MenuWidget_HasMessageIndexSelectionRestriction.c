#include "types.h"

typedef struct { u16 f0; u16 f2; } R;
extern R *SystemData_GetMessageIndexRecord(void);

s32 MenuWidget_HasMessageIndexSelectionRestriction(u32 a)
{
    if (a >= 0x41) return 0;
    if (SystemData_GetMessageIndexRecord()->f0 != 0) return 1;
    return 0;
}

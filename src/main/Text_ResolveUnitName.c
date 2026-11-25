#include "types.h"

typedef struct { u8 pad[0xc]; u8 b0; u8 b1; } S;
extern S *func_020bcb88(void);
extern s32 UnitTemplate_GetNameString(s32);
extern s32 UnitType_GetNameString(void);

s32 Text_ResolveUnitName(void)
{
    S *s = func_020bcb88();
    if (s->b0 != 0) {
        return UnitTemplate_GetNameString(s->b0);
    }
    if (s->b1 == 0) {
        return 0;
    }
    return UnitType_GetNameString();
}

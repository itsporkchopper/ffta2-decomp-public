#include "types.h"

typedef struct S6 { u8 f : 1; u8 pad; u16 pad2; u16 v; } S6;
extern BOOL MenuWidget_BuildPackedChoiceAvailabilityRecord(u32 a, S6 *b);

BOOL MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(u32 a)
{
    S6 s;
    if (MenuWidget_BuildPackedChoiceAvailabilityRecord(a, &s) == 0) {
        return 0;
    }
    if (s.f == 0) {
        return 0;
    }
    return s.v == 0xffff;
}

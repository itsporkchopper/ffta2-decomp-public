#include "types.h"
typedef struct { u8 a : 4; u8 b : 3; u8 c : 1; } S;
extern S *MenuWidget_GetSavedEntryRecord();
void MenuWidget_SetSavedEntryResultCode(u32 x, u8 v)
{
    S *s = MenuWidget_GetSavedEntryRecord();
    if (s->b != v) {
        s->b = v;
    }
}

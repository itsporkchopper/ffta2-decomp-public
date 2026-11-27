#include "types.h"
typedef struct { u8 type; } T;
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_EntryMatchesSavedByteChoices(u32 id);
extern void MenuWidget_GetEntryResultValues(u32 id, void *buf, s32 n);
extern s32 MenuWidget_HasEntryResultValues(void *buf);
u32 MenuWidget_AppendEntryPassingAdditionalFilters(u32 id, u32 flags, u16 *list, u32 n)
{
    u8 buf[0x20];
    T *t;
    u32 ok;
    if ((flags & 0xf000000) != 0) {
        t = SystemData_GetMenuEntryDefinition(id);
        ok = 0;
        if (flags & 0x1000000) {
            if (MenuWidget_EntryMatchesSavedByteChoices(id) != 0) ok = 1;
        }
        if (flags & 0x2000000) {
            if (t->type == 1) ok = 1;
        }
        if (flags & 0x4000000) {
            if (t->type == 4) ok = 1;
        }
        if (flags & 0x8000000) {
            MenuWidget_GetEntryResultValues(id, buf, 1);
            if (MenuWidget_HasEntryResultValues(buf) == 0) ok = 1;
        }
        if (ok == 0) return n;
    }
    if (list != 0) list[n] = id;
    return n + 1;
}

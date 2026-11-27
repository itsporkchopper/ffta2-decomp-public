#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
extern u32 EventScript_GetSavedEventFileIndexThunk();
extern u16 *EventScript_GetSavedResourceSelection();
extern s32 EventScript_LoadResources();
s32 EventScript_LoadResourcesFromSavedSelection(s32 m)
{
    u32 a;
    u32 b;
    u16 *p;
    u32 id;
    a = EventScript_GetSavedEventFileIndexThunk();
    id = gEventResources.h20;
    b = 0;
    if (id == 0 || id == 0xffff) goto skip;
    p = EventScript_GetSavedResourceSelection();
    switch (m) {
    case 0:
        if (p[2] != 0) a = p[2];
        if (p[1] != 0) b = p[1];
        break;
    case 1:
        if (p[3] != 0) a = p[3];
        if (p[1] != 0) b = p[1];
        break;
    }
skip:
    if (a >= 0x45b) return 0;
    switch (m) {
    case 0:
    case 1:
        return EventScript_LoadResources(a, b);
    default:
        return 0;
    }
}

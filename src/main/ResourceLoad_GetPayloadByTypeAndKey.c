#include "types.h"

typedef struct E {
    u8 type;
    u8 st;
    u8 pad[2];
    u32 v;
    u32 w;
    u32 x;
} E;

extern const u32 gResourceLoadSharedPayloadBuffersStorage[];
extern E *ResourceLoad_FindEntryByTypeAndKey(u8 *o, u32 type, u32 key);

u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *o, u32 type, u32 key)
{
    E *e;
    if (type == 6) {
        u32 i = (u16)key;
        if (i < 3) return gResourceLoadSharedPayloadBuffersStorage[i];
    }
    e = ResourceLoad_FindEntryByTypeAndKey(o, type, key);
    if (e == 0) return 0;
    return e->w;
}

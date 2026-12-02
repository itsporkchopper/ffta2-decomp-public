#include "types.h"

typedef struct ResourceLoadEntry {
    u8 type;
    u8 state;
    u8 pad[2];
    u32 v;
    u32 w;
    u32 x;
} ResourceLoadEntry;

u32 ResourceLoad_GetPayloadByIndex(u8 *group, u32 entryIndex)
{
    ResourceLoadEntry *entry;
    if (group == 0) return 0;
    if (entryIndex >= group[0x85]) return 0;
    entry = &((ResourceLoadEntry *)(group + 0x94))[entryIndex];
    switch (entry->state) {
    case 1: case 2: case 4:
        return 0;
    }
    switch (entry->type) {
    case 3: case 4: case 5: case 9:
        return 0;
    }
    return entry->w;
}

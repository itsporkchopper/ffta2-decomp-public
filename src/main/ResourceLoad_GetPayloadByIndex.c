#include "types.h"

typedef struct E {
    u8 type;
    u8 st;
    u8 pad[2];
    u32 v;
    u32 w;
    u32 x;
} E;

u32 ResourceLoad_GetPayloadByIndex(u8 *o, u32 idx)
{
    E *e;
    if (o == 0) return 0;
    if (idx >= o[0x85]) return 0;
    e = &((E *)(o + 0x94))[idx];
    switch (e->st) {
    case 1: case 2: case 4:
        return 0;
    }
    switch (e->type) {
    case 3: case 4: case 5: case 9:
        return 0;
    }
    return e->w;
}

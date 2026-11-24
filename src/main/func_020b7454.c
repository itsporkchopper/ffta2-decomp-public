#include "types.h"

typedef struct {
    u8 pad[10];
    u8 b10;
} Rec;

extern Rec *AbilityData_GetRecord(s32 id);
extern u32 func_02090298(void *a, void *b);

BOOL func_020b7454(void *unused, s32 id, void *a, void *b)
{
    u32 m = -1;

    if (id < 1 || id > 0x335) {
        return 1;
    }
    switch (AbilityData_GetRecord(id)->b10) {
    case 1: m = 2; break;
    case 2: m = 0x10000; break;
    case 3: m = 0x20000; break;
    case 4: m = 0x40000; break;
    case 5: m = 0x80000; break;
    }
    if (m != -1) {
        return (m & func_02090298(a, b)) != 0;
    }
    return 1;
}

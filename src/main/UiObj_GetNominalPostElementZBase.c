#include "types.h"

typedef struct {
    u8 pad[0x2c];
    s32 f2c;
    u8 pad2[0x70 - 0x30];
    s32 f70;
} O;

s32 UiObj_GetNominalPostElementZBase(O *o)
{
    if (o == 0) {
        return 0;
    }
    return -(o->f70 - (o->f2c + 1) * 100);
}

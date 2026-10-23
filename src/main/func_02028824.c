#include "types.h"

typedef struct K { u8 pad[0x9e]; u8 kind; } K;
typedef struct O { u8 pad[0xe0]; K *k; } O;
extern u32 func_02029484(O *o, u32 b);
extern u32 func_02028c70(O *o, u32 b);
extern u32 func_02029610(O *o, u32 b);
extern u32 func_02029990(O *o, u32 b);

u32 func_02028824(O *o, u32 b)
{
    switch (o->k->kind) {
    case 0:
        return func_02029484(o, b);
    case 1:
        return func_02028c70(o, b);
    case 2:
        return func_02029610(o, b);
    case 3:
        return func_02029990(o, b);
    default:
        return 0;
    }
}

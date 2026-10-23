#include "types.h"

typedef struct K { u8 pad[0x9e]; u8 kind; } K;
typedef struct O { u8 pad[0xe0]; K *k; } O;
extern u32 func_02029460(O *o);
extern u32 func_02028c40(O *o);
extern u32 func_020295bc(O *o);
extern u32 func_0202991c(O *o);

u32 func_02028660(O *o)
{
    switch (o->k->kind) {
    case 0:
        return func_02029460(o);
    case 1:
        return func_02028c40(o);
    case 2:
        return func_020295bc(o);
    case 3:
        return func_0202991c(o);
    default:
        return 0;
    }
}

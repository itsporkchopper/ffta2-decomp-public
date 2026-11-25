#include "types.h"
typedef struct { u8 pad[0x14]; u16 f14; u16 f16; s32 f18; u32 f1c; u32 f20; u8 pad2[3]; u8 f27; } O;
extern void Heap_FreeById(u32, s32 *);
void UiText_ReleaseElementData(O *o)
{
    if (o->f18 != -1) {
        if (!(o->f27 & 1)) {
            u32 k = 1;
            if (o->f16 != 0) {
                k = 8;
            }
            Heap_FreeById(k, &o->f18);
        }
        o->f18 = -1;
    }
    o->f16 = 0;
    o->f14 = 0;
    o->f20 = 0;
    o->f1c = 0;
}

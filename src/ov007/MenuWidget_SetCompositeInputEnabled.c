#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad7d[0xfc - 0x7d];
    u32 c0 : 1;
    u32 c1 : 1;
    u32 c2 : 1;
} O;
extern void MenuWidget_SetCompositeContentViewGate(O *o, u32 b);
void MenuWidget_SetCompositeInputEnabled(O *o, u32 b)
{
    if (o == 0) return;
    if (o->f7c != 4) return;
    MenuWidget_SetCompositeContentViewGate(o, b != 0);
    o->c2 = b;
}

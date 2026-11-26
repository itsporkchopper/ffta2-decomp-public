#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *fn, void *c);
extern void MenuWidget_HandleIndexedMessageHostMessage(void);

void MenuWidget_CreateIndexedMessageHost(u8 v)
{
    struct {
        u8 b;
        u8 pad[3];
        u32 f4;
        u8 *p;
        u32 fc;
    } s;
    s.b = v;
    s.p = &s.b;
    UiObj_Create(0, 0xe0, MenuWidget_HandleIndexedMessageHostMessage, &s.f4);
}

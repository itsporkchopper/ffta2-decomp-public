#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *fn, void *c);
extern void MenuWidget_HandleIndexedMessageHostMessage(void);

void MenuWidget_CreateIndexedMessageHost(u8 mode)
{
    struct {
        u8 mode;
        u8 pad[3];
        u32 f4;
        u8 *initArgs;
        u32 fc;
    } createStorage;
    createStorage.mode = mode;
    createStorage.initArgs = &createStorage.mode;
    UiObj_Create(0, 0xe0, MenuWidget_HandleIndexedMessageHostMessage, &createStorage.f4);
}

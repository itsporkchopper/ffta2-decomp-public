#include "types.h"

extern void UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleNumberRowMessage(void);

void MenuWidget_CreateNumberRow(u8 value, u8 imageOffset)
{
    struct { u32 x; u8 *initArgs; u32 y; } createMessage;
    u8 initStorage[4];
    initStorage[0] = value;
    initStorage[1] = imageOffset;
    createMessage.initArgs = initStorage;
    UiObj_Create(0, 0x1cc, MenuWidget_HandleNumberRowMessage, &createMessage);
}

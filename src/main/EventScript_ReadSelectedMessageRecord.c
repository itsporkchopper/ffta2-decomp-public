#include "types.h"

extern s32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern u8 *SaveData_GetSceneLoadParameters(void);
extern void EventMessage_ReadRecord(s32, u32, u32, u32);

void EventScript_ReadSelectedMessageRecord(u32 a)
{
    s32 x = EventScript_GetMessageData();
    u32 y = EventScript_GetSecondaryResourceSection();
    u8 *p = SaveData_GetSceneLoadParameters();
    if (x == -1) return;
    EventMessage_ReadRecord(x, y, p[0x12], a);
}

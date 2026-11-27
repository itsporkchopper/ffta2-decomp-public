#include "types.h"

typedef struct { u32 p0 : 8; u32 f8 : 1; u32 p1 : 3; s32 f12 : 1; s32 f13 : 1; } F;

extern s32 SaveData_GetSelectedMessageIndex(void);
extern s32 SaveData_GetByteVariable(s32);
extern F *SaveData_GetSecondaryBlockThunk(void);
extern void MenuGraphics_StartSubDisplaySetupTask(s32, s32, u32, u32);

void EventScript_StartSavedSubDisplaySetup(void)
{
    u16 x = SaveData_GetSelectedMessageIndex() + 0x3a98;
    u16 y = SaveData_GetByteVariable(0x172) + 0x36b0;
    if (!SaveData_GetSecondaryBlockThunk()->f13) x = 0;
    if (!SaveData_GetSecondaryBlockThunk()->f12) y = 0;
    MenuGraphics_StartSubDisplaySetupTask(0, SaveData_GetSecondaryBlockThunk()->f8 != 0, y, x);
}

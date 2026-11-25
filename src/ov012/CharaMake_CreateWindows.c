#include "types.h"

typedef struct { s32 layoutSelector; s32 elementId; s32 f8; s32 listElementId; void *itemCallback; void *state; } CharaMakeWindowConfigAccess;
typedef struct { s32 z; u32 resourceHandle; CharaMakeWindowConfigAccess *windowConfig; } CharaMakeWindowCreateArgs;

extern void CharaMake_HandleSharedImageWindowMessage(void);
extern void CharaMake_HandleChoiceStepWindowMessage(void);
extern void CharaMake_UpdateChoiceRowImages(void);
extern void CharaMake_HandleChoiceListWindowMessage(void);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 UiObj_Create(s32, s32, void *, void *);
extern void UiObj_ShowTree(u32);

void CharaMake_CreateWindows(u32 *self) {
    CharaMakeWindowCreateArgs createArgs;
    CharaMakeWindowConfigAccess windowConfig;
    MI_CpuFill8(&windowConfig, 0, 0x18);
    createArgs.z = 0;
    createArgs.resourceHandle = self[0];
    createArgs.windowConfig = &windowConfig;
    windowConfig.state = self;
    windowConfig.layoutSelector = 1;
    windowConfig.elementId = 0;
    windowConfig.f8 = -1;
    self[1] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &createArgs);
    windowConfig.layoutSelector = 2;
    windowConfig.f8 = -1;
    self[2] = UiObj_Create(0, 0x88, CharaMake_HandleChoiceStepWindowMessage, &createArgs);
    windowConfig.layoutSelector = 3;
    windowConfig.elementId = 0;
    windowConfig.f8 = -1;
    self[3] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &createArgs);
    windowConfig.layoutSelector = 4;
    windowConfig.listElementId = 0;
    windowConfig.itemCallback = CharaMake_UpdateChoiceRowImages;
    windowConfig.elementId = -1;
    windowConfig.f8 = -1;
    self[4] = UiObj_Create(0, 0x1c8, CharaMake_HandleChoiceListWindowMessage, &createArgs);
    windowConfig.layoutSelector = 6;
    windowConfig.elementId = 0;
    windowConfig.f8 = 0xc;
    self[6] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &createArgs);
    UiObj_ShowTree(self[1]);
    UiObj_ShowTree(self[2]);
    UiObj_ShowTree(self[3]);
    UiObj_ShowTree(self[4]);
}

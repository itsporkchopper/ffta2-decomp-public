#include "ui_object.h"


typedef struct WorldMapMiniRuntimeStatePrefix {
    u8 pad[0x1c];
    u32 mapLayoutId;
} WorldMapMiniRuntimeStatePrefix;

extern WorldMapMiniRuntimeStatePrefix *gWorldMapMiniRuntimeState;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 WorldMapMini_HandleBaseWindowMessage(u8 *object, u32 *message)
{
    if (*message == 1) {
        UiLayoutHeader *layoutHeader;
        u32 mapLayoutId = gWorldMapMiniRuntimeState->mapLayoutId;
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, mapLayoutId, 0, object);
        }
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        UiObj_ShowTree(object);
    } else {
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

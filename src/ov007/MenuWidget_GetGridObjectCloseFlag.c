#include "types.h"

typedef struct MenuWidgetGridCloseFlagAccess { u8 pad[0x80]; s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 closeFlag : 1; } MenuWidgetGridCloseFlagAccess;

s32 MenuWidget_GetGridObjectCloseFlag(MenuWidgetGridCloseFlagAccess *gridObject)
{
    if (gridObject != 0) return gridObject->closeFlag;
    return 1;
}

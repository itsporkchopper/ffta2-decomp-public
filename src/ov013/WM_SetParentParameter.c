#include "types.h"

typedef struct { void *gameInfo; u16 gameInfoLength; u8 p6[0xe]; u16 f14; u8 p16[0x1e]; u16 f34; u16 f36; } ParentParameter;

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern s32 WmCheckParentParameter(ParentParameter *s);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern void DC_StoreRange(void *p, u32 n);
extern s32 WMi_SendCommand(s32 a, s32 b, ParentParameter *c);

s32 WM_SetParentParameter(s32 callbackAddress, ParentParameter *parentParameter)
{
    s32 result;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    if (parentParameter == 0) {
        return 6;
    }
    if (parentParameter->gameInfoLength != 0 && parentParameter->gameInfo == 0) {
        return 6;
    }
    if (parentParameter->f34 + (parentParameter->f14 != 0 ? 0x2a : 0) > 0x200
        || parentParameter->f36 + (parentParameter->f14 != 0 ? 6 : 0) > 0x200) {
        return 6;
    }
    WmCheckParentParameter(parentParameter);
    WMi_SetCallbackTable(7, callbackAddress);
    DC_StoreRange(parentParameter, 0x40);
    if (parentParameter->gameInfoLength != 0) {
        DC_StoreRange(parentParameter->gameInfo, parentParameter->gameInfoLength);
    }
    result = WMi_SendCommand(7, 1, parentParameter);
    if (result == 0) {
        result = 2;
    }
    return result;
}

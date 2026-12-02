#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinQueryTextPanelOrMapCursorTouchStateArgumentFormatStorage[];
extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);
s32 ScriptBuiltin_QueryTextPanelOrMapCursorTouchState(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryTextPanelOrMapCursorTouchStateArgumentFormatStorage, &a);
    if (a >= 0x400) {
        s32 touchFlags;
        touchFlags = Touch_GetFlags();
        vmView->intResult = 0;
        if (!(touchFlags & 2)) goto end;
        {
            u8 touchX, touchY;
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                    s16 screenX, screenY;
                    s32 cursorBoxLeft, cursorBoxTop, cursorBoxRight, cursorBoxBottom;
                    s32 touchInsideCursorBox;
                    s32 xx, yy;
                    MapCursor_GetScreenPosition(&screenX, &screenY);
                    cursorBoxLeft = screenX - 0x10;
                    cursorBoxTop = screenY - 8;
                    cursorBoxRight = cursorBoxLeft + 0x20;
                    cursorBoxBottom = cursorBoxTop + 0x10;
                    yy = touchY;
                    xx = touchX;
                    if (xx < cursorBoxLeft || xx > cursorBoxRight) {
                        touchInsideCursorBox = 0;
                    } else if (yy < cursorBoxTop || yy > cursorBoxBottom) {
                        touchInsideCursorBox = 0;
                    } else {
                        touchInsideCursorBox = 1;
                    }
                    if (touchInsideCursorBox != 0) {
                        vmView->intResult = 3;
                    }
                }
            }
        }
        return 2;
    }
    switch (UiTextPanel_GetTouchStateById(a)) {
    case 1:
        vmView->intResult = 1;
        break;
    case 2:
        vmView->intResult = 2;
        break;
    case 3:
        vmView->intResult = 3;
        break;
    case 4:
        vmView->intResult = 4;
        break;
    case 5:
        vmView->intResult = 4;
        break;
    case 6:
        vmView->intResult = 4;
        break;
    default:
        vmView->intResult = 0;
        break;
    }
end:
    return 2;
}

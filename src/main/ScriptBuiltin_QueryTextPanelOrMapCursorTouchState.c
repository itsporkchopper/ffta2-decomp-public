#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinQueryTextPanelOrMapCursorTouchStateArgumentFormatStorage[];
extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern s32 UiTextPanel_GetTouchStateById(void);
s32 ScriptBuiltin_QueryTextPanelOrMapCursorTouchState(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryTextPanelOrMapCursorTouchStateArgumentFormatStorage, &a);
    if (a >= 0x400) {
        s32 f;
        f = Touch_GetFlags();
        vmView->f208 = 0;
        if (!(f & 2)) goto end;
        {
            u8 x, y;
            if (Touch_GetPos(&x, &y) != 0) {
                if (HitRects_HasOtherHitAt(0, x, y) == 0) {
                    s16 px, py;
                    s32 lx, ly, hx, hy;
                    s32 in;
                    s32 xx, yy;
                    MapCursor_GetScreenPosition(&px, &py);
                    lx = px - 0x10;
                    ly = py - 8;
                    hx = lx + 0x20;
                    hy = ly + 0x10;
                    yy = y;
                    xx = x;
                    if (xx < lx || xx > hx) {
                        in = 0;
                    } else if (yy < ly || yy > hy) {
                        in = 0;
                    } else {
                        in = 1;
                    }
                    if (in != 0) {
                        vmView->f208 = 3;
                    }
                }
            }
        }
        return 2;
    }
    switch (UiTextPanel_GetTouchStateById()) {
    case 1:
        vmView->f208 = 1;
        break;
    case 2:
        vmView->f208 = 2;
        break;
    case 3:
        vmView->f208 = 3;
        break;
    case 4:
        vmView->f208 = 4;
        break;
    case 5:
        vmView->f208 = 4;
        break;
    case 6:
        vmView->f208 = 4;
        break;
    default:
        vmView->f208 = 0;
        break;
    }
end:
    return 2;
}

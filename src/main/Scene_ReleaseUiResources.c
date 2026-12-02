#include "types.h"
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern void Text_ReleaseFontPaletteAllocationThunk(void);
extern void Obj_ReleaseListStorage(void);
extern void TextObject_ReleaseListsAndInlineTexture(void);
extern void HelpWindow_DestroyObjectAndTask(void);
extern s32 Scene_GetSharedUiMessageUnloadGate(void);
extern void Scene_SetSharedUiMessageUnloadGate();
extern void MsgGroup_Unload();
void Scene_ReleaseUiResources(void)
{
    s32 currentId = Scene_GetCurrentId();
    Text_ReleaseFontPaletteAllocationThunk();
    Obj_ReleaseListStorage();
    TextObject_ReleaseListsAndInlineTexture();
    switch (currentId) {
    case 9:
        MsgGroup_Unload(0x34);
    case 7:
        MsgGroup_Unload(0x25);
        break;
    case 3:
        HelpWindow_DestroyObjectAndTask();
        if (Scene_GetSharedUiMessageUnloadGate() != 0) {
            MsgGroup_Unload(2);
            MsgGroup_Unload(3);
            MsgGroup_Unload(0xc);
            MsgGroup_Unload(0x25);
            MsgGroup_Unload(0xb);
        } else {
            Scene_SetSharedUiMessageUnloadGate(1);
        }
        break;
    case 2:
        HelpWindow_DestroyObjectAndTask();
        switch (Scene_GetSubmode()) {
        case 0:
            if (Scene_GetSharedUiMessageUnloadGate() != 0) {
                MsgGroup_Unload(2);
                MsgGroup_Unload(3);
                MsgGroup_Unload(0xc);
                MsgGroup_Unload(0x25);
                MsgGroup_Unload(0xb);
            } else {
                Scene_SetSharedUiMessageUnloadGate(1);
            }
            break;
        case 2:
            MsgGroup_Unload(0x10);
            MsgGroup_Unload(0x2c);
            MsgGroup_Unload(4);
            MsgGroup_Unload(0xd);
            MsgGroup_Unload(0xb);
            MsgGroup_Unload(7);
            break;
        case 3:
            MsgGroup_Unload(0x12);
            MsgGroup_Unload(0x32);
            MsgGroup_Unload(0xb);
            MsgGroup_Unload(0x27);
            MsgGroup_Unload(7);
            MsgGroup_Unload(2);
            MsgGroup_Unload(3);
            MsgGroup_Unload(0x18);
            break;
        case 5:
            MsgGroup_Unload(7);
            MsgGroup_Unload(0xb);
            MsgGroup_Unload(0x25);
            break;
        case 4:
            MsgGroup_Unload(7);
            break;
        case 6:
            MsgGroup_Unload(7);
            break;
        case 7:
            MsgGroup_Unload(0x34);
            MsgGroup_Unload(0x25);
            break;
        case 1:
        case 8:
            break;
        }
        break;
    case 4: case 5: case 6:
        MsgGroup_Unload(4);
        MsgGroup_Unload(0xd);
        MsgGroup_Unload(5);
        MsgGroup_Unload(7);
        if (currentId == 5) {
            MsgGroup_Unload(0x2c);
            MsgGroup_Unload(0x10);
            MsgGroup_Unload(0xb);
            MsgGroup_Unload(0x36);
        } else if (currentId == 6) {
            MsgGroup_Unload(0x10);
            MsgGroup_Unload(0xb);
            MsgGroup_Unload(0x36);
        } else if (currentId == 4) {
            MsgGroup_Unload(0x2c);
            MsgGroup_Unload(0x23);
            MsgGroup_Unload(0x20);
            MsgGroup_Unload(0x21);
            MsgGroup_Unload(0x25);
            MsgGroup_Unload(0xb);
        }
        break;
    case 8:
        MsgGroup_Unload(0x25);
        MsgGroup_Unload(6);
        MsgGroup_Unload(0x34);
        break;
    case 10:
        break;
    }
}

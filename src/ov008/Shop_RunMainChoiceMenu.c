#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(u32 a);
} S;

extern u32 gShopMainMessageWindowId;
extern u16 gShopMainChoiceMessageStorage[];
extern void (*gShopMainChoiceCallbacks[])(S *s);

extern void *Unit_ResolveSelector(u32 a);
extern u32 Unit_GetFaceTextureId(void *object);
extern void EventScript_EnsureChoiceFaceTexture(u32 a, u32 b);
extern u32 UiResource_AreLoadsComplete(void);
extern u32 ItemMenu_GetEquipmentStateResetFlag(void);
extern void ItemMenu_ClearEquipmentStateResetFlag(void);
extern u32 SaveData_GetFlag(u32 a);
extern void Shop_CreateMessageWindow(u32 *out, u32 a);
extern void Shop_SetMessageWindowText(u32 *p, u32 a);
extern void Shop_CreateMainChoiceWindow(u32 *out, u32 a);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern u32 Obj_GetStateById(u32 h);
extern u32 Obj_GetChoiceIndexById(u32 h);
extern void Obj_SetCurrentById(u32 h);
extern void Obj_RequestCloseById(u32 h);
extern void Obj_DestroyById(u32 *h);
extern void Sound_PlayMenuEffect(u32 a);
extern void Graphics_SetNextScreenFadeSuppressed(u32 a, u32 b);

u32 Shop_RunMainChoiceMenu(S *s)
{
    u32 h;
    u8 B[2];
    u32 prev;
    u32 idx;
    u32 fl1;
    u32 cn1;
    u32 pd1;
    u32 r;

    h = -1;
    idx = 0;
    fl1 = idx;
    prev = 5;
    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(Unit_ResolveSelector(0x1a)), 1);
w0:
    if (UiResource_AreLoadsComplete() == 0) {
        s->cb(1);
        goto w0;
    }
    gShopMainMessageWindowId = -1;
    if (ItemMenu_GetEquipmentStateResetFlag() == 0) {
        if (SaveData_GetFlag(0x4c) == 1) {
            Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), 0xc351);
            cn1 = 0;
            for (;;) {
                pd1 = Pad_GetPressed();
                r = Touch_GetFlags();
                if (r & 4) {
                    fl1 = 1;
                }
                if (fl1 != 0 && (r & 2)) {
                    if (Touch_GetPos(B + 1, B) != 0) {
                        pd1 = 1;
                    }
                }
                if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
                    if (pd1 & 3) {
                        break;
                    }
                    cn1++;
                    if (cn1 >= 0x78) {
                        break;
                    }
                }
                s->cb(1);
            }
        }
    } else {
        idx = 2;
        ItemMenu_ClearEquipmentStateResetFlag();
    }
    Shop_CreateMainChoiceWindow(&h, idx);
    for (;;) {
        idx = Obj_GetChoiceIndexById(h);
        if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
            Obj_SetCurrentById(h);
        }
        switch (Obj_GetStateById(h)) {
        case 7:
            if (((u32 *)gShopMainChoiceCallbacks)[idx] != 0) {
                Obj_RequestCloseById(gShopMainMessageWindowId);
                Obj_RequestCloseById(h);
                while (Obj_GetStateById(gShopMainMessageWindowId) != 6 || Obj_GetStateById(h) != 5) {
                    s->cb(1);
                }
                gShopMainMessageWindowId = -1;
                Obj_DestroyById(&h);
                s->cb(1);
                if (idx == 2) {
                    return 1;
                }
                gShopMainChoiceCallbacks[idx](s);
                Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[idx]);
                Shop_CreateMainChoiceWindow(&h, idx);
            }
            break;
        case 9:
            if (SaveData_GetFlag(0x4c) == 1 && SaveData_GetFlag(0x30) == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                Obj_RequestCloseById(h);
                Shop_SetMessageWindowText((u32 *)(gShopMainChoiceMessageStorage - 2), 0xc352);
            }
            break;
        case 5:
            Obj_DestroyById(&h);
            goto done;
        case 4:
            break;
        default:
            if (prev != idx) {
                if (Obj_GetStateById(h) == 3) {
                    if (gShopMainMessageWindowId == -1) {
                        Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[idx]);
                    } else {
                        Shop_SetMessageWindowText((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[idx]);
                    }
                    prev = idx;
                }
            }
            break;
        }
        s->cb(1);
    }
done:
    fl1 = 0;
    cn1 = fl1;
    for (;;) {
        pd1 = Pad_GetPressed();
        r = Touch_GetFlags();
        if (r & 4) {
            fl1 = 1;
        }
        if (fl1 != 0 && (r & 2)) {
            if (Touch_GetPos(B + 1, B) != 0) {
                pd1 = 1;
            }
        }
        if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
            if ((pd1 & 3) != 0 || ++cn1 >= 0x78) {
                Obj_RequestCloseById(gShopMainMessageWindowId);
                break;
            }
        }
        s->cb(1);
    }
    for (;;) {
        if (Obj_GetStateById(gShopMainMessageWindowId) == 6) {
            gShopMainMessageWindowId = -1;
            break;
        }
        s->cb(1);
    }
    if (SaveData_GetFlag(0x4c) == 1) {
        Graphics_SetNextScreenFadeSuppressed(2, 1);
    }
    return 0;
}

#include "types.h"

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 fl;
} C;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } O;
typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f4 : 1; } Q;

extern const u16 gAuctionChoiceDescriptionMessageIds[2];
extern int Pad_GetPressed(void);
extern int Touch_GetFlags(void);
extern int Touch_GetPos(u8 *, u8 *);
extern Q *Auction_GetSavedState(void);
extern void Msg_CopyRecord(u16, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(C *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetWindowChoiceIndexById(int);
extern int Obj_GetChoiceIndexById(int);
extern void Obj_SetChoiceDisabledWithTextColorById(int, int, int);
extern int Obj_GetStateById(int);
extern void Obj_RequestCloseById(int);
extern void Obj_ClearWindowTextById(int);
extern void Obj_SetWindowTextById(int, void *);
extern void Obj_DestroyById(int *);

int Auction_ShowChoiceMessageWithDescription(O *task, u32 id, int val)
{
    u8 messageRecord[16];
    C windowConfig;
    int choiceWindowId;
    int descriptionWindowId;
    u16 descriptionMessageIds[2];
    u8 touchX, touchY;
    int result;
    int retry;
    int pressedMask, markedChoiceIndex, previousChoiceIndex, currentChoiceIndex, windowState;
    Q *q;

    choiceWindowId = -1;
    descriptionWindowId = -1;
    descriptionMessageIds[0] = gAuctionChoiceDescriptionMessageIds[0];
    descriptionMessageIds[1] = gAuctionChoiceDescriptionMessageIds[1];
    do {
    for (;;) {
        pressedMask = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) pressedMask = 1;
        }
        if (pressedMask & 1) break;
        task->yieldCallback(1);
    }
    retry = 0;
    q = Auction_GetSavedState();
    Msg_CopyRecord(id, messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.fl |= 8;
    windowConfig.fl &= ~1;
    windowConfig.fl &= ~2;
    windowConfig.fl &= ~0x40;
    windowConfig.w7 = 1;
    windowConfig.h4 = 0x7fff;
    windowConfig.w3 = 0;
    windowConfig.w1 = 0;
    windowConfig.w6 = 0;
    windowConfig.h5 = val;
    windowConfig.w0 = 1;
    windowConfig.w2 = 1;
    choiceWindowId = Obj_CreateMessageWindow(&windowConfig, messageRecord);
    Obj_RequestOpenById(choiceWindowId);
    markedChoiceIndex = Obj_GetWindowChoiceIndexById(choiceWindowId);
    previousChoiceIndex = Obj_GetChoiceIndexById(choiceWindowId);
    if (!q->f4) {
        Obj_SetChoiceDisabledWithTextColorById(choiceWindowId, (markedChoiceIndex ^ 1) & 0xff, 1);
    }
    Msg_CopyRecord(descriptionMessageIds[Obj_GetWindowChoiceIndexById(choiceWindowId)], messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.w7 = 1;
    windowConfig.w2 = 1;
    windowConfig.h4 = 0x7fff;
    windowConfig.w3 = 0;
    windowConfig.w6 = 0;
    windowConfig.w1 = 0;
    windowConfig.w0 = 0;
    windowConfig.fl |= 8;
    windowConfig.h5 = val + 0x54;
    windowConfig.fl &= ~1;
    windowConfig.fl |= 3;
    windowConfig.fl &= ~0x40;
    windowConfig.fl |= 0x400;
    windowConfig.b6 = 0xfc;
    windowConfig.b7 = 0x38;
    descriptionWindowId = Obj_CreateMessageWindow(&windowConfig, messageRecord);
    Obj_RequestOpenById(descriptionWindowId);
    result = 1;
    for (;;) {
        if (Obj_GetStateById(choiceWindowId) == 3 && Obj_GetStateById(descriptionWindowId) == 3) break;
        task->yieldCallback(1);
    }
    for (;;) {
        currentChoiceIndex = Obj_GetChoiceIndexById(choiceWindowId);
        windowState = Obj_GetStateById(choiceWindowId);
        if (windowState == 7) {
            if (currentChoiceIndex == markedChoiceIndex) result = 0;
            else result = 1;
            Obj_RequestCloseById(descriptionWindowId);
            break;
        } else if (windowState == 9) {
            retry = 1;
            Obj_RequestCloseById(descriptionWindowId);
            break;
        } else if (currentChoiceIndex != previousChoiceIndex && (u32)(windowState - 10) <= 1) {
            previousChoiceIndex = currentChoiceIndex;
            Obj_ClearWindowTextById(descriptionWindowId);
            Msg_CopyRecord(descriptionMessageIds[currentChoiceIndex], messageRecord);
            Obj_SetWindowTextById(descriptionWindowId, messageRecord);
        }
        task->yieldCallback(1);
    }
    for (;;) {
        if (Obj_GetStateById(choiceWindowId) == 5 && Obj_GetStateById(descriptionWindowId) == 5) break;
        task->yieldCallback(1);
    }
    Obj_DestroyById(&choiceWindowId);
    Obj_DestroyById(&descriptionWindowId);
    } while (retry != 0);
    return result;
}

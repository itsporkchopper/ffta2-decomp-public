#include "pad.h"

typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    u16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels;
    u16 pad;
    u32 titleSelector, revealDelayMode;
    u32 creationControlBits;
} MessageWindowCreationParameters;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } MessageWindowTaskCallbackView;
#include "save_data.h"

extern const u16 gAuctionChoiceDescriptionMessageIds[2];

extern int Touch_GetFlags(void);
extern int Touch_GetPos(u8 *, u8 *);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void Msg_CopyRecord(u16, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(MessageWindowCreationParameters *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetWindowChoiceIndexById(int);
extern int Obj_GetChoiceIndexById(int);
extern void Obj_SetChoiceDisabledWithTextColorById(int, int, int);
extern int Obj_GetStateById(int);
extern void Obj_RequestCloseById(int);
extern void Obj_ClearWindowTextById(int);
extern void Obj_SetWindowTextById(int, void *);
extern void Obj_DestroyById(int *);

int Auction_ShowChoiceMessageWithDescription(MessageWindowTaskCallbackView *task, u32 messageId, int yPlacementOperand)
{
    u8 messageRecord[16];
    MessageWindowCreationParameters windowParameters;
    int choiceWindowId;
    int descriptionWindowId;
    u16 descriptionMessageIds[2];
    u8 touchX, touchY;
    int result;
    int retry;
    int pressedMask, markedChoiceIndex, previousChoiceIndex, currentChoiceIndex, windowState;
    SaveAuctionState *savedState;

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
    savedState = Auction_GetSavedState();
    Msg_CopyRecord(messageId, messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.creationControlBits |= 8;
    windowParameters.creationControlBits &= ~1;
    windowParameters.creationControlBits &= ~2;
    windowParameters.creationControlBits &= ~0x40;
    windowParameters.revealDelayMode = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.frameStyle = 0;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.titleSelector = 0;
    windowParameters.yPlacementOperand = yPlacementOperand;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    choiceWindowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    Obj_RequestOpenById(choiceWindowId);
    markedChoiceIndex = Obj_GetWindowChoiceIndexById(choiceWindowId);
    previousChoiceIndex = Obj_GetChoiceIndexById(choiceWindowId);
    if (!(((u32)savedState->flagBytes[5] << 27) >> 31)) {
        Obj_SetChoiceDisabledWithTextColorById(choiceWindowId, (markedChoiceIndex ^ 1) & 0xff, 1);
    }
    Msg_CopyRecord(descriptionMessageIds[Obj_GetWindowChoiceIndexById(choiceWindowId)], messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.revealDelayMode = 1;
    windowParameters.transitionMode = 1;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.frameStyle = 0;
    windowParameters.titleSelector = 0;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.sizeMode = 0;
    windowParameters.creationControlBits |= 8;
    windowParameters.yPlacementOperand = yPlacementOperand + 0x54;
    windowParameters.creationControlBits &= ~1;
    windowParameters.creationControlBits |= 3;
    windowParameters.creationControlBits &= ~0x40;
    windowParameters.creationControlBits |= 0x400;
    windowParameters.widthOperandPixels = 0xfc;
    windowParameters.heightPixels = 0x38;
    descriptionWindowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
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

const u16 gAuctionChoiceDescriptionMessageIds[2] = {44100, 44101};

#include "ui_list.h"

extern void Sound_PlayMenuEffect(s32 soundId);

void UiList_PlayActionSound(UiList *list, u32 actionCode)
{
    s32 soundId = -1;
    if (list->actionSoundsSuppressed != 0) {
        return;
    }
    switch (actionCode) {
    case UI_LIST_ACTION_CONFIRM:
        soundId = list->confirmSoundId;
        break;
    case UI_LIST_ACTION_CANCEL:
        soundId = list->cancelSoundId;
        break;
    case UI_LIST_ACTION_CONFIRM_NONZERO_RESULT:
        soundId = list->confirmNonzeroResultSoundId;
        break;
    case UI_LIST_ACTION_NAVIGATE:
        soundId = list->navigationSoundId;
        break;
    case 4:
        soundId = 9;
        break;
    }
    if (soundId == -1) {
        return;
    }
    Sound_PlayMenuEffect(soundId);
}

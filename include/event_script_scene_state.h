#ifndef FFTA2_EVENT_SCRIPT_SCENE_STATE_H
#define FFTA2_EVENT_SCRIPT_SCENE_STATE_H

#include "types.h"

typedef struct {
    u8 prefixStorage[4];
    s16 sceneTransitionState;
    u16 pendingSceneRequest;
    u8 sceneMode;
    u8 commonResourceRequestFlag;
    u8 table11LoadedForTransition;
    u8 table10LoadedForTransition;
    u8 tailStorage[2];
} EventScriptSceneState;

extern u16 gEventScriptResumeEventFileIndex;
extern EventScriptSceneState gEventScriptSceneTransitionAndResourceStateStorage;

#endif

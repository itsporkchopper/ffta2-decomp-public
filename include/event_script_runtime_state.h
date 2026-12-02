#ifndef FFTA2_EVENT_SCRIPT_RUNTIME_STATE_H
#define FFTA2_EVENT_SCRIPT_RUNTIME_STATE_H

#include "assert_size.h"
#include "types.h"

/* Signed one-bit reads return -1 when set. Setters store an unsigned bit. */
typedef union {
    struct {
        u32 partyMenuRosterCopyComplete : 1;
        u32 sceneResumeFlag : 1;
        u32 skipSceneLocalResetFlag : 1;
        u32 battleMenuHelpResumeFlag : 1;
        u32 entryResultRosterFallbackRequested : 1;
    } bits;
    struct {
        s32 partyMenuRosterCopyComplete : 1;
        s32 sceneResumeFlag : 1;
        s32 skipSceneLocalResetFlag : 1;
        s32 battleMenuHelpResumeFlag : 1;
        s32 entryResultRosterFallbackRequested : 1;
    } signedBits;
} EventScriptSceneControlFlags;
SYSTEM_DATA_ASSERT_SIZE(EventScriptSceneControlFlags, 4);

typedef struct {
    u32 audioPlayerAddresses[3];
    void *stateBuffer;
    u32 scriptResult;
    u32 primaryArgument;
    u32 secondaryArgument;
    u32 menuUnitTemplateIndex;
    u32 wirelessOverlayResult;
    u32 resumeCommandOffset;
    EventScriptSceneControlFlags sceneControlFlags;
    u16 defaultOriginSceneId;
    u16 overlayLoadHandshakeState;
    u16 transitionResourceEntryId;
    u16 pendingSceneResourceEntryId;
    u16 resumeQueuedScriptId;
    u8 queuePhase;
    u8 sceneCheckResult;
    u8 transitionQueuedScriptId;
    u8 worldMapShipLineTravelMode;
    u8 originSceneSelector;
    u8 savedCursorTileX;
    u8 savedCursorTileY;
    u8 currentMidiId;
} EventScriptRuntimeState;
SYSTEM_DATA_ASSERT_SIZE(EventScriptRuntimeState, 0x40);

extern EventScriptRuntimeState gEventScriptState;

#endif

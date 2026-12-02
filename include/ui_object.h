#ifndef FFTA2_UI_OBJECT_H
#define FFTA2_UI_OBJECT_H

#include "ui_element.h"

/*
 * UI objects: the tree nodes the UI windows are built from. Every window,
 * list, panel and widget starts with this 0x7c-byte base record; its own
 * fields follow at +0x7c (e.g. UiObj_DestroyIfClosed.c:2 reads +0x7c of a
 * window). The base embeds the element storage at +0x24 (ui_element.h).
 *
 * Storage: UiObj_Create (src/main/UiObj_Create.c:7-35) takes a pool slot
 * when size <= 0xc0 (:16-17) and otherwise allocates from heap 3;
 * UiObj_InitRecord zero-fills `size` bytes and sets the defaults
 * (UiObj_InitRecord.c:16-40). The pool is 0x1c slots of 0xc0 bytes in one
 * 0x1500-byte block (UiObj_InitRegistryAndPool.c:11-12,
 * UiObj_ReservePoolSlot.c:11-19). Root objects are listed in
 * gUiObjectRegistry (UiObj_AttachChild.c:23-24).
 *
 * 0x7c is a bound, not a proven size: the flags word at +0x78 is the last
 * field the generic UiObj_* code touches, and windows keep their own fields
 * from +0x7c. Objects of the separate Obj_* window family (the gObjManager
 * list behind Obj_FindById, id at +8) are a different record and are not
 * described here.
 *
 * Fields carry the file:line of a reader or writer (src/main/ unless the
 * path says otherwise); unk_ fields have no proven meaning. Where the code
 * reads a halfword both signed and unsigned, both spellings are given.
 */

#define UI_OBJ_SIZE 0x7c
#define UI_OBJ_POOL_SLOT_SIZE 0xc0
#define UI_OBJ_POOL_SLOT_COUNT 0x1c
#define UI_OBJ_CHILD_COUNT 4
#define UI_OBJ_REGISTRY_COUNT 0x1c
#define UI_OBJ_REGISTRY_SIZE 0xe4
#define UI_TRANSITION_SLOT_SIZE 8

/* UiObj.transitionState (UiObj_BeginVisibilityTransition.c:49, :79, :83; UiObj_PollVisibilityTransition.c:38) */
#define UI_OBJ_TRANSITION_HIDDEN 1
#define UI_OBJ_TRANSITION_SHOWING 2
#define UI_OBJ_TRANSITION_SHOWN 3
#define UI_OBJ_TRANSITION_HIDING 4

struct UiObj;

/* A show (0) or hide (1) transition (UiObj_ConfigureTransitionSlot.c:24-37). */
typedef struct UiTransitionSlot {
    u8 kind;                        /* 0x00 0 = none, 1 = timed (UiObj_ConfigureTransitionSlot.c:33); 0 at init (UiObj_InitRecord.c:34-35) */
    u8 opacityScalingEnabled : 1;   /* 0x01 UiObj_ConfigureTransitionSlot.c:34 */
    u8 unk_01_1 : 7;
    u16 durationFrames;             /* 0x02 UiObj_ConfigureTransitionSlot.c:35; UiObj_BeginVisibilityTransition.c:26 */
    s16 xOffset;                    /* 0x04 UiObj_ConfigureTransitionSlot.c:36 */
    s16 yOffset;                    /* 0x06 UiObj_ConfigureTransitionSlot.c:37 */
} UiTransitionSlot;
SYSTEM_DATA_ASSERT_SIZE(UiTransitionSlot, UI_TRANSITION_SLOT_SIZE);

typedef struct UiObj {
    s32 (*handler)(struct UiObj *object, void *message); /* 0x00 UiObj_InitRecord.c:20; called UiObj_CallHandler.c:12 */
    struct UiObj *parent;           /* 0x04 UiObj_AttachChild.c:20; 0 for a root (UiObj_UpdateTreesAndReleasePending.c:24) */
    struct UiObj *children[UI_OBJ_CHILD_COUNT]; /* 0x08 UiObj_AttachChild.c:15-16 */
    u8 childCount;                  /* 0x18 UiObj_AttachChild.c:17 */
    u8 traversalChildIndex;         /* 0x19 tree cursor position (UiObj_StepPreorderCursor.c:13-20) */
    u8 unk_1a[2];                   /* 0x1a */
    union {
        struct {
            s16 x;                  /* 0x1c UiObj_SetRect.c:10; read signed UiObj_RenderWithContext.c:77 */
            s16 y;                  /* 0x1e UiObj_SetRect.c:11; UiObj_RenderWithContext.c:77 */
            s16 width;              /* 0x20 UiObj_SetRect.c:12 */
            s16 height;             /* 0x22 UiObj_SetRect.c:13 */
        };
        struct {                    /* the same halfwords read unsigned (UiList_DrawItems.c:40-43) */
            u16 xBits;
            u16 yBits;
            u16 widthBits;
            u16 heightBits;
        };
    };
    UiElementStorage elementStorage; /* 0x24 ui_element.h; UiObj_RenderWithContext.c:95, UiObj_ReleaseRecord.c:14 */
    void *renderContext;            /* 0x44 UiObj_RenderWithContext.c:88, :95-103; UiObj_SaveRenderCounters.c:8 */
    UiTransitionSlot transitionSlots[2]; /* 0x48 show, hide (UiObj_BeginVisibilityTransition.c:25, UiObj_ConfigureTransitionSlot.c:24) */
    s32 transitionDurationFrames;   /* 0x58 UiObj_BeginVisibilityTransition.c:30 */
    s32 transitionStartFrame;       /* 0x5c gFrameCounter at the start (UiObj_BeginVisibilityTransition.c:31) */
    s16 transitionCoefficient;      /* 0x60 0..0x1000 (UiObj_BeginVisibilityTransition.c:32, UiObj_PollVisibilityTransition.c:31) */
    u8 transitionState;             /* 0x62 UI_OBJ_TRANSITION_* or 0 (UiObj_BeginVisibilityTransition.c:49; UiObj_InitRecord.c:33) */
    u8 activeTransitionIndex;       /* 0x63 0 show, 1 hide, 0xff none (UiObj_BeginVisibilityTransition.c:50); UiObj_GetTransitionRenderParameters.c:22 */
    s32 xyScale;                    /* 0x64 fx12, 0x1000 at init (UiObj_InitRecord.c:28); UiObj_SetXYScaleF32.c:20; UiObj_RenderWithContext.c:78 */
    s16 drawPriority;               /* 0x68 100 at init (UiObj_InitRecord.c:27); UiObj_SetDrawPriority.c:21; sort key UiObj_SortChildrenByPriority.c:36 */
    u8 opacityFactor;               /* 0x6a 0x80 at init (UiObj_InitRecord.c:25); UiObj_GetTransitionRenderParameters.c:21 */
    u8 treeSelector;                /* 0x6b which update/render pass takes the tree (UiObj_UpdateTreesAndReleasePending.c:29); 0 at init (UiObj_InitRecord.c:21) */
    s16 pivotX;                     /* 0x6c width / 2 (UiObj_SetRect.c:17); UiObj_RenderWithContext.c:70 */
    s16 pivotY;                     /* 0x6e height / 2 (UiObj_SetRect.c:18) */
    s32 renderDepthBase;            /* 0x70 0x4650 at init (UiObj_InitRecord.c:40); UiObj_RenderWithContext.c:68 */
    s32 postRenderDepthSnapshot;    /* 0x74 UiObj_RenderWithContext.c:103; 0 at init (UiObj_InitRecord.c:26) */
    union {
        u32 flagsWord;              /* 0x78 */
        struct {
            u32 attached : 1;       /* bit 0 UiObj_AttachChild.c:21 */
            u32 releaseStorage : 1; /* bit 1 storage is freed or the slot returned on release (UiObj_InitRecord.c:23, UiObj_ReleaseRecord.c:16) */
            u32 visible : 1;        /* bit 2 1 at init (UiObj_InitRecord.c:22); UiObj_SetVisibilityFlag.c:10 */
            u32 registryOrderDirty : 1; /* bit 3 UiObj_AttachChild.c:22 */
            u32 childOrderDirty : 1; /* bit 4 UiObj_AttachChild.c:18 */
            u32 destroyRequested : 1; /* bit 5 UiObj_RequestDestroy.c:27; cleared UiObj_ShowTree.c:27 */
            u32 releasePending : 1; /* bit 6 UiObj_UpdateTreesAndReleasePending.c:25 */
            u32 dispatchSuppressed : 1; /* bit 7 no update or input message (UiObj_UpdateTreesAndReleasePending.c:29, */
                                    /*      UiObj_DispatchInputToActiveTrees.c:25); 0 at init (UiObj_InitRecord.c:24) */
            u32 visibilityTransitionActive : 1; /* bit 8 UiObj_BeginVisibilityTransition.c:33 */
            u32 unk_78_9 : 1;       /* bit 9 */
            u32 pooledSlotInUse : 1; /* bit 10 UiObj_InitRecord.c:30; UiObj_ReservePoolSlot.c:11; UiObj_ReleaseRecord.c:19-20 */
            u32 poolSlotId : 8;     /* bits 11-18 1-based slot number (UiObj_ReservePoolSlot.c:13); 0xff at init (UiObj_InitRecord.c:31) */
            u32 unk_78_19 : 13;     /* bits 19-31 */
        };
        struct {                    /* poolSlotId read signed (UiObj_ReservePoolSlot.c:11) */
            u32 : 11;
            s32 poolSlotIdSigned : 8;
        };
    };
} UiObj;
SYSTEM_DATA_ASSERT_SIZE(UiObj, UI_OBJ_SIZE);

/* One slot of the object pool (UiObj_ReservePoolSlot.c:11-19 steps by this size). */
typedef struct UiObjPoolSlot {
    UiObj object;                   /* 0x00 */
    u8 unk_7c[UI_OBJ_POOL_SLOT_SIZE - UI_OBJ_SIZE]; /* 0x7c the window's own fields */
} UiObjPoolSlot;
SYSTEM_DATA_ASSERT_SIZE(UiObjPoolSlot, UI_OBJ_POOL_SLOT_SIZE);

/* gUiObjectRegistry (0x02130fc8, bss size 0xe4): the root objects. */
typedef struct UiObjRegistry {
    UiObj *registeredObjects[UI_OBJ_REGISTRY_COUNT]; /* 0x00 UiObj_AddToRegistry.c:11-12, UiObj_RemoveFromRegistry.c:9-10 */
    UiObj *orderedObjects[UI_OBJ_REGISTRY_COUNT];    /* 0x70 by draw priority (UiObj_RebuildOrderedRegistry.c, UiObj_UpdateTreesAndReleasePending.c:22) */
    u32 objectCount;                                 /* 0xe0 UiObj_AddToRegistry.c:13 */
} UiObjRegistry;
SYSTEM_DATA_ASSERT_SIZE(UiObjRegistry, UI_OBJ_REGISTRY_SIZE);

#endif

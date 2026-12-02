#ifndef FFTA2_MAP_TEXTURE_ANIMATION_H
#define FFTA2_MAP_TEXTURE_ANIMATION_H

#include "types.h"
#include "assert_size.h"
#include "map_layer_quad.h"

/*
 * Map texture animations: the definitions in a map's ANIM resource section
 * (layout in docs/formats/map.md) and the runtime record the game keeps for
 * each one. Map_InitializeResourceSectionsAndAnimations allocates one record
 * per definition, animationCount << 4 bytes (:67-71), fills them in section
 * order (:76-88) and stores the array pointer at +0xec of its context
 * parameter (:12, :74). Map_FindTextureAnimationById scans the array at
 * gMapControl + 0x10c, bound by the animation count of the ANIM section at
 * gMapControl + 0x100, for the record whose definition id matches
 * (Map_FindTextureAnimationById.c:9-11, 25-34).
 * File references are src/main/ files.
 */

typedef struct {
    u8 header[8];
    u8 animationCount;
    u8 reserved09[3];
    u32 definitionOffsets[];
} MapTextureAnimationSection;
SYSTEM_DATA_ASSERT_SIZE(MapTextureAnimationSection, 0xc);

typedef struct { s16 u, v; } MapTextureAnimationFrame;
SYSTEM_DATA_ASSERT_SIZE(MapTextureAnimationFrame, 4);

typedef struct {
    u16 quadIndex;
    u16 reserved02;
    MapTextureAnimationFrame frames[];
} MapTextureAnimationRecord;
SYSTEM_DATA_ASSERT_SIZE(MapTextureAnimationRecord, 4);

#define MAP_TEXTURE_ANIMATION_SIZE 0x10

/* MapTextureAnimationDefinition.flags bits. */
#define MAP_TEXTURE_ANIMATION_FLAG_STARTS_RUNNING 0x1 /* clear: the record starts paused (Map_InitializeResourceSectionsAndAnimations.c:80) */
#define MAP_TEXTURE_ANIMATION_FLAG_LOOP 0x2           /* wrap to the first frame (Map_StepTextureAnimation.c:16); Map_IsTextureAnimationLooping.c:8, set/cleared Map_SetTextureAnimationLoopEnabled.c:8 */

/*
 * One definition in the ANIM section, followed by recordCount records of
 * recordStride bytes at recordsOffset. Only the fields code reads are typed;
 * the size is not asserted (the records follow at recordsOffset).
 */
typedef struct MapTextureAnimationDefinition {
    u8 id;                          /* 0x00 matched against the script's id: Map_FindTextureAnimationById.c:30 */
    u8 frameCount;                  /* 0x01 Map_InitializeResourceSectionsAndAnimations.c:77, Map_StartTextureAnimationRange.c:11-12 */
    u16 frameDurationTicks;         /* 0x02 ticks per frame: Map_InitializeResourceSectionsAndAnimations.c:78, */
                                    /*      Map_StepTextureAnimation.c:23, Map_StartTextureAnimationRange.c:23 */
    u16 initialStepDelay;           /* 0x04 Map_InitializeResourceSectionsAndAnimations.c:79 */
    u16 recordCount;                /* 0x06 Map_ApplyTextureAnimationFrame.c:13, Map_SortLayerQuadsAndRemapAnimations.c:205 */
    u8 recordStride;                /* 0x08 bytes per record: Map_ApplyTextureAnimationFrame.c:11, */
                                    /*      Map_SortLayerQuadsAndRemapAnimations.c:202 */
    u8 unk_09[3];                   /* 0x09 */
    u32 flags;                      /* 0x0c MAP_TEXTURE_ANIMATION_FLAG_*: Map_InitializeResourceSectionsAndAnimations.c:80, */
                                    /*      Map_StepTextureAnimation.c:16, Map_IsTextureAnimationLooping.c:8, */
                                    /*      Map_SetTextureAnimationLoopEnabled.c:8 */
    u16 recordsOffset;              /* 0x10 from the definition: Map_ApplyTextureAnimationFrame.c:5, */
                                    /*      Map_SortLayerQuadsAndRemapAnimations.c:187 */
} MapTextureAnimationDefinition;
SYSTEM_DATA_ASSERT_SIZE(MapTextureAnimationDefinition, 0x14);

/*
 * The runtime record of one texture animation, returned by
 * Map_FindTextureAnimationById. Size: the allocation is animationCount << 4
 * (Map_InitializeResourceSectionsAndAnimations.c:66) and the fill loop steps
 * one record per definition (:82).
 */
typedef struct MapTextureAnimation {
    MapTextureAnimationDefinition *definition; /* 0x00 Map_InitializeResourceSectionsAndAnimations.c:74, Map_FindTextureAnimationById.c:30 */
    u8 currentFrameIndex;           /* 0x04 Map_ApplyTextureAnimationFrame.c:14, Map_StepTextureAnimation.c:15,19 */
    u8 firstFrameIndex;             /* 0x05 loop target: Map_StepTextureAnimation.c:16, Map_StartTextureAnimationRange.c:19, */
                                    /*      Map_ResetAndStopTextureAnimation.c:9 */
    u8 lastFrameIndex;              /* 0x06 Map_InitializeResourceSectionsAndAnimations.c:77, Map_StepTextureAnimation.c:15, */
                                    /*      Map_StartTextureAnimationRange.c:20 */
    u8 unk_07;                      /* 0x07 */
    u16 frameTicksRemaining;        /* 0x08 0 = stopped: Map_StepTextureAnimation.c:11-13, Map_StartTextureAnimationRange.c:23, */
                                    /*      Map_ResetAndStopTextureAnimation.c:10, Map_IsTextureAnimationDoneOrMissing.c:7 */
    u16 stepDelayRemaining;         /* 0x0a Map_InitializeResourceSectionsAndAnimations.c:79, Map_StepTextureAnimation.c:7-8, */
                                    /*      Map_StartTextureAnimationRange.c:22, Map_ResetAndStopTextureAnimation.c:11 */
    s32 paused : 1;                 /* 0x0c bit 0: Map_InitializeResourceSectionsAndAnimations.c:80, Map_StepTextureAnimation.c:6, */
                                    /*      Map_PauseTextureAnimation.c:7, Map_ResumeTextureAnimation.c:7, */
                                    /*      Map_StartTextureAnimationRange.c:21 */
    u32 unk_0C_1 : 31;              /* 0x0c bits 1-31 */
} MapTextureAnimation;
SYSTEM_DATA_ASSERT_SIZE(MapTextureAnimation, MAP_TEXTURE_ANIMATION_SIZE);

MapTextureAnimation *Map_FindTextureAnimationById(u32 animationId);
void Map_ApplyTextureAnimationCoordinates(MapTextureAnimationRecord *animationRecord,
    u32 frameIndex, MapLayerQuadSection *quadSection);
void Map_ApplyTextureAnimationFrame(MapTextureAnimation *animationState, u32 frameIndex,
    MapLayerQuadSection *quadSection);
void Map_StepTextureAnimation(MapTextureAnimation *animationState, void *quadSection);
BOOL Map_PauseTextureAnimation(s32 animationId);
BOOL Map_ResumeTextureAnimation(s32 animationId);

#endif

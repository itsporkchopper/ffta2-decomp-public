#include "types.h"

typedef struct { s32 wrappingMotionEnabled : 1; s32 scaleOscillationEnabled : 1; } Scene3DWeatherElementMotionFlags;
typedef struct { u8 p[2]; u16 weatherCommandResourceId; u16 backdropCommandResourceId; u16 h6; } Scene3DWeatherBackdropSelectionRecordView;
typedef struct { Scene3DWeatherElementMotionFlags motionFlags; } Scene3DWeatherMotionFlagsPrefixView;
typedef struct { u8 p[0x28]; Scene3DWeatherMotionFlagsPrefixView *motionState; } Scene3DWeatherElementMotionAccessView;
typedef struct { u8 p[0xc]; Scene3DWeatherBackdropSelectionRecordView selectionRecords[1]; } Scene3DWeatherBackdropTablePrefixView;
typedef struct {
    Scene3DWeatherBackdropTablePrefixView *selectionTable;
    u8 p4[0x36];
    u8 elementCount;
    u8 p3b[9];
    u8 environmentState;
    u8 selectionRecordIndex;
    u8 p46[0x2a];
    Scene3DWeatherElementMotionAccessView *weatherTexture;
    Scene3DWeatherElementMotionAccessView *elements;
    u8 p78[8];
    void *weatherCommandData;
    void *backdropCommandData;
} Scene3DWeatherBackdropUpdateContextView;

extern Scene3DWeatherBackdropUpdateContextView *gScene3DEnvironmentContextPointerStorage;
extern const char gWeatherBinFileNameFmt[];
extern const char gBackdropBinFileNameFmt[];
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void OS_SPrintf(u8 *, const char *);
extern void *Map_QueueBackgroundReadByName(u8 *);
extern s32 Map_PollPendingFileLoadsComplete(void);
extern s32 Scene3D_PollWeatherAndBackdropLoads(Scene3DWeatherBackdropUpdateContextView *);
extern void Scene3D_SortEnvironmentGroups(Scene3DWeatherBackdropUpdateContextView *);
extern u8 *Scene3D_GetEnvironmentLayer(u32);
extern void Scene3D_StepWrappingBackgroundMotion(Scene3DWeatherBackdropUpdateContextView *, Scene3DWeatherElementMotionAccessView *);
extern void Scene3D_UpdateBackgroundScaleOscillation(Scene3DWeatherElementMotionAccessView *);

void Scene3D_UpdateWeatherAndBackdropState(void)
{
    u8 fileNameBuffer[0x40];
    Scene3DWeatherBackdropUpdateContextView *environmentContext;
    Scene3DWeatherBackdropSelectionRecordView *selectionRecord;
    s32 weatherRequestSatisfied, backdropRequestSatisfied;
    s32 elementIndex;
    Scene3DWeatherElementMotionAccessView *element;
    u8 *weatherLayer;

    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    environmentContext = gScene3DEnvironmentContextPointerStorage;
    switch (environmentContext->environmentState) {
    case 1:
        weatherRequestSatisfied = 0;
        selectionRecord = &environmentContext->selectionTable->selectionRecords[environmentContext->selectionRecordIndex];
        backdropRequestSatisfied = 0;
        if (selectionRecord->weatherCommandResourceId != 0xffff) {
            if (environmentContext->weatherCommandData == 0) {
                OS_SPrintf(fileNameBuffer, gWeatherBinFileNameFmt);
                gScene3DEnvironmentContextPointerStorage->weatherCommandData = Map_QueueBackgroundReadByName(fileNameBuffer);
            }
            environmentContext = gScene3DEnvironmentContextPointerStorage;
            if (environmentContext->weatherCommandData != 0) {
                weatherRequestSatisfied = 1;
            }
        } else {
            weatherRequestSatisfied = 1;
        }
        if (selectionRecord->backdropCommandResourceId != 0xffff) {
            if (environmentContext->backdropCommandData == 0) {
                OS_SPrintf(fileNameBuffer, gBackdropBinFileNameFmt);
                gScene3DEnvironmentContextPointerStorage->backdropCommandData = Map_QueueBackgroundReadByName(fileNameBuffer);
            }
            environmentContext = gScene3DEnvironmentContextPointerStorage;
            if (environmentContext->backdropCommandData != 0) {
                backdropRequestSatisfied = 1;
            }
        } else {
            backdropRequestSatisfied = 1;
        }
        if (weatherRequestSatisfied != 0 && backdropRequestSatisfied != 0) {
            environmentContext->environmentState = 2;
        }
        break;
    case 2:
        if (Map_PollPendingFileLoadsComplete() == 0) {
            return;
        }
        gScene3DEnvironmentContextPointerStorage->environmentState = 3;
        break;
    case 3:
        if (Scene3D_PollWeatherAndBackdropLoads(environmentContext) == 0) {
            return;
        }
        Scene3D_SortEnvironmentGroups(gScene3DEnvironmentContextPointerStorage);
        gScene3DEnvironmentContextPointerStorage->environmentState = 4;
        break;
    case 5:
        if (environmentContext->elements == 0) {
            return;
        }
        weatherLayer = Scene3D_GetEnvironmentLayer(1);
        if (weatherLayer == 0) {
            return;
        }
        if (weatherLayer[6] <= 1) {
            return;
        }
        elementIndex = 0;
        element = gScene3DEnvironmentContextPointerStorage->elements;
        goto c;
    b:
        if (element->motionState != 0) {
            if (element->motionState->motionFlags.wrappingMotionEnabled) {
                Scene3D_StepWrappingBackgroundMotion(gScene3DEnvironmentContextPointerStorage, element);
            }
            if (element->motionState->motionFlags.scaleOscillationEnabled) {
                Scene3D_UpdateBackgroundScaleOscillation(element);
            }
        }
        elementIndex++;
        element++;
    c:
        if (elementIndex < gScene3DEnvironmentContextPointerStorage->elementCount) goto b;
        break;
    }
}
